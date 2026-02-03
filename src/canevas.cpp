#include "../header/canevas.h"

Canevas::Canevas(const char* nomApp) : GraphicusGUI(nomApp){
	coucheAjouter();
	couches[0]->changerEtat(ACTIVE);
}

Canevas::~Canevas()
{
}

void Canevas::reinitialiserCanevas()
{
	for (int i = 0; i < couches.getTaille(); i++) {
		couches[i]->reinitialiser();
		delete couches[i];
		couches[i] = nullptr;
	}
	couches.reinitialiser();
	coucheAjouter();
	couchePremiere();
	effacerInformations();
	afficher();
}

void Canevas::coucheAjouter() {
	Couche* c = new Couche();
	couches += c;
	afficher();
	mettreAJourInfo();
}

void Canevas::coucheRetirer() {
	int index = couches.obtenirIndexCourant();
	Couche* temp = couches[index];
	couches.retirer(index);
	delete temp;
	temp = nullptr;
	couchePrecedente();
	mettreAJourInfo();
	afficher();
}
void Canevas::coucheTranslater(int deltaX, int deltaY) {
	couches.obtenirCourant()->translater(deltaX, deltaY);
	mettreAJourInfo();
	afficher();
}

void Canevas::ajouterCercle(int x, int y, int r) {
	Cercle* c = new Cercle(x,y,r);
	couches.obtenirCourant()->ajouter(c);
	mettreAJourInfo();
	afficher();
}

void Canevas::ajouterRectangle(int x, int y, int l, int h) {
	Rectangle* r = new Rectangle(x,y,l,h);
	couches.obtenirCourant()->ajouter(r);
	mettreAJourInfo();
	afficher();
}
void Canevas::ajouterCarre(int x, int y, int c) {
	Carre* carre = new Carre(x,y,c);
	couches.obtenirCourant()->ajouter(carre);
	mettreAJourInfo();
	afficher();
}
void Canevas::retirerForme() {
	couches.obtenirCourant()->retirerCourant();
	mettreAJourInfo();
	afficher();
}
void Canevas::modePileChange(bool mode) {
	// à implémeté quand je saurais wtf is le mode pile
}

void Canevas::couchePremiere() {
	if (couches.getTaille() == 0) return;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches[0]->changerEtat(ACTIVE);
	couches.definirIndexCourant(0);
	afficher();
}
void Canevas::couchePrecedente() {
	if (couches.getTaille() == 0) return;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches--;
	couches.obtenirCourant()->changerEtat(ACTIVE);
	mettreAJourInfo();
	afficher();
}
void Canevas::coucheSuivante() {
	if (couches.getTaille() == 0) return;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches++;
	couches.obtenirCourant()->changerEtat(ACTIVE);
	mettreAJourInfo();
	afficher();
}
void Canevas::coucheDerniere() {
	if (couches.getTaille() == 0) return;
	int index = couches.getTaille() - 1;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches.definirIndexCourant(index);
	couches.obtenirCourant()->changerEtat(ACTIVE);
	mettreAJourInfo();
	afficher();
}
void Canevas::formePremiere() {
	Couche* couche = couches.obtenirCourant();
	couche->formePremiere();
	mettreAJourInfo();
}

void Canevas::formePrecedente() {
	Couche* couche = couches.obtenirCourant();
	couche->formePrecedente();
	mettreAJourInfo();
}

void Canevas::formeSuivante() {
	Couche* couche = couches.obtenirCourant();
	couche->formeSuivante();
	mettreAJourInfo();
}

void Canevas::formeDerniere() {
	Couche* couche = couches.obtenirCourant();
	couche->formeDerniere();
	mettreAJourInfo();
}

void Canevas::mettreAJourInfo() {
	Informations info;
	info.nbCouches = couches.getTaille();
	info.nbFormesCanevas = nombreDeForme();
	if (couches.estVide()) info.coucheActive = -1;
	else info.coucheActive = couches.obtenirIndexCourant();
	info.aireCanevas = aire();

	info.nbFormesCouche = couches.obtenirCourant()->nombreDeForme();
	strncpy(info.etatCouche, "Active", 19);
	info.aireCouche = couches.obtenirCourant()->aire();
	info.formeActive = couches.obtenirCourant()->obtenirIndexFormeCourant();

	if (info.formeActive != -1) {
		info.coordX = couches.obtenirCourant()->obtenirCourant()->getAncrage().x;
		info.coordY = couches.obtenirCourant()->obtenirCourant()->getAncrage().y;
		info.aireForme = couches.obtenirCourant()->obtenirCourant()->aire();
		strncpy(info.informationForme, "UwU", 49);
	}
	else {
		info.coordX = 0;
		info.coordY = 0;
		info.aireForme = 0;
		strncpy(info.informationForme, "Aucune forme", 49);
	}
	setInformations(info);

}

int Canevas::nombreDeForme() {
	int n = 0;
	for (int i = 0; i < couches.getTaille(); i++) {
		n += couches[i]->nombreDeForme();
	}
	return n;
}


double Canevas::aire()
{
	double A = 0.0;

	for (int i = 0; i < couches.getTaille(); i++) {
		A += couches[i]->aire();
	}

	return A;
}
void Canevas::afficher()
{
	couches.obtenirCourant()->afficher(oss);
	dessiner(oss.str().c_str());
	oss.str("");
}

bool Canevas::coucheActiveEstVide() {
	for (int i = 0; i < couches.getTaille(); i++) {
		if (couches[i]->estActive()) return couches[i]->estVide();
	}
	return false;
}