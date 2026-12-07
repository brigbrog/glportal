// rotating green prism`

#include "trianglePrism.h"

#include <QOpenGLFunctions>
#include <QOpenGLContext>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLPaintDevice>
#include <QScreen>




TrianglePrism::~TrianglePrism() = default;

void TrianglePrism::initialize()
{
    static const GLfloat vertices_colors[] = {
    // Face 1 (front-left side): v0, v2, v1
     0.0f,  0.5f,   0.0f,   0.0f, 1.0f, 0.0f,
    -0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f,
     0.0f, -0.25f,  0.5f,   0.0f, 1.0f, 0.0f,

    // Face 2 (front-right side): v0, v1, v3
     0.0f,  0.5f,   0.0f,   0.0f, 1.0f, 0.0f,
     0.0f, -0.25f,  0.5f,   0.0f, 1.0f, 0.0f,
     0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f,

    // Face 3 (back side): v0, v3, v2
     0.0f,  0.5f,   0.0f,   0.0f, 1.0f, 0.0f,
     0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f,
    -0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f,

    // Face 4 (bottom face): v1, v2, v3
     0.0f, -0.25f,  0.5f,   0.0f, 1.0f, 0.0f,
    -0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f,
     0.5f, -0.25f, -0.25f,  0.0f, 1.0f, 0.0f
};

	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices_colors, sizeof(vertices_colors));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	constexpr int stride = 6 * sizeof(GLfloat);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
	                      reinterpret_cast<void *>(3 * sizeof(GLfloat)));

	m_program = new QOpenGLShaderProgram(this);

	const char * vertexShaderSource = "./triangleVertex.glsl";
	const char * fragmentShaderSource = "./triangleFragment.glsl";
	// add from file instead of source code
	m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertexShaderSource); 
	m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragmentShaderSource); 
	m_program->bindAttributeLocation("posAttr", 0);	
}

void TrianglePrism::render()
{
	const qreal retinaScale = devicePixelRatio();
	glViewport(0, 0, width() * retinaScale, height() * retinaScale);

	glClear(GL_COLOR_BUFFER_BIT);

	m_program->bind();

	QMatrix4x4 matrix; 

	const float aspect = float(width()) / float(qMax(1, height()));
	matrix.perspective(50.0f, aspect, 0.1f, 100.0f);
	matrix.translate(0.0f, 0.0f, -5.0f);
	matrix.rotate(100.0f * m_frame / screen()->refreshRate() * 0.25f, 0.0f, 1.0f, 0.0f);

	m_program->setUniformValue(m_matrixUniform, matrix);

	glEnableVertexAttribArray(0); 
	glEnableVertexAttribArray(1); 

	glDrawArrays(GL_LINES, 0, 12);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);

	m_program->release();

	++m_frame;

}




