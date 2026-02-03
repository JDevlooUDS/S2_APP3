
#ifndef COUCHE_H
#define COUCHE_H
#include "./header/forme.h"
#include "vecteur.hpp"

enum Etat {
	INITIALISE,
	ACTIVE,
	INACTIVE
};

class Couche
{
public:
	Couche();
	~Couche();
	void ajouter(Forme* pforme);
	Forme* retirer(int index);
	Forme* obtenir(int index);
	double aire();
	bool translater(int deltaX, int deltaY);
	void reinitialiser();
	bool changerEtat(Etat etat);
	bool estActive();
	void afficher(ostream& s);
	bool estVide();
	void retirerCourant();
	int obtenirIndexFormeCourant();
	void formePremiere();
	void formePrecedente();
	void formeSuivante();
	void formeDerniere();
	int nombreDeForme();
	Forme* obtenirCourant();

private:
	Vecteur<Forme> vecteur;
	Etat etat;
};

#endif