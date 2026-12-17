#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWindow>
#include <QOpenGLFunctions>
#include <QOpenGLContext>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLPaintDevice>

#include <QElapsedTimer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPointF>
#include <QSet>
#include <QTimer>
#include <QWidget>

class QPainter;
class QEvent;
class QExposeEvent;

class OpenGLWindow : public QWindow, protected QOpenGLFunctions
{
    Q_OBJECT
public:
    explicit OpenGLWindow(QWindow *parent = nullptr);
    ~OpenGLWindow() override;

    virtual void render(QPainter *painter);
    virtual void render();

    virtual void initialize();

    void setAnimating(bool animating);

signals:
    void frameSample(double dtSeconds,
        QPointF mousePos, Qt::MouseButtons buttons);
    void arrowKeyTriggered(Qt::Key key);

protected:
    // mainWindow
    bool event(QEvent *event) override;
    void exposeEvent(QExposeEvent *event) override;

    // mouseEvents
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
 //   void paintEvent(QPaintEvent* event) override;

private:
    bool m_animating = false;
    static bool isArrowKey(int key); 

    QTimer m_frameTimer;
    QElapsedTimer m_elapsedTimer;

    QPointF m_mousePos{0.0, 0.0};
    QPointF m_entityPos{120.0, 120.0}; 
    Qt::MouseButtons m_heldButtons{Qt::NoButton};
    QSet<int> m_heldKeys;

    QOpenGLContext *m_context = nullptr;
    QOpenGLPaintDevice *m_device = nullptr;


public slots:
    void renderLater();
    void renderNow();

private slots:
   void onFrameTick();


};


#endif // MAINWINDOW_H
