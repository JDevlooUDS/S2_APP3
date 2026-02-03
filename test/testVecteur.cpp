#include "testVecteur.h"
#include "../header/carre.h"
#include "../header/cercle.h"
#include "../header/rectangle.h"

void Test::testVecteur() {
	Vecteur<Forme> v;
	Carre* c = new Carre();
	Rectangle* c2 = new Rectangle(12,10,42, 13);
	Cercle* c3 = new Cercle(12, 12, 12);
	v += c;
	v += c2;
	v += c3;
	for (int i = 0; i < 10; i++) {
		cout << v.obtenirCourant();
		v++;
	}
	cout << "---------------------" << endl;
	v[0] = c2;
	cout << v[0];
	cout << "--------------------" << endl;
	cout << v;
	delete c;
	delete c2;
	delete c3;
}
