#include <QApplication>
#include "./header/canevas.h"

int main(int argc, char** argv) {
	QApplication app(argc, argv);
	Canevas gui("Graphicus-03 1.0");
	return app.exec();
}