#ifndef TRIANGLEWINDOW_H
#define TRIANGLEWINDOW_H

#include "mainWindow.h"
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>

class TriangleWindow : public OpenGLWindow
{
public:
    using OpenGLWindow::OpenGLWindow;

    
    ~TriangleWindow() override;
    void initialize() override;
    void render() override;

private:
    GLint m_matrixUniform = 0;
    QOpenGLBuffer m_vbo;
    QOpenGLShaderProgram *m_program = nullptr;
    int m_frame = 0;
};

#endif // TRIANGLEWINDOW_H
