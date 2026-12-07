// Hello window

#include "mainWindow.h"
#include "triangleWindow.h"
#include "trianglePrism.h"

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



int main(int argc, char *argv[])
{
	QGuiApplication app(argc, argv);

	QSurfaceFormat format;
	format.setSamples(16);

//	TriangleWindow window;
	TrianglePrism window;
	window.setFormat(format);
	window.resize(1500, 1000);
	window.show();

	window.setAnimating(true);

	return app.exec();
}






