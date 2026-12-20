#pragma once

#include "core/Types.h"
#include <TopoDS_Shape.hxx>
#include <QString>

namespace ncad::cad {

// All geometry is stored in millimetres. Unitless mesh files are
// interpreted as millimetres; DXF honours the supported INSUNITS codes.
FileResult readShape(const QString &path, TopoDS_Shape &shape);
FileResult writeShape(const QString &path, const TopoDS_Shape &shape);
bool hasGeometry(const TopoDS_Shape &shape);
bool hasMeshOnlyFaces(const TopoDS_Shape &shape);
QString inputFilter();
QString outputFilter();
QString nativeFilter();
QString extensionForFilter(const QString &filter);

} // namespace ncad::cad
