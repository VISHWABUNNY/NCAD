#include "backend/occt/OcctBackend.h"
#include "backend/occt/CadExchange.h"
#include "core/DesignTypePolicy.h"

#include <BRep_Builder.hxx>
#include <BRepTools.hxx>
#include <BRepAlgoAPI_Fuse.hxx>
#include <BRepBndLib.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepBuilderAPI_Transform.hxx>
#include <BRepFilletAPI_MakeChamfer.hxx>
#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepGProp.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <BRepPrimAPI_MakeRevol.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <BRepPrimAPI_MakeTorus.hxx>
#include <Bnd_Box.hxx>
#include <GProp_GProps.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Compound.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Iterator.hxx>
#include <TopLoc_Location.hxx>
#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Circ.hxx>
#include <gp_Dir.hxx>
#include <gp_Pln.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>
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
            QJsonObject entry{
                {QStringLiteral("id"),s.id}, {QStringLiteral("name"),s.name}, {QStringLiteral("material"),s.material},
                {QStringLiteral("position"),jsonVec(s.transform.position)}, {QStringLiteral("rotation"),jsonVec(s.transform.rotation)},
                {QStringLiteral("scale"),jsonVec(s.transform.scale)}, {QStringLiteral("visible"),s.visible},
                {QStringLiteral("brep"),QString::fromLatin1(QByteArray(bytes.data(), static_cast<qsizetype>(bytes.size())).toBase64())}
            };
            if (!s.componentId.isEmpty()) entry.insert(QStringLiteral("componentId"), s.componentId);
            bodies.append(entry);
        }
        QJsonArray components;
        for (const auto &c : doc.scene.components) {
            components.append(QJsonObject{
                {QStringLiteral("id"), c.id}, {QStringLiteral("name"), c.name},
                {QStringLiteral("visible"), c.visible}, {QStringLiteral("grounded"), c.grounded},
                {QStringLiteral("external"), c.external}, {QStringLiteral("sourcePath"), c.sourcePath}
            });
        }
        QJsonArray joints;
        for (const auto &j : doc.scene.joints) {
            joints.append(QJsonObject{
                {QStringLiteral("id"), j.id}, {QStringLiteral("name"), j.name},
                {QStringLiteral("type"), j.type}, {QStringLiteral("componentA"), j.componentA},
                {QStringLiteral("componentB"), j.componentB}, {QStringLiteral("suppressed"), j.suppressed}
            });
        }
        QJsonArray sketches;
        for (const auto &sk : doc.scene.sketches) {
            sketches.append(QJsonObject{
                {QStringLiteral("id"), sk.id}, {QStringLiteral("name"), sk.name},
                {QStringLiteral("plane"), sk.plane}, {QStringLiteral("visible"), sk.visible}
            });
        }
        QJsonArray sheets;
        for (const auto &sh : doc.scene.drawingSheets) {
            QJsonArray views;
            for (const auto &vw : sh.views) views.append(vw);
            sheets.append(QJsonObject{
                {QStringLiteral("id"), sh.id}, {QStringLiteral("name"), sh.name},
                {QStringLiteral("paperSize"), sh.paperSize}, {QStringLiteral("standard"), sh.standard},
                {QStringLiteral("views"), views}
            });
        }
        auto jsonStrings = [](const QStringList &list) {
            QJsonArray arr;
            for (const auto &s : list) arr.append(s);
            return arr;
        };
        QJsonObject root{
            {QStringLiteral("format"),QStringLiteral("NCAD")},{QStringLiteral("version"),1},
            {QStringLiteral("units"),doc.info.units},{QStringLiteral("designType"),doc.info.designType},
            {QStringLiteral("referencedDesignId"),doc.info.referencedDesignId},
            {QStringLiteral("referencedDesignName"),doc.info.referencedDesignName},
            {QStringLiteral("bodies"),bodies},{QStringLiteral("selection"),doc.scene.selectedBody},
            {QStringLiteral("planes"),QJsonArray{doc.scene.planes.xy,doc.scene.planes.yz,doc.scene.planes.xz}},
            {QStringLiteral("components"),components},{QStringLiteral("activeComponentId"),doc.scene.activeComponentId},
            {QStringLiteral("joints"),joints},{QStringLiteral("sketches"),sketches},
            {QStringLiteral("drawingSheets"),sheets},{QStringLiteral("activeSheetId"),doc.scene.activeSheetId},
            {QStringLiteral("contactSets"),jsonStrings(doc.scene.contactSets)},
            {QStringLiteral("motionStudies"),jsonStrings(doc.scene.motionStudies)},
            {QStringLiteral("constructionItems"),jsonStrings(doc.scene.constructionItems)},
            {QStringLiteral("analyses"),jsonStrings(doc.scene.analyses)}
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
    const QString designType = root.value("designType").toString(QStringLiteral("Part Design"));
    if (!isSupportedDesignType(designType))
        return fail(QStringLiteral("Unsupported design type in NCAD project: %1").arg(designType));
    doc.info.designType = designType;
    doc.info.referencedDesignId = root.value("referencedDesignId").toString();
    doc.info.referencedDesignName = root.value("referencedDesignName").toString();
    const auto planes = root.value("planes").toArray();
    if (planes.size() == 3) doc.scene.planes = {planes[0].toBool(), planes[1].toBool(), planes[2].toBool()};
    auto readStrings = [&](const char *key) {
        QStringList out;
        for (const auto &v : root.value(QLatin1String(key)).toArray()) out.append(v.toString());
        return out;
    };
    doc.scene.contactSets = readStrings("contactSets");
    doc.scene.motionStudies = readStrings("motionStudies");
    doc.scene.constructionItems = readStrings("constructionItems");
    doc.scene.analyses = readStrings("analyses");
    for (const auto &entry : root.value("components").toArray()) {
        const auto o = entry.toObject();
        const QString cid = o.value("id").toString();
        const QString cname = o.value("name").toString();
        if (!cid.isEmpty() && !cname.isEmpty()) {
            doc.scene.components.append({cid, cname, o.value("visible").toBool(true),
                o.value("grounded").toBool(false), o.value("external").toBool(false),
                o.value("sourcePath").toString()});
        }
    }
    doc.scene.activeComponentId = root.value("activeComponentId").toString();
    for (const auto &entry : root.value("joints").toArray()) {
        const auto o = entry.toObject();
        if (!o.value("id").toString().isEmpty() && !o.value("name").toString().isEmpty()) {
            doc.scene.joints.append({o.value("id").toString(), o.value("name").toString(),
                o.value("type").toString(QStringLiteral("Rigid")), o.value("componentA").toString(),
                o.value("componentB").toString(), o.value("suppressed").toBool(false)});
        }
    }
    for (const auto &entry : root.value("sketches").toArray()) {
        const auto o = entry.toObject();
        if (!o.value("id").toString().isEmpty() && !o.value("name").toString().isEmpty()) {
            doc.scene.sketches.append({o.value("id").toString(), o.value("name").toString(),
                o.value("plane").toString(QStringLiteral("XY")), o.value("visible").toBool(true)});
        }
    }
    for (const auto &entry : root.value("drawingSheets").toArray()) {
        const auto o = entry.toObject();
        if (!o.value("id").toString().isEmpty() && !o.value("name").toString().isEmpty()) {
            QStringList views;
            for (const auto &v : o.value("views").toArray()) views.append(v.toString());
            doc.scene.drawingSheets.append({o.value("id").toString(), o.value("name").toString(),
                o.value("paperSize").toString(QStringLiteral("A3")),
                o.value("standard").toString(QStringLiteral("ISO")), views});
        }
    }
    doc.scene.activeSheetId = root.value("activeSheetId").toString();
    try {
        QSet<QString> ids, names;
        for (const auto &entry : root.value("bodies").toArray()) {
            const auto b = entry.toObject();
            CadBody body;
            body.state.id = b.value("id").toString();
            body.state.name = b.value("name").toString();
            body.state.material = b.value("material").toString();
            body.state.visible = b.value("visible").toBool(true);
            body.state.componentId = b.value("componentId").toString();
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
    const DesignType type = designTypeFromString(options.designType);
    const QString normalizedType = designTypeToString(type);
    const QString docName = title.isEmpty() ? QStringLiteral("Untitled %1").arg(m_untitled++) : title;
    CadDocument doc;
    doc.info = {uuid(), docName, options.units, true, normalizedType, {}};
    if (type == DesignType::Assembly || type == DesignType::Hybrid) {
        const QString compId = uuid();
        doc.scene.components.append({compId, QStringLiteral("%1:1").arg(docName), true, true, false, {}});
        doc.scene.activeComponentId = compId;
    } else if (type == DesignType::Drawing) {
        const QString sheetId = uuid();
        doc.scene.drawingSheets.append({sheetId, QStringLiteral("Sheet 1"), QStringLiteral("A3"), QStringLiteral("ISO"), {}});
        doc.scene.activeSheetId = sheetId;
    }
    return doc;
}
void OcctDocumentService::createDocument(const DocumentCreationOptions &options)
{
    m_documents.append(fresh(options)); m_active = m_documents.size()-1; notify(true);
    emit statusMessage(QStringLiteral("Created %1 (%2)").arg(active()->info.name, active()->info.designType));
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
QString OcctDocumentService::addShape(CadDocument &doc, const QString &name, const TopoDS_Shape &shape, const QString &material)
{
    QString unique = name;
    int i=2;
    auto exists=[&](const QString &s){ for(const auto &b:doc.scene.bodies) if(b.state.name==s) return true; return false; };
    while (exists(unique)) unique=QStringLiteral("%1 (%2)").arg(name).arg(i++);
    CadBody body;
    body.state={uuid(), unique, material.isEmpty() ? QStringLiteral("Steel") : material, {}, true, doc.scene.activeComponentId};
    body.original=shape; body.shape=shape;
    doc.scene.bodies.append(body); doc.scene.selectedBody=unique;
    return unique;
}
QString OcctDocumentService::addShapeToActive(const QString &baseName, const TopoDS_Shape &shape, const QString &material)
{
    if (!active()) return {};
    return addShape(*active(), baseName, shape, material);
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
FileResult OcctDocumentService::convertDesignType(const QString &targetDesignType)
{
    auto *doc = active();
    if (!doc) return fail(QStringLiteral("No active document."));
    if (!isSupportedDesignType(targetDesignType))
        return fail(QStringLiteral("Unsupported design type: %1").arg(targetDesignType));
    const DesignType current = designTypeFromString(doc->info.designType);
    const DesignType target = designTypeFromString(targetDesignType);
    const auto check = policy::checkDesignConversion(
        current, target, doc->scene.components, doc->scene.joints, doc->scene.bodies.size());
    if (check.createsLinkedDocument) {
        return createLinkedDrawing();
    }
    if (!check.allowed) {
        return fail(check.reason);
    }
    if (current == target) return ok();

    checkpoint(QStringLiteral("Convert to %1").arg(targetDesignType));
    doc->info.designType = designTypeToString(target);
    if (target == DesignType::Part) {
        doc->scene.components.clear();
        doc->scene.activeComponentId.clear();
        for (auto &body : doc->scene.bodies) {
            body.state.componentId.clear();
        }
    } else if ((target == DesignType::Assembly || target == DesignType::Hybrid) && doc->scene.components.isEmpty()) {
        const QString compId = uuid();
        doc->scene.components.append({compId, QStringLiteral("%1:1").arg(doc->info.name), true, true, false, {}});
        doc->scene.activeComponentId = compId;
        for (auto &body : doc->scene.bodies) {
            if (body.state.componentId.isEmpty()) body.state.componentId = compId;
        }
    }
    changed();
    emit statusMessage(QStringLiteral("Converted %1 to %2").arg(doc->info.name, doc->info.designType));
    return ok();
}
FileResult OcctDocumentService::createLinkedDrawing()
{
    const auto *src = active();
    if (!src) return fail(QStringLiteral("No active 3D design to reference."));
    if (designTypeFromString(src->info.designType) == DesignType::Drawing)
        return fail(QStringLiteral("Active document is already a Drawing."));
    const QString sourceId = src->info.id;
    const QString sourceName = src->info.name;
    const QString sourceUnits = src->info.units;
    const bool hasSourceGeo = !src->scene.bodies.isEmpty();

    CadDocument drawing = fresh({QStringLiteral("Drawing"), sourceUnits},
                                QStringLiteral("%1 Drawing").arg(sourceName));
    drawing.info.referencedDesignId = sourceId;
    drawing.info.referencedDesignName = sourceName;
    if (hasSourceGeo && !drawing.scene.drawingSheets.isEmpty()) {
        drawing.scene.drawingSheets[0].views.append(
            QStringLiteral("Base View (%1)").arg(sourceName));
        const TopoDS_Shape frame = BRepBuilderAPI_MakePolygon(
            gp_Pnt(0, 0, 0), gp_Pnt(70, 0, 0), gp_Pnt(70, 50, 0), gp_Pnt(0, 50, 0), true).Wire();
        addShape(drawing, QStringLiteral("Base View (%1)").arg(sourceName), frame);
    }
    m_documents.append(drawing);
    m_active = m_documents.size() - 1;
    notify(true);
    emit statusMessage(QStringLiteral("Created linked Drawing for %1").arg(sourceName));
    return ok();
}
void OcctDocumentService::checkpoint(const QString &label)
{
    if (!active()) return;
    auto &d = *active();
    d.undo.append({d.scene, label, d.info.designType});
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
    d.redo.append({d.scene, entry.label, d.info.designType});
    d.scene = entry.state;
    if (!entry.designType.isEmpty()) d.info.designType = entry.designType;
    changed(false);
    emit statusMessage(QStringLiteral("Undid %1").arg(entry.label));
}
void OcctDocumentService::redo()
{
    if (!canRedo()) return;
    auto &d = *active();
    auto entry = d.redo.takeLast();
    d.undo.append({d.scene, entry.label, d.info.designType});
    d.scene = entry.state;
    if (!entry.designType.isEmpty()) d.info.designType = entry.designType;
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
void OcctSceneService::requestPlaneFromFace() { emit statusMessage(QStringLiteral("Select a planar face to construct an offset plane.")); }
QVector<ComponentOccurrence> OcctSceneService::components() const { return m_documents->active() ? m_documents->active()->scene.components : QVector<ComponentOccurrence>{}; }
QString OcctSceneService::activeComponentId() const { return m_documents->active() ? m_documents->active()->scene.activeComponentId : QString(); }
QVector<JointInfo> OcctSceneService::joints() const { return m_documents->active() ? m_documents->active()->scene.joints : QVector<JointInfo>{}; }
QVector<SketchInfo> OcctSceneService::sketches() const { return m_documents->active() ? m_documents->active()->scene.sketches : QVector<SketchInfo>{}; }
QVector<DrawingSheetInfo> OcctSceneService::drawingSheets() const { return m_documents->active() ? m_documents->active()->scene.drawingSheets : QVector<DrawingSheetInfo>{}; }
QString OcctSceneService::activeDrawingSheetId() const { return m_documents->active() ? m_documents->active()->scene.activeSheetId : QString(); }
QStringList OcctSceneService::contactSets() const { return m_documents->active() ? m_documents->active()->scene.contactSets : QStringList{}; }
QStringList OcctSceneService::motionStudies() const { return m_documents->active() ? m_documents->active()->scene.motionStudies : QStringList{}; }
QStringList OcctSceneService::constructionItems() const { return m_documents->active() ? m_documents->active()->scene.constructionItems : QStringList{}; }
QStringList OcctSceneService::analyses() const { return m_documents->active() ? m_documents->active()->scene.analyses : QStringList{}; }
void OcctSceneService::setActiveComponent(const QString &componentId)
{
    auto *doc = m_documents->active();
    if (!doc || doc->scene.activeComponentId == componentId) return;
    for (const auto &c : doc->scene.components) {
        if (c.id == componentId) {
            doc->scene.activeComponentId = componentId;
            emit sceneChanged();
            emit statusMessage(QStringLiteral("Active component: %1").arg(c.name));
            return;
        }
    }
}
void OcctSceneService::setComponentVisibility(const QString &componentId, bool visible)
{
    auto *doc = m_documents->active();
    if (!doc) return;
    bool found = false;
    for (const auto &c : doc->scene.components) if (c.id == componentId) found = true;
    if (!found) return;
    m_documents->checkpoint(QStringLiteral("Toggle component visibility"));
    for (auto &c : doc->scene.components) if (c.id == componentId) c.visible = visible;
    for (auto &b : doc->scene.bodies) if (b.state.componentId == componentId) b.state.visible = visible;
    m_documents->changed();
}
void OcctSceneService::addComponent(const QString &name)
{
    auto *doc = m_documents->active();
    if (!doc) return;
    const DesignType type = designTypeFromString(doc->info.designType);
    const bool externalInsert = name.contains(QStringLiteral("External"), Qt::CaseInsensitive);
    const auto check = policy::checkCommandAvailability(
        type, externalInsert ? QStringLiteral("insert component") : QStringLiteral("new component"));
    if (!check.allowed) {
        emit statusMessage(check.reason);
        return;
    }
    const QString base = name.trimmed().isEmpty() ? QStringLiteral("Component") : name.trimmed();
    int index = doc->scene.components.size() + 1;
    QString unique = QStringLiteral("%1:%2").arg(base).arg(index);
    auto exists = [&](const QString &s) {
        for (const auto &c : doc->scene.components) if (c.name == s) return true;
        return false;
    };
    while (exists(unique)) unique = QStringLiteral("%1:%2").arg(base).arg(++index);
    m_documents->checkpoint(QStringLiteral("Add Component: %1").arg(unique));
    const QString cid = uuid();
    doc->scene.components.append({cid, unique, true, false, externalInsert, {}});
    doc->scene.activeComponentId = cid;
    m_documents->changed();
    emit statusMessage(QStringLiteral("Added component %1").arg(unique));
}
void OcctSceneService::addDrawingSheet(const QString &name)
{
    auto *doc = m_documents->active();
    if (!doc || designTypeFromString(doc->info.designType) != DesignType::Drawing) return;
    const int n = doc->scene.drawingSheets.size() + 1;
    const QString sheetName = name.trimmed().isEmpty() ? QStringLiteral("Sheet %1").arg(n) : name.trimmed();
    m_documents->checkpoint(QStringLiteral("Add %1").arg(sheetName));
    const QString sid = uuid();
    doc->scene.drawingSheets.append({sid, sheetName, QStringLiteral("A3"), QStringLiteral("ISO"), {}});
    doc->scene.activeSheetId = sid;
    m_documents->changed();
    emit statusMessage(QStringLiteral("Added %1").arg(sheetName));
}
void OcctSceneService::setActiveDrawingSheet(const QString &sheetId)
{
    auto *doc = m_documents->active();
    if (!doc || doc->scene.activeSheetId == sheetId) return;
    for (const auto &sh : doc->scene.drawingSheets) {
        if (sh.id == sheetId) {
            doc->scene.activeSheetId = sheetId;
            emit sceneChanged();
            emit statusMessage(QStringLiteral("Active sheet: %1").arg(sh.name));
            return;
        }
    }
}

OcctCommandService::OcctCommandService(OcctDocumentService *documents, OcctSceneService *scene, QObject *parent)
    : ICommandService(parent), m_documents(documents), m_scene(scene)
{
    m_commands = {
        {QStringLiteral("select"), QStringLiteral("Select"), QStringLiteral("Select"), QStringLiteral("Esc")},
        {QStringLiteral("sketch"), QStringLiteral("Create Sketch"), QStringLiteral("Create"), QStringLiteral("S")},
        {QStringLiteral("box"), QStringLiteral("Box"), QStringLiteral("Create"), {}},
        {QStringLiteral("cylinder"), QStringLiteral("Cylinder"), QStringLiteral("Create"), {}},
        {QStringLiteral("sphere"), QStringLiteral("Sphere"), QStringLiteral("Create"), {}},
        {QStringLiteral("torus"), QStringLiteral("Torus"), QStringLiteral("Create"), {}},
        {QStringLiteral("extrude"), QStringLiteral("Extrude"), QStringLiteral("Solid"), QStringLiteral("E")},
        {QStringLiteral("revolve"), QStringLiteral("Revolve"), QStringLiteral("Solid"), QStringLiteral("R")},
        {QStringLiteral("fillet"), QStringLiteral("Fillet"), QStringLiteral("Modify"), QStringLiteral("F")},
        {QStringLiteral("chamfer"), QStringLiteral("Chamfer"), QStringLiteral("Modify"), {}},
        {QStringLiteral("combine"), QStringLiteral("Combine"), QStringLiteral("Modify"), {}},
        {QStringLiteral("move"), QStringLiteral("Move / Copy"), QStringLiteral("Modify"), QStringLiteral("M")},
        {QStringLiteral("new_component"), QStringLiteral("New Component"), QStringLiteral("Assemble"), {}},
        {QStringLiteral("joint"), QStringLiteral("Joint"), QStringLiteral("Assemble"), QStringLiteral("J")},
        {QStringLiteral("base_view"), QStringLiteral("Base View"), QStringLiteral("Drawing"), {}},
        {QStringLiteral("projected_view"), QStringLiteral("Projected View"), QStringLiteral("Drawing"), {}},
        {QStringLiteral("new_sheet"), QStringLiteral("New Sheet"), QStringLiteral("Drawing"), {}},
        {QStringLiteral("measure"), QStringLiteral("Measure"), QStringLiteral("Inspect"), QStringLiteral("I")},
        {QStringLiteral("bounding_box"), QStringLiteral("Bounding Box"), QStringLiteral("Inspect"), {}},
        {QStringLiteral("orbit"), QStringLiteral("Orbit"), QStringLiteral("View"), {}},
        {QStringLiteral("pan"), QStringLiteral("Pan"), QStringLiteral("View"), {}},
        {QStringLiteral("zoom"), QStringLiteral("Zoom"), QStringLiteral("View"), {}}
    };
}
QVector<CommandDescriptor> OcctCommandService::availableCommands() const { return m_commands; }
QString OcctCommandService::activeToolId() const { return m_activeTool; }
void OcctCommandService::setActiveTool(const QString &toolId)
{
    if (m_activeTool == toolId) return;
    m_activeTool = toolId;
    emit activeToolChanged(m_activeTool);
}
void OcctCommandService::setWorkspaceContext(WorkspaceMode mode, RibbonTab tab)
{
    m_workspace = mode;
    m_tab = tab;
}
void OcctCommandService::executeCommand(const QString &commandIdOrLabel)
{
    const QString trimmed = commandIdOrLabel.trimmed();
    if (trimmed.isEmpty()) return;
    const QString key = trimmed.toLower();
    if (key == QStringLiteral("select") || key == QStringLiteral("window selection") ||
        key == QStringLiteral("orbit") || key == QStringLiteral("free orbit") ||
        key == QStringLiteral("constrained orbit") || key == QStringLiteral("pan") ||
        key == QStringLiteral("zoom")) {
        setActiveTool(key.contains(QStringLiteral("orbit")) ? QStringLiteral("orbit") :
                      key == QStringLiteral("window selection") ? QStringLiteral("select") : key);
        return;
    }

    auto *doc = m_documents->active();
    if (!doc) {
        emit statusMessage(QStringLiteral("Open or create a design first."));
        return;
    }
    const DesignType dtype = designTypeFromString(doc->info.designType);
    const auto avail = policy::checkCommandAvailability(dtype, key);
    if (!avail.allowed) {
        emit statusMessage(avail.reason);
        return;
    }
    const double offset = static_cast<double>(doc->scene.bodies.size()) * 45.0;

    auto addSolid = [&](const QString &label, const TopoDS_Shape &shape) {
        if (!cad::hasGeometry(shape)) {
            emit statusMessage(QStringLiteral("%1 failed to generate geometry.").arg(label));
            return;
        }
        m_documents->checkpoint(QStringLiteral("Create %1").arg(label));
        const QString created = m_documents->addShapeToActive(label, shape);
        m_documents->changed();
        emit commandExecuted(key, QStringLiteral("Created %1").arg(created));
        emit statusMessage(QStringLiteral("Created %1").arg(created));
    };

    try {
        if (key == QStringLiteral("box") || key == QStringLiteral("create box") ||
            key == QStringLiteral("extrude")) {
            if (dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("3D solids cannot be created in a Drawing document."));
                return;
            }
            addSolid(key == QStringLiteral("extrude") ? QStringLiteral("Extrude") : QStringLiteral("Box"),
                     BRepPrimAPI_MakeBox(gp_Pnt(offset, 0.0, 0.0), 40.0, 30.0, 20.0).Shape());
            return;
        }
        if (key == QStringLiteral("cylinder")) {
            if (dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("3D solids cannot be created in a Drawing document."));
                return;
            }
            gp_Ax2 ax(gp_Pnt(offset + 15.0, 15.0, 0.0), gp_Dir(0, 0, 1));
            addSolid(QStringLiteral("Cylinder"), BRepPrimAPI_MakeCylinder(ax, 15.0, 40.0).Shape());
            return;
        }
        if (key == QStringLiteral("sphere")) {
            if (dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("3D solids cannot be created in a Drawing document."));
                return;
            }
            addSolid(QStringLiteral("Sphere"), BRepPrimAPI_MakeSphere(gp_Pnt(offset + 18.0, 18.0, 18.0), 18.0).Shape());
            return;
        }
        if (key == QStringLiteral("torus")) {
            if (dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("3D solids cannot be created in a Drawing document."));
                return;
            }
            gp_Ax2 ax(gp_Pnt(offset + 25.0, 25.0, 8.0), gp_Dir(0, 0, 1));
            addSolid(QStringLiteral("Torus"), BRepPrimAPI_MakeTorus(ax, 20.0, 6.0).Shape());
            return;
        }
        if (key == QStringLiteral("revolve")) {
            if (dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("3D solids cannot be created in a Drawing document."));
                return;
            }
            BRepBuilderAPI_MakePolygon poly(gp_Pnt(8, 0, 0), gp_Pnt(20, 0, 0), gp_Pnt(20, 0, 25), gp_Pnt(8, 0, 25), true);
            TopoDS_Face profile = BRepBuilderAPI_MakeFace(poly.Wire()).Face();
            TopoDS_Shape rev = BRepPrimAPI_MakeRevol(profile, gp_Ax1(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1))).Shape();
            gp_Trsf tr; tr.SetTranslation(gp_Vec(offset, 0, 0));
            addSolid(QStringLiteral("Revolve"), rev.Moved(TopLoc_Location(tr)));
            return;
        }
        if (key == QStringLiteral("fillet") || key == QStringLiteral("chamfer")) {
            const QString targetName = doc->scene.selectedBody.isEmpty() && !doc->scene.bodies.isEmpty()
                ? doc->scene.bodies.first().state.name : doc->scene.selectedBody;
            CadBody *target = nullptr;
            for (auto &b : doc->scene.bodies) if (b.state.name == targetName) { target = &b; break; }
            if (!target || !TopExp_Explorer(target->shape, TopAbs_SOLID).More()) {
                emit statusMessage(QStringLiteral("Select a solid body before applying %1.").arg(trimmed));
                return;
            }
            TopoDS_Shape next;
            if (key == QStringLiteral("fillet")) {
                BRepFilletAPI_MakeFillet mk(target->shape);
                for (TopExp_Explorer ex(target->shape, TopAbs_EDGE); ex.More(); ex.Next()) {
                    mk.Add(2.0, TopoDS::Edge(ex.Current()));
                }
                mk.Build();
                if (mk.IsDone()) next = mk.Shape();
            } else {
                BRepFilletAPI_MakeChamfer mk(target->shape);
                for (TopExp_Explorer ex(target->shape, TopAbs_EDGE); ex.More(); ex.Next()) {
                    mk.Add(1.5, TopoDS::Edge(ex.Current()));
                }
                mk.Build();
                if (mk.IsDone()) next = mk.Shape();
            }
            if (!cad::hasGeometry(next)) {
                emit statusMessage(QStringLiteral("%1 could not be computed on %2.").arg(trimmed, targetName));
                return;
            }
            m_documents->checkpoint(QStringLiteral("%1 %2").arg(trimmed, targetName));
            for (auto &b : doc->scene.bodies) if (b.state.name == targetName) {
                b.original = next;
                b.shape = transformed(next, b.state.transform);
                break;
            }
            m_documents->changed();
            emit commandExecuted(key, QStringLiteral("Applied %1 to %2").arg(trimmed, targetName));
            emit statusMessage(QStringLiteral("Applied %1 to %2").arg(trimmed, targetName));
            return;
        }
        if (key == QStringLiteral("combine") || key == QStringLiteral("boolean")) {
            if (doc->scene.bodies.size() < 2) {
                emit statusMessage(QStringLiteral("Combine requires at least two bodies in the document."));
                return;
            }
            const TopoDS_Shape &a = doc->scene.bodies[0].shape;
            const TopoDS_Shape &b = doc->scene.bodies[1].shape;
            BRepAlgoAPI_Fuse fuse(a, b);
            fuse.Build();
            if (!fuse.IsDone() || !cad::hasGeometry(fuse.Shape())) {
                emit statusMessage(QStringLiteral("Boolean Combine failed."));
                return;
            }
            m_documents->checkpoint(QStringLiteral("Combine bodies"));
            doc->scene.bodies[0].original = fuse.Shape();
            doc->scene.bodies[0].shape = fuse.Shape();
            doc->scene.bodies[0].state.transform = {};
            doc->scene.bodies.removeAt(1);
            doc->scene.selectedBody = doc->scene.bodies[0].state.name;
            m_documents->changed();
            emit statusMessage(QStringLiteral("Combined into %1").arg(doc->scene.selectedBody));
            return;
        }
        if (key == QStringLiteral("move / copy") || key == QStringLiteral("move")) {
            const QString targetName = doc->scene.selectedBody;
            if (targetName.isEmpty()) {
                emit statusMessage(QStringLiteral("Select a body to move."));
                return;
            }
            BodyState state = m_scene->bodyState(targetName);
            state.transform.position.x += 20.0;
            m_scene->setBodyTransform(targetName, state.transform);
            emit statusMessage(QStringLiteral("Moved %1 (+20 mm X)").arg(targetName));
            return;
        }
        if (key == QStringLiteral("create sketch") || key == QStringLiteral("sketch") ||
            key == QStringLiteral("edit sketch")) {
            m_documents->checkpoint(QStringLiteral("Create Sketch"));
            const int idx = doc->scene.sketches.size() + 1;
            doc->scene.sketches.append({uuid(), QStringLiteral("Sketch %1").arg(idx), QStringLiteral("XY"), true});
            m_documents->changed();
            setActiveTool(QStringLiteral("sketch"));
            emit commandExecuted(QStringLiteral("sketch"), QStringLiteral("Started Sketch %1").arg(idx));
            return;
        }
        if (key == QStringLiteral("finish sketch") || key == QStringLiteral("cancel sketch")) {
            setActiveTool(QStringLiteral("select"));
            emit statusMessage(key == QStringLiteral("finish sketch") ? QStringLiteral("Finished Sketch") : QStringLiteral("Cancelled Sketch"));
            return;
        }
        if (key == QStringLiteral("line") || key == QStringLiteral("2-point rectangle") ||
            key == QStringLiteral("rectangle") || key == QStringLiteral("center diameter circle") ||
            key == QStringLiteral("circle")) {
            TopoDS_Shape sketchShape;
            if (key.contains(QStringLiteral("circle"))) {
                gp_Circ c(gp_Ax2(gp_Pnt(offset, 0, 0), gp_Dir(0, 0, 1)), 15.0);
                sketchShape = BRepBuilderAPI_MakeEdge(c).Edge();
            } else if (key.contains(QStringLiteral("rectangle"))) {
                sketchShape = BRepBuilderAPI_MakePolygon(
                    gp_Pnt(offset, 0, 0), gp_Pnt(offset + 40, 0, 0),
                    gp_Pnt(offset + 40, 30, 0), gp_Pnt(offset, 30, 0), true).Wire();
            } else {
                sketchShape = BRepBuilderAPI_MakeEdge(gp_Pnt(offset, 0, 0), gp_Pnt(offset + 40, 25, 0)).Edge();
            }
            addSolid(trimmed, sketchShape);
            return;
        }
        if (key == QStringLiteral("new component") || key == QStringLiteral("component") ||
            key == QStringLiteral("create component") || key == QStringLiteral("create internal component")) {
            m_scene->addComponent(QStringLiteral("Internal Component"));
            return;
        }
        if (key == QStringLiteral("insert component") || key == QStringLiteral("insert external component") ||
            key == QStringLiteral("insert_component")) {
            m_scene->addComponent(QStringLiteral("External Component"));
            return;
        }
        if (key == QStringLiteral("contact set")) {
            m_documents->checkpoint(QStringLiteral("Add Contact Set"));
            doc->scene.contactSets.append(QStringLiteral("Contact Set %1").arg(doc->scene.contactSets.size() + 1));
            m_documents->changed();
            emit statusMessage(QStringLiteral("Added %1").arg(doc->scene.contactSets.last()));
            return;
        }
        if (key == QStringLiteral("motion study")) {
            m_documents->checkpoint(QStringLiteral("Add Motion Study"));
            doc->scene.motionStudies.append(QStringLiteral("Motion Study %1").arg(doc->scene.motionStudies.size() + 1));
            m_documents->changed();
            emit statusMessage(QStringLiteral("Added %1").arg(doc->scene.motionStudies.last()));
            return;
        }
        if (key == QStringLiteral("create linked drawing")) {
            const auto res = m_documents->createLinkedDrawing();
            if (!res.ok) emit statusMessage(res.error);
            return;
        }
        if (key == QStringLiteral("joint") || key == QStringLiteral("as-built joint") ||
            key == QStringLiteral("rigid group")) {
            if (dtype == DesignType::Part || dtype == DesignType::Drawing) {
                emit statusMessage(QStringLiteral("Joints require Assembly Design or Hybrid Design."));
                return;
            }
            if (doc->scene.components.size() < 2) {
                emit statusMessage(QStringLiteral("Add at least two components before creating a %1.").arg(trimmed));
                return;
            }
            m_documents->checkpoint(QStringLiteral("Add %1").arg(trimmed));
            const int jn = doc->scene.joints.size() + 1;
            doc->scene.joints.append({
                uuid(), QStringLiteral("%1 %2").arg(trimmed).arg(jn), trimmed,
                doc->scene.components[0].name, doc->scene.components[1].name, false
            });
            m_documents->changed();
            emit statusMessage(QStringLiteral("Created %1 %2").arg(trimmed).arg(jn));
            return;
        }
        if (key == QStringLiteral("new sheet") || key == QStringLiteral("add sheet")) {
            m_scene->addDrawingSheet({});
            return;
        }
        if (key == QStringLiteral("base view") || key == QStringLiteral("projected view") ||
            key == QStringLiteral("section view") || key == QStringLiteral("detail view")) {
            if (dtype != DesignType::Drawing) {
                emit statusMessage(QStringLiteral("Drawing views are created inside a Drawing document."));
                return;
            }
            m_documents->checkpoint(QStringLiteral("Add %1").arg(trimmed));
            if (doc->scene.drawingSheets.isEmpty()) {
                doc->scene.drawingSheets.append({uuid(), QStringLiteral("Sheet 1"), QStringLiteral("A3"), QStringLiteral("ISO"), {}});
                doc->scene.activeSheetId = doc->scene.drawingSheets.first().id;
            }
            for (auto &sh : doc->scene.drawingSheets) {
                if (sh.id == doc->scene.activeSheetId) {
                    const QString viewName = QStringLiteral("%1 %2").arg(trimmed).arg(sh.views.size() + 1);
                    sh.views.append(viewName);
                    break;
                }
            }
            const double vx = static_cast<double>(doc->scene.bodies.size()) * 90.0;
            const TopoDS_Shape frame = BRepBuilderAPI_MakePolygon(
                gp_Pnt(vx, 0, 0), gp_Pnt(vx + 70, 0, 0),
                gp_Pnt(vx + 70, 50, 0), gp_Pnt(vx, 50, 0), true).Wire();
            m_documents->addShapeToActive(trimmed, frame);
            m_documents->changed();
            emit statusMessage(QStringLiteral("Placed %1 on active drawing sheet").arg(trimmed));
            return;
        }
        if (key == QStringLiteral("measure") || key == QStringLiteral("bounding box") ||
            key == QStringLiteral("properties")) {
            const TopoDS_Shape targetShape = [&]() -> TopoDS_Shape {
                for (const auto &b : doc->scene.bodies) {
                    if (b.state.name == doc->scene.selectedBody) return b.shape;
                }
                return combined(doc->scene);
            }();
            if (!cad::hasGeometry(targetShape)) {
                emit statusMessage(QStringLiteral("No geometry in the active document to measure."));
                return;
            }
            Bnd_Box box;
            BRepBndLib::Add(targetShape, box);
            Standard_Real xmin, ymin, zmin, xmax, ymax, zmax;
            box.Get(xmin, ymin, zmin, xmax, ymax, zmax);
            GProp_GProps vprops, sprops;
            BRepGProp::VolumeProperties(targetShape, vprops);
            BRepGProp::SurfaceProperties(targetShape, sprops);
            const QString report = QStringLiteral("Bounds: %1 x %2 x %3 mm | Area: %4 mm2 | Volume: %5 mm3")
                .arg(xmax - xmin, 0, 'f', 2)
                .arg(ymax - ymin, 0, 'f', 2)
                .arg(zmax - zmin, 0, 'f', 2)
                .arg(sprops.Mass(), 0, 'f', 2)
                .arg(vprops.Mass(), 0, 'f', 2);
            if (dtype == DesignType::Part || dtype == DesignType::Hybrid) {
                doc->scene.analyses.append(report);
                if (doc->scene.analyses.size() > 10) doc->scene.analyses.removeFirst();
                m_documents->changed(false);
            }
            emit commandExecuted(key, report);
            emit statusMessage(report);
            return;
        }
    } catch (const Standard_Failure &e) {
        emit statusMessage(QString::fromUtf8(e.GetMessageString()));
        return;
    }

    emit commandExecuted(key, QStringLiteral("%1 (%2)").arg(trimmed, doc->info.designType));
    emit statusMessage(QStringLiteral("%1 ready in %2").arg(trimmed, doc->info.designType));
}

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
OcctBackendHost::OcctBackendHost(QObject *parent)
    : QObject(parent), m_scene(&m_documents), m_commands(&m_documents, &m_scene), m_timeline(&m_documents) {}
BackendServices OcctBackendHost::services() { return {&m_documents,&m_scene,&m_commands,&m_viewport,&m_timeline}; }

} // namespace ncad
