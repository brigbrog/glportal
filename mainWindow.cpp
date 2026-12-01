// Hello window

#include <QtWidgets>
#include <QApplication>
#include <QLabel> 


int main(int argc, char *argv[])
{

	QApplication app(argc, argv);
	QWidget window;

	window.resize(400, 400);

	window.show();
	window.setWindowTitle(
		QApplication::translate("toplevel", "OpenGL Portal (0.0)"));

	QPushButton *button = new QPushButton(
			QApplication::translate("childwidget", "button" ), &window);
	button->move(100,100);
	button->show();
	
	return app.exec();

}






