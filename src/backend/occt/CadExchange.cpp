#include "backend/occt/CadExchange.h"

#include <BRep_Builder.hxx>
#include <BRep_Tool.hxx>
#include <BRepTools.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepAdaptor_Curve.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <GCPnts_QuasiUniformDeflection.hxx>
#include <IGESControl_Reader.hxx>
#include <IGESControl_Writer.hxx>
#include <STEPControl_Reader.hxx>
#include <STEPControl_Writer.hxx>
#include <StlAPI_Writer.hxx>
#include <RWStl.hxx>
#include <RWObj_CafReader.hxx>
#include <TDocStd_Document.hxx>
#include <XCAFDoc_DocumentTool.hxx>
#include <XCAFDoc_ShapeTool.hxx>
#include <TCollection_AsciiString.hxx>
#include <RWMesh_CoordinateSystem.hxx>
#include <TCollection_ExtendedString.hxx>
#include <Message_ProgressRange.hxx>
#include <Poly_Triangulation.hxx>
#include <Standard_Failure.hxx>
#include <TopExp_Explorer.hxx>
#include <TopExp.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Compound.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Vertex.hxx>
#include <TopLoc_Location.hxx>
#include <algorithm>
#include <TopoDS_Iterator.hxx>
#include <gp_Circ.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTextStream>
#include <QVector>
#include <cmath>
#include <exception>
#include <numbers>
#include <sstream>

