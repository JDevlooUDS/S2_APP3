#include <QApplication>
#include "./header/canevas.h"
#include "./test/testVecteur.h"

int main(int argc, char** argv) {
	//Test t;
	//t.testVecteur();
	QApplication app(argc, argv);
	Canevas gui("Graphicus-03 1.0");
	return app.exec();
	//return 0;
}