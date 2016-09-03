#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
	QApplication::addLibraryPath("./plugins");
	QApplication app(argc, argv);
	MainWindow mainWin;
	mainWin.show();
	return app.exec();
}
