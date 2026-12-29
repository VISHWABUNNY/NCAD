#include "ui/ViewportGlState.h"

#include <QColor>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>

namespace ncad::viewport_gl {

void bindTarget(QOpenGLWidget &widget)
{
    widget.context()->functions()->glBindFramebuffer(GL_FRAMEBUFFER, widget.defaultFramebufferObject());
}

void clearTarget(QOpenGLWidget &widget, const QColor &color)
{
    bindTarget(widget);
    auto *gl = widget.context()->functions();
    gl->glDisable(GL_SCISSOR_TEST);
    gl->glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    gl->glClearColor(color.redF(), color.greenF(), color.blueF(), 1.0f);
    gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void prepareState(QOpenGLWidget &widget)
{
    auto *gl = widget.context()->functions();
    gl->glUseProgram(0);
    gl->glActiveTexture(GL_TEXTURE0);
    gl->glBindTexture(GL_TEXTURE_2D, 0);
    gl->glDisable(GL_BLEND);
    gl->glDisable(GL_SCISSOR_TEST);
}

void restoreState(QOpenGLWidget &widget)
{
    bindTarget(widget);
    auto *gl = widget.context()->functions();
    gl->glPixelStorei(GL_PACK_ALIGNMENT, 4);
    gl->glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    gl->glActiveTexture(GL_TEXTURE0);
    gl->glUseProgram(0);
}

} // namespace ncad::viewport_gl
