// Base Class for initializing the GLPortal Main Window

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

#include <QElapsedTimer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPointF>
#include <QSet>
#include <QTimer>
#include <QWidget>


OpenGLWindow::~OpenGLWindow() = default;


// INITIALIZATION

OpenGLWindow::OpenGLWindow(QWindow *parent) 
	: QWindow(parent)
{
	setSurfaceType(QWindow::OpenGLSurface);

    m_frameTimer.setTimerType(Qt::PreciseTimer);
    m_frameTimer.setInterval(16); // ~60 Hz sampling cadence
    connect(&m_frameTimer, &QTimer::timeout, this, &OpenGLWindow::onFrameTick);

    m_elapsedTimer.start();
    m_frameTimer.start();	
}


// WINDOW CONTROL

void OpenGLWindow::initialize()
{
	// Any OpenGL initialization can be done by overriding the initialize() function.
	// which is called once beefore the first call to render(), with a valid current
	// QOpenGLContext.
}


void OpenGLWindow::setAnimating(bool animating)
{
	m_animating = animating;

	if (animating)
		renderLater();
}

void OpenGLWindow::render(QPainter *painter)
{
	Q_UNUSED(painter); 
}


void OpenGLWindow::render()
	// initializes the QOpenGLPaintDevice and then calls into render(QPainter*)
{
	if (!m_device) {
		m_device = new QOpenGLPaintDevice;
	} 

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
	if (!isExposed()) {
		return;
	}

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


void OpenGLWindow::onFrameTick(){
	const qint64 elapsedNs = m_elapsedTimer.nsecsElapsed();
    m_elapsedTimer.restart();

    const double rawDt = static_cast<double>(elapsedNs) / 1e9;
    const double dt = (rawDt > 0.05) ? 0.05 : rawDt;

    // Optional: if you need live cursor position on every frame even when stationary:
    // m_mousePos = mapFromGlobal(QCursor::pos());

    emit frameSample(dt, m_mousePos, m_heldButtons);

    if (isExposed()) {
        renderLater();
    }

}



// KEY EVENTS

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


bool OpenGLWindow::isArrowKey(int key) {
	return key == Qt::Key_Left || key == Qt::Key_Right ||
	       key == Qt::Key_Up || key == Qt::Key_Down;
}


void OpenGLWindow::mousePressEvent(QMouseEvent*event) {
	m_mousePos = event->position();
	m_heldButtons = event->buttons();
	event->accept();
}


void OpenGLWindow::mouseReleaseEvent(QMouseEvent* event) {
	m_mousePos = event->position();
	m_heldButtons = event->buttons();
	event->accept();
}


void OpenGLWindow::mouseMoveEvent(QMouseEvent* event){
	m_mousePos = event->position();
	m_heldButtons = event->buttons();
	event->accept();
}


void OpenGLWindow::keyPressEvent(QKeyEvent* event){
	const int key = event->key();

	if (isArrowKey(key)) {

		if (!event->isAutoRepeat()){
			m_heldKeys.insert(key);
			emit arrowKeyTriggered(static_cast<Qt::Key>(key));
		}
		event->accept();
		return;
	}

	QWindow::keyPressEvent(event);
}


void OpenGLWindow::keyReleaseEvent(QKeyEvent* event){
	const int key = event->key();

	if (isArrowKey(key) && !event->isAutoRepeat()) {
		
		m_heldKeys.remove(key);
		event->accept();
		return;
	}
	QWindow::keyReleaseEvent(event);
}