namespace ncad::cad {
namespace {

FileResult fail(const QString &error) { return {false, error}; }
FileResult ok() { return {true, {}}; }
QString suffix(const QString &path) { return QFileInfo(path).suffix().toLower(); }
QString occError(const Standard_Failure &failure)
{
    return failure.GetMessageString() ? QString::fromUtf8(failure.GetMessageString()) : QStringLiteral("OpenCascade failed.");
}
bool real(const QString &s, double &value)
{
    bool valid = false;
    value = s.trimmed().toDouble(&valid);
    return valid && std::isfinite(value);
}

struct DxfPair { int code; QString value; };
double dxfNumber(const QVector<DxfPair> &data, int code, double fallback = 0.0)
{
    for (const auto &p : data) if (p.code == code) {
        double value;
        if (!real(p.value, value)) throw Standard_Failure("Invalid DXF numeric value");
        return value;
    }
    return fallback;
}
bool hasCode(const QVector<DxfPair> &data, int code)
{
    for (const auto &p : data) if (p.code == code) return true;
    return false;
}
FileResult readDxf(const QString &path, TopoDS_Shape &shape)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return fail(file.errorString());
    QTextStream in(&file);
    QVector<DxfPair> pairs;
    while (!in.atEnd()) {
        const QString codeLine = in.readLine();
        if (in.atEnd()) return fail(QStringLiteral("Invalid or binary DXF; ASCII group pairs are required."));
        bool valid = false;
        const int code = codeLine.trimmed().toInt(&valid);
        const QString value = in.readLine().trimmed();
        if (!valid) return fail(QStringLiteral("Invalid or binary DXF; ASCII group pairs are required."));
        pairs.append({code, value});
    }
    double scale = 1.0;
    for (qsizetype i = 0; i + 1 < pairs.size(); ++i) {
        if (pairs[i].code == 9 && pairs[i].value == QStringLiteral("$INSUNITS")) {
            switch (pairs[i + 1].value.toInt()) {
            case 0: case 4: scale = 1.0; break;
            case 1: scale = 25.4; break;
            case 2: scale = 304.8; break;
            case 5: scale = 10.0; break;
            case 6: scale = 1000.0; break;
            default: return fail(QStringLiteral("This DXF unit code is not supported yet."));
            }
        }
    }
    BRep_Builder builder;
    TopoDS_Compound compound;
    builder.MakeCompound(compound);
    bool entities = false;
    int count = 0;
    for (qsizetype i = 0; i < pairs.size();) {
        const auto pair = pairs[i++];
        if (pair.code != 0) continue;
        const QString type = pair.value.toUpper();
        if (type == QStringLiteral("SECTION") && i < pairs.size()) {
            entities = pairs[i].code == 2 && pairs[i].value.toUpper() == QStringLiteral("ENTITIES");
            continue;
        }
        if (type == QStringLiteral("ENDSEC")) { entities = false; continue; }
        if (!entities) continue;
        QVector<DxfPair> data;
        while (i < pairs.size() && pairs[i].code != 0) data.append(pairs[i++]);
        auto pt = [&](int x, int y, int z) {
            return gp_Pnt(scale * dxfNumber(data, x), scale * dxfNumber(data, y), scale * dxfNumber(data, z));
        };
        if (dxfNumber(data, 210) != 0 || dxfNumber(data, 220) != 0 || dxfNumber(data, 230, 1) != 1)
            return fail(QStringLiteral("DXF non-default extrusion directions are not supported."));
        auto addLine = [&](const gp_Pnt &a, const gp_Pnt &b) {
            if (a.Distance(b) <= 1e-9) return;
            BRepBuilderAPI_MakeEdge edge(a, b);
            if (edge.IsDone()) { builder.Add(compound, edge.Edge()); ++count; }
        };
        if (type == QStringLiteral("LINE")) {
            if (!hasCode(data, 10) || !hasCode(data, 20) || !hasCode(data, 11) || !hasCode(data, 21))
                return fail(QStringLiteral("A DXF LINE is missing coordinates."));
            addLine(pt(10, 20, 30), pt(11, 21, 31));
        } else if (type == QStringLiteral("POINT")) {
            if (!hasCode(data, 10) || !hasCode(data, 20)) return fail(QStringLiteral("DXF POINT is missing coordinates."));
            builder.Add(compound, BRepBuilderAPI_MakeVertex(pt(10, 20, 30)).Vertex()); ++count;
        } else if (type == QStringLiteral("CIRCLE") || type == QStringLiteral("ARC")) {
            if (!hasCode(data, 10) || !hasCode(data, 20)) return fail(QStringLiteral("DXF arc/circle is missing its centre."));
            const double radius = scale * dxfNumber(data, 40);
            if (radius <= 0) return fail(QStringLiteral("Invalid DXF circle radius."));
            const gp_Circ circle(gp_Ax2(pt(10, 20, 30), gp_Dir(0, 0, 1), gp_Dir(1, 0, 0)), radius);
            if (type == QStringLiteral("CIRCLE")) {
                BRepBuilderAPI_MakeEdge edge(circle);
                if (!edge.IsDone()) return fail(QStringLiteral("Could not construct DXF circle."));
                builder.Add(compound, edge.Edge());
            } else {
                if (!hasCode(data, 50) || !hasCode(data, 51)) return fail(QStringLiteral("DXF ARC is missing angles."));
                const double a = dxfNumber(data, 50) * std::numbers::pi / 180.0;
                double b = dxfNumber(data, 51) * std::numbers::pi / 180.0;
                if (b <= a) b += 2 * std::numbers::pi;
                if (b <= a || b - a > 2 * std::numbers::pi) return fail(QStringLiteral("Invalid DXF arc angles."));
                BRepBuilderAPI_MakeEdge edge(circle, a, b);
                if (!edge.IsDone()) return fail(QStringLiteral("Could not construct DXF arc."));
                builder.Add(compound, edge.Edge());
            }
            ++count;
        } else if (type == QStringLiteral("LWPOLYLINE")) {
            QVector<gp_Pnt> pts;
            const double elevation = scale * dxfNumber(data, 38);
            for (qsizetype j = 0; j < data.size(); ++j) {
                if (data[j].code == 42) {
                    double bulge;
                    if (!real(data[j].value, bulge) || bulge != 0)
                        return fail(QStringLiteral("Curved DXF polyline bulges require a fuller translator."));
                }
                if (data[j].code == 10) {
                    double x, y;
                    if (!real(data[j].value, x) || j + 1 >= data.size() ||
                        data[j + 1].code != 20 || !real(data[j + 1].value, y))
                        return fail(QStringLiteral("Invalid DXF polyline vertex."));
                    pts.append(gp_Pnt(x * scale, y * scale, elevation));
                }
            }
            if (pts.size() < 2) return fail(QStringLiteral("DXF polyline needs at least two points."));
            for (qsizetype j = 1; j < pts.size(); ++j) addLine(pts[j - 1], pts[j]);
            if (static_cast<int>(dxfNumber(data, 70)) & 1) addLine(pts.last(), pts.first());
        } else {
            return fail(QStringLiteral("Unsupported DXF entity: %1. Export a simplified ASCII DXF or STEP.").arg(type));
        }
    }
    if (!count) return fail(QStringLiteral("No supported geometry found in the DXF ENTITIES section."));
    shape = compound;
    return ok();
}

FileResult writeDxf(const QString &path, const TopoDS_Shape &shape)
{
    if (hasMeshOnlyFaces(shape)) return fail(QStringLiteral("DXF cannot export triangulated mesh bodies in this version."));
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return fail(file.errorString());
    QTextStream out(&file);
    out.setLocale(QLocale::c());
    out.setRealNumberPrecision(15);
    out << "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n9\n$INSUNITS\n70\n4\n0\nENDSEC\n0\nSECTION\n2\nENTITIES\n";
    auto writePoint = [&](const gp_Pnt &a, int offset) {
        out << (10 + offset) << '\n' << a.X() << '\n' << (20 + offset) << '\n' << a.Y() << '\n' << (30 + offset) << '\n' << a.Z() << '\n';
    };
    int count = 0;
    TopTools_IndexedMapOfShape edges; TopExp::MapShapes(shape, TopAbs_EDGE, edges);
    for (int e=1; e<=edges.Extent(); ++e) {
        const TopoDS_Edge edge = TopoDS::Edge(edges(e));
        if (BRep_Tool::Degenerated(edge)) continue;
        BRepAdaptor_Curve curve(edge);
        GCPnts_QuasiUniformDeflection samples(curve, 0.1);
        if (!samples.IsDone() || samples.NbPoints() < 2)
            return fail(QStringLiteral("A DXF edge could not be discretised."));
        for (int i = 1; i < samples.NbPoints(); ++i) {
            out << "0\nLINE\n8\n0\n";
            writePoint(samples.Value(i), 0); writePoint(samples.Value(i + 1), 1); ++count;
        }
    }
    for (TopExp_Explorer ex(shape, TopAbs_VERTEX, TopAbs_EDGE); ex.More(); ex.Next()) {
        out << "0\nPOINT\n8\n0\n";
        writePoint(BRep_Tool::Pnt(TopoDS::Vertex(ex.Current())), 0); ++count;
    }
    if (!count) return fail(QStringLiteral("No edges or points can be exported as DXF."));
    out << "0\nENDSEC\n0\nEOF\n"; out.flush();
    if (out.status() != QTextStream::Ok || !file.commit()) return fail(file.errorString());
    return ok();
}

bool meshFaces(const TopoDS_Shape &shape)
{
    bool any = false;
    for (TopExp_Explorer ex(shape, TopAbs_FACE); ex.More(); ex.Next()) {
        const TopoDS_Face face = TopoDS::Face(ex.Current());
        TopLoc_Location loc;
        if (BRep_Tool::Triangulation(face, loc).IsNull() && !BRep_Tool::Surface(face).IsNull()) {
            BRepMesh_IncrementalMesh mesh(face, 0.1, false, 0.5);
        }
        const auto tri = BRep_Tool::Triangulation(face, loc);
        if (tri.IsNull() || tri->NbTriangles() <= 0) return false;
        any = true;
    }
    return any;
}

FileResult writeObj(const QString &path, const TopoDS_Shape &shape)
{
    if (!meshFaces(shape)) return fail(QStringLiteral("OBJ requires tessellatable surfaces or meshes."));
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return fail(file.errorString());
    QTextStream out(&file); out.setLocale(QLocale::c()); out.setRealNumberPrecision(15);
    out << "# NCAD geometry, millimetres\n";
    qint64 base = 0;
    for (TopExp_Explorer ex(shape, TopAbs_FACE); ex.More(); ex.Next()) {
        const auto face = TopoDS::Face(ex.Current());
        TopLoc_Location location;
        auto tri = BRep_Tool::Triangulation(face, location);
        for (int i = 1; i <= tri->NbNodes(); ++i) {
            const gp_Pnt pt = tri->Node(i).Transformed(location.Transformation());
            out << "v " << pt.X() << ' ' << pt.Y() << ' ' << pt.Z() << '\n';
        }
        for (int i = 1; i <= tri->NbTriangles(); ++i) {
            int a,b,c; tri->Triangle(i).Get(a,b,c);
            if (face.Orientation() == TopAbs_REVERSED) std::swap(b,c);
            out << "f " << base+a << ' ' << base+b << ' ' << base+c << '\n';
        }
        base += tri->NbNodes();
    }
    out.flush();
    if (out.status() != QTextStream::Ok || !file.commit()) return fail(file.errorString());
    return ok();
}

FileResult atomicCopy(const QString &source, const QString &dest)
{
    QFile in(source);
    QSaveFile out(dest);
    if (!in.open(QIODevice::ReadOnly) || in.size() == 0) return fail(QStringLiteral("Translator produced no output."));
    if (!out.open(QIODevice::WriteOnly)) return fail(out.errorString());
    while (!in.atEnd()) {
        QByteArray block = in.read(1024 * 1024);
        if (block.isEmpty() || out.write(block) != block.size()) return fail(QStringLiteral("Failed copying export to destination."));
    }
    if (!out.commit()) return fail(out.errorString());
    return ok();
}

} // namespace

