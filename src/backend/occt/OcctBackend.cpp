#include "backend/occt/OcctBackend.h"
#include "backend/occt/CadExchange.h"

#include <BRep_Builder.hxx>
#include <BRepTools.hxx>
#include <BRepBuilderAPI_Transform.hxx>
#include <TopoDS_Compound.hxx>
#include <TopoDS_Iterator.hxx>
#include <TopLoc_Location.hxx>
#include <gp_Trsf.hxx>
#include <gp_Ax1.hxx>
#include <gp_Vec.hxx>
#include <Standard_Failure.hxx>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QSet>
#include <QUuid>
#include <cmath>
#include <exception>
#include <numbers>
#include <sstream>

namespace ncad {
namespace {

FileResult fail(const QString &error) { return {false, error}; }
FileResult ok() { return {true, {}}; }
QString uuid() { return QUuid::createUuid().toString(QUuid::WithoutBraces); }
QString canonicalPath(const QString &path)
{
    const QFileInfo info(path);
    return info.exists() ? info.canonicalFilePath() : QDir::cleanPath(info.absoluteFilePath());
}
QJsonArray jsonVec(const Vec3 &v) { return {v.x, v.y, v.z}; }
bool readVec(const QJsonValue &value, Vec3 &result)
{
    const QJsonArray v = value.toArray();
    if (v.size() != 3 || !v[0].isDouble() || !v[1].isDouble() || !v[2].isDouble()) return false;
    result = {v[0].toDouble(), v[1].toDouble(), v[2].toDouble()};
    return std::isfinite(result.x) && std::isfinite(result.y) && std::isfinite(result.z);
}
bool validTransform(const Transform &t)
{
    const auto finite = [](Vec3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); };
    return finite(t.position) && finite(t.rotation) && finite(t.scale) && t.scale.x > 0.0 &&
           std::abs(t.scale.x-t.scale.y) < 1e-9 && std::abs(t.scale.x-t.scale.z) < 1e-9;
}
TopoDS_Shape transformed(const TopoDS_Shape &source, const Transform &t)
{
    gp_Trsf tx, rx, ry, rz, scale;
    tx.SetTranslation(gp_Vec(t.position.x, t.position.y, t.position.z));
    rx.SetRotation(gp_Ax1(gp_Pnt(), gp_Dir(1,0,0)), t.rotation.x * std::numbers::pi / 180);
    ry.SetRotation(gp_Ax1(gp_Pnt(), gp_Dir(0,1,0)), t.rotation.y * std::numbers::pi / 180);
    rz.SetRotation(gp_Ax1(gp_Pnt(), gp_Dir(0,0,1)), t.rotation.z * std::numbers::pi / 180);
    scale.SetScale(gp_Pnt(), t.scale.x);
    tx.Multiply(rz); tx.Multiply(ry); tx.Multiply(rx); tx.Multiply(scale);
    if (t.scale.x == 1.0) return source.Moved(TopLoc_Location(tx));
    // Copy the triangulation as well as precise geometry when scaling meshes.
    BRepBuilderAPI_Transform operation(source, tx, true, true);
    return operation.IsDone() ? operation.Shape() : TopoDS_Shape();
}
TopoDS_Shape combined(const CadState &state)
{
    BRep_Builder builder; TopoDS_Compound compound; builder.MakeCompound(compound);
    for (const auto &body : state.bodies) if (!body.shape.IsNull()) builder.Add(compound, body.shape);
    return compound;
}
FileResult writeNative(const QString &path, const CadDocument &doc)
{
    try {
        QJsonArray bodies;
        for (const auto &body : doc.scene.bodies) {
            std::ostringstream stream;
            BRepTools::Write(body.original, stream);
            if (!stream.good() || stream.str().empty()) return fail(QStringLiteral("Could not serialize body geometry."));
            const std::string bytes = stream.str();
            const auto &s = body.state;
            bodies.append(QJsonObject{
                {QStringLiteral("id"),s.id}, {QStringLiteral("name"),s.name}, {QStringLiteral("material"),s.material},
                {QStringLiteral("position"),jsonVec(s.transform.position)}, {QStringLiteral("rotation"),jsonVec(s.transform.rotation)},
                {QStringLiteral("scale"),jsonVec(s.transform.scale)}, {QStringLiteral("visible"),s.visible},
                {QStringLiteral("brep"),QString::fromLatin1(QByteArray(bytes.data(), static_cast<qsizetype>(bytes.size())).toBase64())}
            });
        }
        QJsonObject root{
            {QStringLiteral("format"),QStringLiteral("NCAD")},{QStringLiteral("version"),1},
            {QStringLiteral("units"),doc.info.units},{QStringLiteral("designType"),doc.info.designType},
            {QStringLiteral("bodies"),bodies},{QStringLiteral("selection"),doc.scene.selectedBody},
            {QStringLiteral("planes"),QJsonArray{doc.scene.planes.xy,doc.scene.planes.yz,doc.scene.planes.xz}}
        };
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly)) return fail(file.errorString());
        const QByteArray data = QJsonDocument(root).toJson(QJsonDocument::Compact);
        if (file.write(data) != data.size() || !file.commit()) return fail(file.errorString());
        return ok();
    } catch (const Standard_Failure &e) { return fail(QString::fromUtf8(e.GetMessageString())); }
    catch (const std::exception &e) { return fail(QString::fromUtf8(e.what())); }
}
FileResult readNative(const QString &path, CadDocument &doc)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return fail(file.errorString());
    QJsonParseError parse;
    const auto json = QJsonDocument::fromJson(file.readAll(), &parse);
    const auto root = json.object();
    if (parse.error != QJsonParseError::NoError || root.value("format").toString() != QStringLiteral("NCAD") ||
        root.value("version").toInt() != 1 || !root.value("bodies").isArray())
        return fail(QStringLiteral("Invalid or unsupported NCAD project version."));
    const QString units = root.value("units").toString();
    if (!QStringList{"mm","cm","m","in"}.contains(units)) return fail(QStringLiteral("Unknown project units."));
    doc.info.units = units;
    doc.info.designType = root.value("designType").toString(QStringLiteral("Part Design"));
    const auto planes = root.value("planes").toArray();
    if (planes.size() == 3) doc.scene.planes = {planes[0].toBool(), planes[1].toBool(), planes[2].toBool()};
    try {
        QSet<QString> ids, names;
        for (const auto &entry : root.value("bodies").toArray()) {
            const auto b = entry.toObject();
            CadBody body;
            body.state.id = b.value("id").toString();
            body.state.name = b.value("name").toString();
            body.state.material = b.value("material").toString();
            body.state.visible = b.value("visible").toBool(true);
            if (body.state.id.isEmpty() || body.state.name.isEmpty() || ids.contains(body.state.id) || names.contains(body.state.name))
                return fail(QStringLiteral("Invalid or duplicate body identifiers in NCAD project."));
            ids.insert(body.state.id); names.insert(body.state.name);
            auto &t = body.state.transform;
            if (!readVec(b.value("position"), t.position) || !readVec(b.value("rotation"), t.rotation) ||
                !readVec(b.value("scale"), t.scale) || !validTransform(t))
                return fail(QStringLiteral("Invalid body transform."));
            const QByteArray bytes = QByteArray::fromBase64(b.value("brep").toString().toLatin1());
            if (bytes.isEmpty()) return fail(QStringLiteral("Missing BREP geometry."));
            std::istringstream stream(std::string(bytes.constData(), static_cast<size_t>(bytes.size())));
            BRep_Builder builder; BRepTools::Read(body.original, stream, builder);
            if (!cad::hasGeometry(body.original)) return fail(QStringLiteral("Invalid project BREP geometry."));
            body.shape = transformed(body.original, t);
            if (!cad::hasGeometry(body.shape)) return fail(QStringLiteral("Invalid transformed body."));
            doc.scene.bodies.append(body);
        }
        const QString selected = root.value("selection").toString();
        if (names.contains(selected)) doc.scene.selectedBody = selected;
        return ok();
    } catch (const Standard_Failure &e) { return fail(QString::fromUtf8(e.GetMessageString())); }
    catch (const std::exception &e) { return fail(QString::fromUtf8(e.what())); }
}

} // namespace

