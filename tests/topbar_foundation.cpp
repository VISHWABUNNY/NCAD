#include "backend/occt/CadExchange.h"
#include "backend/occt/OcctBackend.h"
#include "core/DesignTypePolicy.h"
#include "services/LocalHeaderService.h"

#include <BRepPrimAPI_MakeBox.hxx>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSettings>
#include <QTemporaryDir>
#include <iostream>

#define CHECK(test) do { if (!(test)) { std::cerr << "FAIL line " << __LINE__ << ": " << #test << '\n'; return 1; } } while (false)

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QTemporaryDir root;
    CHECK(root.isValid());
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, root.filePath("settings"));
    ncad::LocalHeaderService local;
    const auto backupFolder = root.filePath("backups");
    CHECK(local.savePreferences({QStringLiteral("NCAD Tester"), QStringLiteral("cm"), backupFolder, false}).ok);
    ncad::LocalHeaderService reloaded;
    CHECK(reloaded.preferences().displayName == QStringLiteral("NCAD Tester"));
    CHECK(reloaded.preferences().defaultUnits == QStringLiteral("cm"));
    CHECK(!reloaded.preferences().browserVisible);
    CHECK(!local.savePreferences({{}, QStringLiteral("mm"), backupFolder, true}).ok);

    ncad::OcctDocumentService docs;
    ncad::OcctSceneService scene(&docs);
    QString batch;
    CHECK(!local.backupAll(docs, batch).ok && batch.isEmpty());
    const auto geometry = root.filePath("box.brep");
    CHECK(ncad::cad::writeShape(geometry, BRepPrimAPI_MakeBox(10, 20, 30).Shape()).ok);
    docs.createDocument({QStringLiteral("Part Design"), QStringLiteral("cm")});
    const auto id = docs.activeDocument().id;
    CHECK(docs.activeDocument().dirty && !docs.canUndo());
    CHECK(docs.importFile(geometry).ok && scene.bodyNames().size() == 1);
    CHECK(docs.canUndo() && docs.undoHistory().size() == 1);
    const auto native = root.filePath("box.ncad");
    CHECK(docs.saveAs(native).ok && !docs.activeDocument().dirty);
    local.rememberFile(native);
    CHECK(local.recentFiles().size() == 1);
    docs.undo();
    CHECK(scene.bodyNames().isEmpty() && docs.activeDocument().dirty && docs.redoHistory().size() == 1);
    docs.redo();
    CHECK(scene.bodyNames().size() == 1 && !docs.activeDocument().dirty);
    const auto name = scene.bodyNames().first();
    scene.setBodyMaterial(name, QStringLiteral("Aluminum"));
    CHECK(docs.activeDocument().dirty && docs.undoHistory().first().contains(QStringLiteral("material")));
    docs.undo();
    CHECK(!docs.activeDocument().dirty);
    docs.redo();
    CHECK(docs.activeDocument().dirty);
    CHECK(docs.recompute().ok && docs.activeDocument().dirty);

    for (const auto &extension : QStringList{"step", "stp", "iges", "igs", "stl", "obj", "brep", "dxf"}) {
        const auto output = root.filePath(QStringLiteral("roundtrip.") + extension);
        const auto result = docs.exportFile(output);
        if (!result.ok) std::cerr << result.error.toStdString() << '\n';
        CHECK(result.ok && QFileInfo(output).size() > 0);
        TopoDS_Shape shape;
        CHECK(ncad::cad::readShape(output, shape).ok && ncad::cad::hasGeometry(shape));
    }
    CHECK(!docs.importFile(root.filePath("missing.step")).ok && scene.bodyNames().size() == 1);
    CHECK(!docs.backupDocument(id, native).ok); // Never overwrite the original.
    docs.createDocument({QStringLiteral("Assembly Design"), QStringLiteral("mm")});
    const auto second = docs.activeDocument().id;
    const auto originalDocuments = docs.openDocuments();
    CHECK(local.backupAll(docs, batch).ok && !batch.isEmpty());
    CHECK(docs.openDocuments() == originalDocuments && docs.activeDocument().id == second);
    QFile manifest(QDir(batch).filePath("manifest.json"));
    CHECK(manifest.open(QIODevice::ReadOnly));
    const auto entries = QJsonDocument::fromJson(manifest.readAll()).object().value("documents").toArray();
    CHECK(entries.size() == 2);
    const auto backup = QDir(batch).filePath(entries[0].toObject().value("file").toString());
    CHECK(QFileInfo::exists(backup));
    ncad::OcctDocumentService restored;
    ncad::OcctSceneService restoredScene(&restored);
    CHECK(restored.openFile(backup).ok && restoredScene.bodyNames().size() == 1);
    CHECK(restoredScene.bodyState(restoredScene.bodyNames().first()).material == QStringLiteral("Aluminum"));
    CHECK(restored.activeDocument().units == QStringLiteral("cm"));
    CHECK(docs.openFile(native).ok && docs.activeDocument().id == id && docs.openDocuments().size() == 2);
    docs.closeDocument(id);
    CHECK(docs.activeDocument().id == second);
    docs.closeDocument(second);
    CHECK(docs.openDocuments().isEmpty() && !docs.canUndo() && !docs.canRedo());

    local.record(QStringLiteral("Test operation"), {true, {}}, 5);
    CHECK(!local.activity().isEmpty() && !local.notifications().isEmpty());
    local.clearNotifications();
    CHECK(local.notifications().isEmpty() && !local.activity().isEmpty());
    local.clearRecentFiles();
    CHECK(local.recentFiles().isEmpty());

    // DesignTypePolicy toolbar availability & command policy checks
    CHECK(ncad::policy::isDesignTabVisible(ncad::DesignType::Part, ncad::WorkspaceMode::Design, ncad::RibbonTab::Solid, ncad::ContextualMode::None));
    CHECK(!ncad::policy::isDesignTabVisible(ncad::DesignType::Part, ncad::WorkspaceMode::Design, ncad::RibbonTab::Assembly, ncad::ContextualMode::None));
    CHECK(!ncad::policy::isDesignTabVisible(ncad::DesignType::Part, ncad::WorkspaceMode::Design, ncad::RibbonTab::Sketch, ncad::ContextualMode::None));
    CHECK(ncad::policy::isDesignTabVisible(ncad::DesignType::Part, ncad::WorkspaceMode::Design, ncad::RibbonTab::Sketch, ncad::ContextualMode::SketchEdit));
    CHECK(!ncad::policy::isDesignTabVisible(ncad::DesignType::Assembly, ncad::WorkspaceMode::Design, ncad::RibbonTab::Solid, ncad::ContextualMode::None));
    CHECK(!ncad::policy::isDesignTabVisible(ncad::DesignType::Assembly, ncad::WorkspaceMode::Design, ncad::RibbonTab::Surface, ncad::ContextualMode::None));
    CHECK(ncad::policy::isDesignTabVisible(ncad::DesignType::Assembly, ncad::WorkspaceMode::Design, ncad::RibbonTab::Assembly, ncad::ContextualMode::None));
    CHECK(ncad::policy::isDesignTabVisible(ncad::DesignType::Hybrid, ncad::WorkspaceMode::Design, ncad::RibbonTab::Solid, ncad::ContextualMode::None));
    CHECK(ncad::policy::isDesignTabVisible(ncad::DesignType::Hybrid, ncad::WorkspaceMode::Design, ncad::RibbonTab::Assembly, ncad::ContextualMode::None));
    CHECK(!ncad::policy::isDesignTabVisible(ncad::DesignType::Drawing, ncad::WorkspaceMode::Drawing, ncad::RibbonTab::Solid, ncad::ContextualMode::None));

    // Design-type end-to-end backend tests (Part, Assembly, Hybrid, Drawing)
    ncad::OcctBackendHost host;
    auto svc = host.services();
    svc.document->createDocument({QStringLiteral("Part Design"), QStringLiteral("mm")});
    const auto partDocId = svc.document->activeDocument().id;
    CHECK(svc.scene->components().isEmpty());
    svc.commands->executeCommand(QStringLiteral("Box"));
    CHECK(svc.scene->bodyNames().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Fillet"));
    CHECK(svc.scene->bodyNames().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Create Sketch"));
    CHECK(svc.scene->sketches().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Measure"));
    CHECK(svc.scene->analyses().size() == 1);
    // Part Design cannot directly add components until converted
    svc.commands->executeCommand(QStringLiteral("New Component"));
    CHECK(svc.scene->components().isEmpty());
    // Part -> Assembly preserves geometry inside component
    CHECK(svc.document->convertDesignType(QStringLiteral("Assembly Design")).ok);
    CHECK(svc.scene->components().size() == 1);
    CHECK(svc.scene->bodyNames().size() == 1);
    // Default Assembly blocks part modelling commands & internal component creation, allows Insert External + Joint
    svc.commands->executeCommand(QStringLiteral("Sphere"));
    CHECK(svc.scene->bodyNames().size() == 1);
    svc.commands->executeCommand(QStringLiteral("New Component"));
    CHECK(svc.scene->components().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Insert Component"));
    CHECK(svc.scene->components().size() == 2);
    // Assembly -> Part blocked while multiple components exist
    CHECK(!svc.document->convertDesignType(QStringLiteral("Part Design")).ok);
    // Assembly -> Hybrid allowed, then internal component + Joint + Contact Set + Motion Study
    CHECK(svc.document->convertDesignType(QStringLiteral("Hybrid Design")).ok);
    CHECK(svc.document->activeDocument().designType == QStringLiteral("Hybrid Design"));
    svc.commands->executeCommand(QStringLiteral("New Component"));
    CHECK(svc.scene->components().size() == 3);
    svc.commands->executeCommand(QStringLiteral("Joint"));
    CHECK(svc.scene->joints().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Contact Set"));
    CHECK(svc.scene->contactSets().size() == 1);
    svc.commands->executeCommand(QStringLiteral("Motion Study"));
    CHECK(svc.scene->motionStudies().size() == 1);
    const auto hybridPath = root.filePath("hybrid.ncad");
    CHECK(svc.document->saveAs(hybridPath).ok);
    svc.document->undo();
    CHECK(svc.scene->motionStudies().isEmpty());
    svc.document->redo();
    CHECK(svc.scene->motionStudies().size() == 1);

    // Linked Drawing creation from active 3D design creates a separate linked document
    CHECK(svc.document->createLinkedDrawing().ok);
    CHECK(svc.document->activeDocument().designType == QStringLiteral("Drawing"));
    CHECK(svc.document->activeDocument().referencedDesignId == partDocId);
    CHECK(!svc.scene->drawingSheets().isEmpty());
    CHECK(!svc.scene->drawingSheets().first().views.isEmpty());
    CHECK(!svc.document->convertDesignType(QStringLiteral("Part Design")).ok);
    svc.commands->executeCommand(QStringLiteral("Base View"));
    CHECK(svc.scene->drawingSheets().first().views.size() == 2);
    svc.commands->executeCommand(QStringLiteral("New Sheet"));
    CHECK(svc.scene->drawingSheets().size() == 2);

    // Assembly -> Part succeeds when only 1 internal component and no joints exist
    svc.document->createDocument({QStringLiteral("Assembly Design"), QStringLiteral("mm")});
    CHECK(svc.scene->components().size() == 1);
    CHECK(svc.document->convertDesignType(QStringLiteral("Part Design")).ok);
    CHECK(svc.scene->components().isEmpty());

    // Reopen saved Hybrid Design .ncad and verify components/joints/sketches/analyses persist
    CHECK(svc.document->openFile(hybridPath).ok);
    CHECK(svc.document->activeDocument().designType == QStringLiteral("Hybrid Design"));
    CHECK(svc.scene->components().size() == 3);
    CHECK(svc.scene->joints().size() == 1);
    CHECK(svc.scene->sketches().size() == 1);
    CHECK(svc.scene->contactSets().size() == 1);
    CHECK(svc.scene->motionStudies().size() == 1);
    CHECK(svc.scene->analyses().size() == 1);

    // Verify removed Electronics Design type is rejected in .ncad
    const auto invalidNcad = root.filePath("invalid_electronics.ncad");
    {
        QFile f(invalidNcad);
        CHECK(f.open(QIODevice::WriteOnly));
        f.write("{\"format\":\"NCAD\",\"version\":1,\"units\":\"mm\",\"designType\":\"Electronics Design\",\"bodies\":[]}");
    }
    CHECK(!svc.document->openFile(invalidNcad).ok);

    std::cout << "PASS: NCAD local header foundation, CAD interchange, design-type policy, conversions, OCCT commands, history, persistence and backups.\n";
    return 0;
}