bool hasGeometry(const TopoDS_Shape &shape)
{
    if (shape.IsNull()) return false;
    return TopExp_Explorer(shape, TopAbs_FACE).More() || TopExp_Explorer(shape, TopAbs_EDGE).More() ||
           TopExp_Explorer(shape, TopAbs_VERTEX).More();
}
bool hasMeshOnlyFaces(const TopoDS_Shape &shape)
{
    for (TopExp_Explorer ex(shape, TopAbs_FACE); ex.More(); ex.Next())
        if (BRep_Tool::Surface(TopoDS::Face(ex.Current())).IsNull()) return true;
    return false;
}

FileResult readShape(const QString &path, TopoDS_Shape &shape)
{
    shape.Nullify();
    const QString ext = suffix(path);
    if (!QFileInfo(path).isFile() || !QFileInfo(path).isReadable()) return fail(QStringLiteral("The input file cannot be read."));
    if (ext == QStringLiteral("f3d"))
        return fail(QStringLiteral("F3D is a native Fusion archive. Convert it to STEP in Fusion; no F3D translator is installed."));
    const QByteArray encoded = path.toUtf8();
    try {
        if (ext == QStringLiteral("step") || ext == QStringLiteral("stp")) {
            STEPControl_Reader reader;
            if (reader.ReadFile(encoded.constData()) != IFSelect_RetDone || reader.TransferRoots() <= 0)
                return fail(QStringLiteral("STEP reader could not transfer geometry."));
            shape = reader.OneShape();
        } else if (ext == QStringLiteral("iges") || ext == QStringLiteral("igs")) {
            IGESControl_Reader reader;
            if (reader.ReadFile(encoded.constData()) != IFSelect_RetDone || reader.TransferRoots() <= 0)
                return fail(QStringLiteral("IGES reader could not transfer geometry."));
            shape = reader.OneShape();
        } else if (ext == QStringLiteral("brep")) {
            BRep_Builder builder;
            if (!BRepTools::Read(shape, encoded.constData(), builder)) return fail(QStringLiteral("Invalid BREP file."));
        } else if (ext == QStringLiteral("stl")) {
            Handle(Poly_Triangulation) tri = RWStl::ReadFile(encoded.constData(), std::numbers::pi / 2, Message_ProgressRange());
            if (tri.IsNull() || tri->NbTriangles() <= 0) return fail(QStringLiteral("Invalid or empty STL mesh."));
            BRep_Builder builder; TopoDS_Face face; builder.MakeFace(face, tri); shape = face;
        } else if (ext == QStringLiteral("obj")) {
            RWObj_CafReader reader;
            Handle(TDocStd_Document) doc = new TDocStd_Document(TCollection_ExtendedString("BinXCAF"));
            XCAFDoc_DocumentTool::ShapeTool(doc->Main());
            reader.SetDocument(doc);
            // NCAD OBJ output is Z-up; unitless external OBJ is interpreted the same way.
            reader.SetFileCoordinateSystem(RWMesh_CoordinateSystem_Zup);
            reader.SetSystemCoordinateSystem(RWMesh_CoordinateSystem_Zup);
            reader.SetFileLengthUnit(0.001);
            reader.SetSystemLengthUnit(0.001);
            if (!reader.Perform(TCollection_AsciiString(encoded.constData()), Message_ProgressRange()))
                return fail(QStringLiteral("OBJ reader could not transfer geometry."));
            shape = reader.SingleShape();
        } else if (ext == QStringLiteral("dxf")) return readDxf(path, shape);
        else return fail(QStringLiteral("Unsupported import format: .%1").arg(ext));
        return hasGeometry(shape) ? ok() : fail(QStringLiteral("The file contains no supported geometry."));
    } catch (const Standard_Failure &e) { return fail(occError(e)); }
    catch (const std::exception &e) { return fail(QString::fromUtf8(e.what())); }
}