CadDocument *OcctDocumentService::active() { return m_active >= 0 && m_active < m_documents.size() ? &m_documents[m_active] : nullptr; }
const CadDocument *OcctDocumentService::active() const { return m_active >= 0 && m_active < m_documents.size() ? &m_documents[m_active] : nullptr; }
DocumentInfo OcctDocumentService::activeDocument() const { return active() ? active()->info : DocumentInfo{}; }
QVector<DocumentInfo> OcctDocumentService::openDocuments() const
{
    QVector<DocumentInfo> docs;
    for (const auto &doc : m_documents) docs.append(doc.info);
    return docs;
}
bool OcctDocumentService::canUndo() const { return active() && !active()->undo.isEmpty(); }
bool OcctDocumentService::canRedo() const { return active() && !active()->redo.isEmpty(); }
void OcctDocumentService::notify(bool activeChanged)
{
    emit documentsChanged(openDocuments());
    if (activeChanged) emit activeDocumentChanged(activeDocument());
    emit undoRedoStateChanged(canUndo(), canRedo());
    emit sceneUpdated();
}
CadDocument OcctDocumentService::fresh(const DocumentCreationOptions &options, const QString &title)
{
    CadDocument doc;
    doc.info = {uuid(), title.isEmpty() ? QStringLiteral("Untitled %1").arg(m_untitled++) : title,
                options.units, true, options.designType, {}};
    return doc;
}
void OcctDocumentService::createDocument(const DocumentCreationOptions &options)
{
    m_documents.append(fresh(options)); m_active = m_documents.size()-1; notify(true);
    emit statusMessage(QStringLiteral("Created %1").arg(active()->info.name));
}
void OcctDocumentService::switchDocument(const QString &id)
{
    for (int i=0;i<m_documents.size();++i) if (m_documents[i].info.id==id || m_documents[i].info.name==id) {
        if (m_active!=i) { m_active=i; notify(true); } return;
    }
}
void OcctDocumentService::closeDocument(const QString &id)
{
    for (int i=0;i<m_documents.size();++i) if (m_documents[i].info.id==id) {
        m_documents.removeAt(i);
        if (m_documents.isEmpty()) m_active=-1;
        else if (i<m_active) --m_active;
        else if (m_active>=m_documents.size()) m_active=m_documents.size()-1;
        notify(true); return;
    }
}
void OcctDocumentService::addShape(CadDocument &doc, const QString &name, const TopoDS_Shape &shape)
{
    // Keep a translated part/assembly as one geometry body in this first phase.
    QString unique = name;
    int i=2;
    auto exists=[&](const QString &s){ for(const auto &b:doc.scene.bodies) if(b.state.name==s) return true; return false; };
    while (exists(unique)) unique=QStringLiteral("%1 (%2)").arg(name).arg(i++);
    CadBody body; body.state={uuid(), unique, QStringLiteral("Steel"), {}, true}; body.original=shape; body.shape=shape;
    doc.scene.bodies.append(body); doc.scene.selectedBody=unique;
}
FileResult OcctDocumentService::openFile(const QString &path)
{
    const QString full = canonicalPath(path);
    const bool native = QFileInfo(full).suffix().compare(QStringLiteral("ncad"),Qt::CaseInsensitive)==0;
    if (native) for(int i=0;i<m_documents.size();++i) if(m_documents[i].info.filePath==full) {
        m_active=i; notify(true); return ok();
    }
    CadDocument doc=fresh({}, QFileInfo(full).completeBaseName());
    if (native) {
        const auto result=readNative(full,doc); if(!result.ok) return result;
        doc.info.filePath=full; doc.info.dirty=false; doc.savedRevision=doc.scene.revision;
    } else {
        TopoDS_Shape shape; const auto result=cad::readShape(full,shape); if(!result.ok) return result;
        addShape(doc, QFileInfo(full).completeBaseName(), shape);
    }
    m_documents.append(doc); m_active=m_documents.size()-1; notify(true);
    emit statusMessage(QStringLiteral("Opened %1").arg(QFileInfo(full).fileName())); return ok();
}
FileResult OcctDocumentService::importFile(const QString &path)
{
    if (QFileInfo(path).suffix().compare(QStringLiteral("ncad"),Qt::CaseInsensitive)==0)
        return fail(QStringLiteral("Use Open for NCAD projects."));
    TopoDS_Shape shape; auto result=cad::readShape(path,shape); if(!result.ok) return result;
    if(!active()) {
        CadDocument doc=fresh({},QFileInfo(path).completeBaseName()); addShape(doc,doc.info.name,shape);
        m_documents.append(doc); m_active=m_documents.size()-1; notify(true);
    } else {
        checkpoint(QStringLiteral("Import %1").arg(QFileInfo(path).fileName())); addShape(*active(),QFileInfo(path).completeBaseName(),shape); changed();
    }
    emit statusMessage(QStringLiteral("Imported %1").arg(QFileInfo(path).fileName())); return ok();
}
FileResult OcctDocumentService::saveAs(const QString &path)
{
    if(!active()) return fail(QStringLiteral("No active document."));
    if(QFileInfo(path).suffix().compare(QStringLiteral("ncad"),Qt::CaseInsensitive)!=0)
        return fail(QStringLiteral("Use .ncad for projects and Export for interchange files."));
    const QString full=canonicalPath(path);
    for(const auto &doc:m_documents) if(doc.info.id!=active()->info.id && doc.info.filePath==full)
        return fail(QStringLiteral("This project is already open in another tab."));
    auto result=writeNative(full,*active()); if(!result.ok) return result;
    active()->info.filePath=full; active()->info.name=QFileInfo(full).completeBaseName(); active()->info.dirty=false;
    active()->savedRevision=active()->scene.revision;
    notify(true); emit statusMessage(QStringLiteral("Saved %1").arg(full)); return ok();
}
void OcctDocumentService::saveDocument()
{
    if(!active() || active()->info.filePath.isEmpty()) { emit statusMessage(QStringLiteral("Use Save As to choose a project file.")); return; }
    const auto result=saveAs(active()->info.filePath); if(!result.ok) emit statusMessage(result.error);
}
FileResult OcctDocumentService::exportFile(const QString &path)
{
    if(!active()) return fail(QStringLiteral("No active document."));
    const auto result=cad::writeShape(path, combined(active()->scene));
    if(result.ok) emit statusMessage(QStringLiteral("Exported %1").arg(path));
    return result;
}
QStringList OcctDocumentService::undoHistory() const
{
    QStringList labels;
    if (const auto *doc = active())
        for (auto it = doc->undo.crbegin(); it != doc->undo.crend(); ++it) labels.append(it->label);
    return labels;
}
QStringList OcctDocumentService::redoHistory() const
{
    QStringList labels;
    if (const auto *doc = active())
        for (auto it = doc->redo.crbegin(); it != doc->redo.crend(); ++it) labels.append(it->label);
    return labels;
}
FileResult OcctDocumentService::backupDocument(const QString &id, const QString &path)
{
    const QString full = canonicalPath(path);
    if (QFileInfo(full).suffix().compare(QStringLiteral("ncad"), Qt::CaseInsensitive) != 0 ||
        QFileInfo::exists(full))
        return fail(QStringLiteral("A backup requires a new .ncad destination."));
    for (const auto &doc : m_documents)
        if (!doc.info.filePath.isEmpty() &&
            doc.info.filePath.compare(full, Qt::CaseInsensitive) == 0)
            return fail(QStringLiteral("Backup cannot overwrite an open project."));
    for (const auto &doc : m_documents)
        if (doc.info.id == id) return writeNative(full, doc);
    return fail(QStringLiteral("The document is no longer open."));
}
FileResult OcctDocumentService::recompute()
{
    auto *doc = active();
    if (!doc) return fail(QStringLiteral("No active document."));
    // Rebuild the stored transforms atomically. Parametric feature recompute is not yet implemented.
    auto candidate = doc->scene;
    try {
        for (auto &body : candidate.bodies) {
            if (!cad::hasGeometry(body.original) || !validTransform(body.state.transform))
                return fail(QStringLiteral("Invalid source geometry: %1").arg(body.state.name));
            body.shape = transformed(body.original, body.state.transform);
            if (!cad::hasGeometry(body.shape))
                return fail(QStringLiteral("Recompute failed: %1").arg(body.state.name));
        }
    } catch (const Standard_Failure &e) { return fail(QString::fromUtf8(e.GetMessageString())); }
    doc->scene = candidate;
    changed(false);
    return ok();
}
void OcctDocumentService::checkpoint(const QString &label)
{
    if (!active()) return;
    auto &d = *active();
    d.undo.append({d.scene, label});
    if (d.undo.size() > 50) d.undo.removeFirst();
    d.redo.clear();
}
void OcctDocumentService::changed(bool markDirty)
{
    if (auto *doc = active()) {
        if (markDirty) doc->scene.revision = doc->nextRevision++;
        doc->info.dirty = doc->scene.revision != doc->savedRevision;
    }
    notify(true);
}
void OcctDocumentService::undo()
{
    if (!canUndo()) return;
    auto &d = *active();
    auto entry = d.undo.takeLast();
    d.redo.append({d.scene, entry.label});
    d.scene = entry.state;
    changed(false);
    emit statusMessage(QStringLiteral("Undid %1").arg(entry.label));
}
void OcctDocumentService::redo()
{
    if (!canRedo()) return;
    auto &d = *active();
    auto entry = d.redo.takeLast();
    d.undo.append({d.scene, entry.label});
    d.scene = entry.state;
    changed(false);
    emit statusMessage(QStringLiteral("Redid %1").arg(entry.label));
}

