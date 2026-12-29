#pragma once

class QColor;
class QOpenGLWidget;

namespace ncad::viewport_gl {

// Keep Qt OpenGL headers isolated from OCCT's OpenGL header definitions.
void bindTarget(QOpenGLWidget &widget);
void clearTarget(QOpenGLWidget &widget, const QColor &color);
void prepareState(QOpenGLWidget &widget);
void restoreState(QOpenGLWidget &widget);

} // namespace ncad::viewport_gl
