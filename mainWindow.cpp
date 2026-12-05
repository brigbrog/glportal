// Hello window

#include "mainWindow.h"

#include <QOpenGLFunctions>
#include <QOpenGLContext>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLPaintDevice>

#include <QWindow>
#include <QPainter>
#include <QEvent>
#include <QExposeEvent> 
#include <QGuiApplication>
#include <QSurfaceFormat>
#include <QMatrix4x4>
#include <QScreen>



OpenGLWindow::OpenGLWindow(QWindow *parent)
	: QWindow(parent)
		// The window's surface tpye must be set to QSurface::OpenGLSurface to 
		// indicate that the window is to be used for OpenGL rendering and not for 
		// rendering raster content with QPainter using a QBackingStore
{
	setSurfaceType(QWindow::OpenGLSurface);
}


OpenGLWindow::~OpenGLWindow() = default;


void OpenGLWindow::render(QPainter *painter)
{
	Q_UNUSED(painter); 
}


void OpenGLWindow::initialize()
{
	// Any OpenGL initialization can be done by overriding the initialize() function.
	// which is called once beefore the first call to render(), with a valid current
	// QOpenGLContext.
}


void OpenGLWindow::render()
	// initializes the QOpenGLPaintDevice and then calls into render(QPainter*)
{
	if (!m_device)
		m_device = new QOpenGLPaintDevice;

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	m_device->setSize(size() * devicePixelRatio());
	m_device->setDevicePixelRatio(devicePixelRatio());

	QPainter painter(m_device);
	render(&painter);
}


void OpenGLWindow::renderLater()
	// calls QWindow::requestUpdate() to schedule an update for when the system is 
	// ready to repaint
{
	requestUpdate();
}


void OpenGLWindow::renderNow()
{
	if (!isExposed())
		return;

	bool needsInitialize = false;

	if (!m_context) {
		m_context = new QOpenGLContext(this);
		m_context->setFormat(requestedFormat());
		m_context->create();
	
		needsInitialize = true;
	}

	m_context->makeCurrent(this);

	if (needsInitialize) {
		initializeOpenGLFunctions();
		initialize();
	}

	render();

	m_context->swapBuffers(this);

	if (m_animating)
		renderLater();
}


bool OpenGLWindow::event(QEvent *event)
	// responds to user 
{
	switch (event->type()) {
	case QEvent::UpdateRequest:
		renderNow();
		return true; 
	default:  
		return QWindow::event(event);
	}
}


void OpenGLWindow::exposeEvent(QExposeEvent *event)
{
    Q_UNUSED(event);

    if (isExposed())
        renderNow();
}


void OpenGLWindow::setAnimating(bool animating)
{
	m_animating = animating;

	if (animating)
		renderLater();
}



void TriangleWindow::initialize()
{
//	static const GLfloat vertices_colors[] = {+0.0f, +0.707f, 1.0f, 0.0f, 0.0f,
//                                                  -0.5f, -0.500f, 0.0f, 1.0f, 0.0f,
//                                                  +0.5f, -0.500f, 0.0f, 0.0f, 1.0f};

	// VERTEX GENERATION WITH INDICIES OR COLORS ???
	static const GLfloat vertices_colors[] = {
		+0.0f, +0.707f, 1.0f, 0.0f, 0.0f, 
                -0.5f, -0.500f, 0.0f, 1.0f, 0.0f,
                +0.5f, -0.500f, 0.0f, 0.0f, 1.0f,	
                // -0.5f, +0.500f, 0.0f, 1.0f, 0.0f,
                // +0.5f, +0.500f, 0.0f, 0.0f, 1.0f

	};

	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices_colors, sizeof(vertices_colors));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), nullptr);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat),
				reinterpret_cast<void *>(2 * sizeof(GLfloat)
					));

	m_program = new QOpenGLShaderProgram(this);

	const char * vertexShaderSource = "./triangleVertex.glsl";
	const char * fragmentShaderSource = "./triangleFragment.glsl";
	// add from file instead of source code
	m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertexShaderSource); 
	m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragmentShaderSource); 
//	m_program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
//	m_program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
	m_program->bindAttributeLocation("posAttr", 0);	
	m_program->bindAttributeLocation("colAttr", 1);
	m_program->link();
	m_program->bind();

	m_matrixUniform = m_program->uniformLocation("matrix");
	Q_ASSERT(m_matrixUniform != -1);

}


void TriangleWindow::render()
{
	const qreal retinaScale = devicePixelRatio();
	glViewport(0, 0, width() * retinaScale, height() * retinaScale);

	glClear(GL_COLOR_BUFFER_BIT);

	m_program->bind();

	QMatrix4x4 matrix; 

	matrix.perspective(60.0f, 4.0f / 3.0f, 0.1f,  100.0f);
	matrix.translate(0, 0, -2);
	matrix.rotate(100.0f * m_frame / screen()->refreshRate() * 0.1, 0, 1, 0);

	m_program->setUniformValue(m_matrixUniform, matrix);

	glEnableVertexAttribArray(0); 
	glEnableVertexAttribArray(1); 

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);

	m_program->release();

	++m_frame;

}



int main(int argc, char *argv[])
{
	QGuiApplication app(argc, argv);

	QSurfaceFormat format;
	format.setSamples(16);

	TriangleWindow window;
	window.setFormat(format);
	window.resize(1500, 1000);
	window.show();

	window.setAnimating(true);

	return app.exec();
}