FileResult writeShape(const QString &path, const TopoDS_Shape &shape)
{
    if (!hasGeometry(shape)) return fail(QStringLiteral("There is no geometry to export."));
    const QString ext = suffix(path);
    try {
        if (ext == QStringLiteral("dxf")) return writeDxf(path, shape);
        if (ext == QStringLiteral("obj")) return writeObj(path, shape);
        const bool step = ext == QStringLiteral("step") || ext == QStringLiteral("stp");
        const bool iges = ext == QStringLiteral("iges") || ext == QStringLiteral("igs");
        if ((step || iges) && hasMeshOnlyFaces(shape))
            return fail(QStringLiteral("STEP/IGES require precise geometry; mesh reconstruction is not implemented."));
        if (!step && !iges && ext != QStringLiteral("stl") && ext != QStringLiteral("brep"))
            return fail(QStringLiteral("Unsupported export format: .%1").arg(ext));
        QTemporaryDir staged(QFileInfo(path).absolutePath() + QStringLiteral("/.ncad-export-XXXXXX"));
        if (!staged.isValid()) return fail(QStringLiteral("Cannot create temporary export directory."));
        const QString output = staged.filePath(QStringLiteral("geometry.") + ext);
        const QByteArray encoded = output.toUtf8();
        bool written = false;
        if (step) {
            STEPControl_Writer writer;
            written = writer.Transfer(shape, STEPControl_AsIs) == IFSelect_RetDone &&
                      writer.Write(encoded.constData()) == IFSelect_RetDone;
        } else if (iges) {
            IGESControl_Writer writer("MM", 0);
            if (writer.AddShape(shape)) { writer.ComputeModel(); written = writer.Write(encoded.constData()); }
        } else if (ext == QStringLiteral("brep")) {
            written = BRepTools::Write(shape, encoded.constData());
        } else if (ext == QStringLiteral("stl")) {
            if (!meshFaces(shape)) return fail(QStringLiteral("STL requires tessellatable surfaces or meshes."));
            StlAPI_Writer writer; writer.ASCIIMode() = false;
            written = writer.Write(shape, encoded.constData());
        }
        return written ? atomicCopy(output, path) : fail(QStringLiteral("OpenCascade failed to export .%1.").arg(ext));
    } catch (const Standard_Failure &e) { return fail(occError(e)); }
    catch (const std::exception &e) { return fail(QString::fromUtf8(e.what())); }
}

QString nativeFilter() { return QStringLiteral("NCAD project (*.ncad)"); }
QString inputFilter()
{
    return QStringLiteral("CAD files (*.ncad *.step *.stp *.iges *.igs *.stl *.obj *.brep *.dxf *.f3d);;"
                          "NCAD project (*.ncad);;STEP (*.step *.stp);;IGES (*.iges *.igs);;STL (*.stl);;OBJ (*.obj);;"
                          "OpenCascade BREP (*.brep);;DXF ASCII (*.dxf);;Fusion archive - conversion required (*.f3d)");
}
QString outputFilter()
{
    return QStringLiteral("STEP (*.step *.stp);;IGES (*.iges *.igs);;STL (*.stl);;OBJ (*.obj);;"
                          "OpenCascade BREP (*.brep);;DXF wireframe (*.dxf)");
}
QString extensionForFilter(const QString &filter)
{
    const QRegularExpression re(QStringLiteral("\\*\\.([a-zA-Z0-9]+)"));
    return re.match(filter).captured(1);
}

} // namespace ncad::cad
