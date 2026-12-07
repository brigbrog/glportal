
#ifndef TRIANGLEPRISM_H
#define TRIANGLEPRISM_H

#include "mainWindow.h"
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>

class TrianglePrism : public OpenGLWindow
{
public:
    using OpenGLWindow::OpenGLWindow;

    ~TrianglePrism() override;
    void initialize() override;
    void render() override;

private:
    GLint m_matrixUniform = 0;
    QOpenGLBuffer m_vbo;
    QOpenGLShaderProgram *m_program = nullptr;
    int m_frame = 0;
};

#endif // TRIANGLEPRISM_H
