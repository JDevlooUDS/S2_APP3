#include "./header/couche.h"

Couche::Couche() {
	etat = INITIALISE;
}

Couche::~Couche() {}

void Couche::ajouter(Forme* pforme) {
	//if (etat != ACTIVE) return;
	vecteur.ajouter(pforme);
}

Forme* Couche::retirer(int index) {
	if (etat != ACTIVE) return nullptr;
	return vecteur.retirer(index);
}

Forme* Couche::obtenir(int index) {
	return vecteur.obtenir(index);
}

double Couche::aire() {
	double A = 0.0;
	for (int i = 0; i < vecteur.getCapacite(); i++) {
		Forme* pforme = vecteur.obtenir(i);
		if (pforme != nullptr) A += pforme->aire();
	}
	return A;
}

bool Couche::translater(int deltaX, int deltaY) {
	if (etat != ACTIVE) return false;
	for (int i = 0; i < vecteur.getCapacite(); i++) {
		Forme* pforme = vecteur.obtenir(i);
		if (pforme != nullptr) pforme->translater(deltaX, deltaY);
	}
	return true;
}

void Couche::reinitialiser() {
	for (int i = 0; i < vecteur.getTaille(); i++) {
		delete vecteur[i];
		vecteur[i] = nullptr;
	}
	vecteur.reinitialiser();
	etat = INITIALISE;
}

bool Couche::changerEtat(Etat etat) {
	if (etat == INITIALISE) return false;
	this->etat = etat;
	return true;
}

void Couche::afficher(ostream& os) {
	string s = "";
	if (etat == ACTIVE) s = "a";
	else if (etat == INACTIVE) s = "x";
	else s = "i";
	os << "L " << s << endl << vecteur;
}

bool Couche::estActive() {
	return etat == ACTIVE;
}

bool Couche::estVide() {
	return vecteur.estVide();
}

void Couche::retirerCourant() {
	int index = vecteur.obtenirIndexCourant();
	if (index == -1) return;
	Forme* temp = vecteur.obtenirCourant();
	vecteur.retirer(index);
	delete temp;
	temp = nullptr;
}

int Couche::obtenirIndexFormeCourant() {
	return vecteur.obtenirIndexCourant();
}

void Couche::formePremiere() {
	vecteur.definirIndexCourant(0);
}

void Couche::formePrecedente() {
	vecteur--;
}

void Couche::formeSuivante() {
	vecteur++;
}

void Couche::formeDerniere() {
	vecteur.definirIndexCourant(vecteur.getTaille() - 1);
}

int Couche::nombreDeForme() {
	return vecteur.getTaille();
}

Forme* Couche::obtenirCourant() {
	return vecteur.obtenirCourant();
}