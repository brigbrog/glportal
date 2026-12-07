#include "mainWindow.h"
#include "triangleWindow.h"
#include "trianglePrism.h"

#include <cstdlib>
#include <iostream>

#include <QGuiApplication>
#include <QSurfaceFormat>

int main(int argc, char *argv[])
{
	QGuiApplication app(argc, argv);

	QSurfaceFormat format;
	format.setSamples(16);


	// Choose Window Program

	// TriangleWindow window;
	TrianglePrism window;


	window.setFormat(format);
	window.resize(1500, 1000);
	window.show();

	window.setAnimating(true);

	return app.exec();
}