OcctSceneService::OcctSceneService(OcctDocumentService *documents,QObject *parent)
    :ISceneService(parent),m_documents(documents)
{
    connect(documents,&OcctDocumentService::sceneUpdated,this,[this](){
        emit sceneChanged(); emit selectedBodyChanged(selectedBodyName()); emit planeVisibilityChanged(planeVisibility());
    });
}
QVector<CadBody> OcctSceneService::bodies() const { return m_documents->active()?m_documents->active()->scene.bodies:QVector<CadBody>{}; }
QStringList OcctSceneService::bodyNames() const { QStringList names; for(const auto &b:bodies()) names.append(b.state.name); return names; }
QString OcctSceneService::selectedBodyName() const { return m_documents->active()?m_documents->active()->scene.selectedBody:QString(); }
BodyState OcctSceneService::bodyState(const QString &name) const { for(const auto &b:bodies()) if(b.state.name==name) return b.state; return {}; }
QStringList OcctSceneService::availableMaterials() const { return {QStringLiteral("Steel"),QStringLiteral("Aluminum"),QStringLiteral("Titanium")}; }
PlaneVisibility OcctSceneService::planeVisibility() const { return m_documents->active()?m_documents->active()->scene.planes:PlaneVisibility{}; }
CadBody *OcctSceneService::findBody(const QString &name) { if(auto *doc=m_documents->active()) for(auto &b:doc->scene.bodies) if(b.state.name==name) return &b; return nullptr; }
void OcctSceneService::selectBody(const QString &name)
{
    auto *doc=m_documents->active(); if(!doc||doc->scene.selectedBody==name||(!name.isEmpty()&&!findBody(name))) return;
    doc->scene.selectedBody=name; emit selectedBodyChanged(name);
}
void OcctSceneService::setBodyVisibility(const QString &name,bool visible)
{
    auto *body=findBody(name); if(!body||body->state.visible==visible) return;
    m_documents->checkpoint(QStringLiteral("Change visibility: %1").arg(name)); body=findBody(name); body->state.visible=visible; m_documents->changed();
}
void OcctSceneService::setAllBodiesVisible(bool visible)
{
    auto *doc=m_documents->active(); if(!doc) return;
    bool change=false; for(const auto &b:doc->scene.bodies) if(b.state.visible!=visible) change=true;
    if(!change)return;
    m_documents->checkpoint(QStringLiteral("Change all body visibility")); for(auto &b:doc->scene.bodies)b.state.visible=visible; m_documents->changed();
}
void OcctSceneService::isolateBody(const QString &name)
{
    auto *doc=m_documents->active(); if(!doc||!findBody(name))return;
    m_documents->checkpoint(QStringLiteral("Isolate %1").arg(name)); for(auto &b:doc->scene.bodies)b.state.visible=b.state.name==name; m_documents->changed();
}
void OcctSceneService::removeBody(const QString &name)
{
    auto *doc=m_documents->active(); if(!doc||!findBody(name)) return;
    m_documents->checkpoint(QStringLiteral("Remove %1").arg(name));
    for(int i=0;i<doc->scene.bodies.size();++i) if(doc->scene.bodies[i].state.name==name){doc->scene.bodies.removeAt(i);break;}
    if(doc->scene.selectedBody==name)doc->scene.selectedBody.clear();
    m_documents->changed();
}
void OcctSceneService::setBodyMaterial(const QString &name,const QString &material)
{
    auto *body=findBody(name); if(!body||body->state.material==material) return;
    m_documents->checkpoint(QStringLiteral("Change material: %1").arg(name)); body=findBody(name); body->state.material=material; m_documents->changed();
}
void OcctSceneService::setBodyTransform(const QString &name,const Transform &t)
{
    auto *body=findBody(name); if(!body||body->state.transform==t) return;
    if(!validTransform(t)) {
        emit statusMessage(QStringLiteral("Only finite translations/rotations and positive uniform scale are supported."));
        emit bodyStateChanged(body->state); return;
    }
    try {
        const TopoDS_Shape next=transformed(body->original,t);
        if(!cad::hasGeometry(next)) { emit statusMessage(QStringLiteral("Transformation failed.")); emit bodyStateChanged(body->state); return; }
        m_documents->checkpoint(QStringLiteral("Transform %1").arg(name)); body=findBody(name); body->state.transform=t; body->shape=next; m_documents->changed();
    } catch(const Standard_Failure &e) { emit statusMessage(QString::fromUtf8(e.GetMessageString())); emit bodyStateChanged(body->state); }
}
void OcctSceneService::setPlaneVisibility(const PlaneVisibility &v)
{
    auto *doc=m_documents->active(); if(!doc||doc->scene.planes==v) return;
    m_documents->checkpoint(QStringLiteral("Change origin plane visibility"));
    doc->scene.planes=v; m_documents->changed();
}
void OcctSceneService::requestPlaneFromFace() { emit statusMessage(QStringLiteral("Plane from face is not implemented yet.")); }
void OcctViewportService::setViewPreset(ViewPreset preset) { m_preset=preset; emit viewPresetChanged(preset); }
OcctHistoryService::OcctHistoryService(OcctDocumentService *documents,QObject *parent)
    :ITimelineService(parent),m_documents(documents)
{
    connect(documents,&OcctDocumentService::sceneUpdated,this,[this](){ emit currentStepChanged(currentStep(),stepCount()); });
}
int OcctHistoryService::currentStep() const { const auto *d=m_documents->active(); return d?int(d->undo.size()):0; }
int OcctHistoryService::stepCount() const { const auto *d=m_documents->active(); return d?int(d->undo.size()+d->redo.size()):0; }
void OcctHistoryService::setCurrentStep(int step)
{
    step=qBound(0,step,stepCount());
    while(currentStep()>step&&m_documents->canUndo())m_documents->undo();
    while(currentStep()<step&&m_documents->canRedo())m_documents->redo();
}
OcctBackendHost::OcctBackendHost(QObject *parent):QObject(parent),m_scene(&m_documents),m_timeline(&m_documents) {}
BackendServices OcctBackendHost::services() { return {&m_documents,&m_scene,&m_commands,&m_viewport,&m_timeline}; }

} // namespace ncad
