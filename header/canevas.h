#ifndef CANEVAS_H
#define CANEVAS_H

#include <iostream>
#include <fstream>
#include "forme.h"
#include "carre.h"
#include "cercle.h"
#include "rectangle.h"
#include "couche.h"
#include "../lib/graphicusGUI.h"
#include "sstream"

using namespace std;

class Canevas: public GraphicusGUI
{
public:
	Canevas(const char* nomApp);
	~Canevas();
	//Actions de fichiers
	bool ouvrirFichier(const char* nom) override;
	bool sauvegarderFichier(const char* nom) override;
	//Action de canevas, de couches et de formes
	void reinitialiserCanevas() override;
	void coucheAjouter() override;
	void coucheRetirer() override;
	void coucheTranslater(int deltaX, int deltaY) override;
	void ajouterCercle(int x, int y, int r) override;
	void ajouterRectangle(int x, int y, int l, int h) override;
	void ajouterCarre(int x, int y, int c) override;
	void retirerForme() override;
	void modePileChange(bool mode) override;
	//Actions de navigation
	void couchePremiere() override;
	void couchePrecedente() override;
	void coucheSuivante() override;
	void coucheDerniere() override;
	void formePremiere() override;
	void formePrecedente() override;
	void formeSuivante() override;
	void formeDerniere() override;
	double aire();
	void afficher();
	void mettreAJourInfo();
	int nombreDeForme();
private:
	Vecteur<Couche> couches;
	ostringstream oss;
	bool modePile = false;
};

#endif