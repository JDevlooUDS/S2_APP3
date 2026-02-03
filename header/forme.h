#ifndef FORME_H
#define FORME_H

#include <iostream>
#include "coordonnee.h"

using namespace std;

class Forme
{
public:
	Forme(int x = 0, int y = 0);
	virtual ~Forme();
	void translater(int deltaX, int deltaY);
	Coordonnee getAncrage();
	void setAncrage(Coordonnee c);
	virtual double aire() = 0;
	virtual void afficher(ostream& s) = 0;
	Forme* operator=(Forme* f);
	friend ostream& operator<<(ostream&, Forme* f);
protected:
	Coordonnee ancrage;
};

#endif