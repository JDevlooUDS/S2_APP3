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
	Couche* temp = couches.obtenirCourant();
	if (temp != nullptr) temp->changerEtat(INACTIVE);
	Couche* c = new Couche();
	couches += c;
	c->changerEtat(ACTIVE);
	afficher();
}

void Canevas::coucheRetirer() {
	int index = couches.obtenirIndexCourant();
	Couche* temp = couches[index];
	couches.retirer(index);
	delete temp;
	temp = nullptr;
	if (couches.estVide()) {
		coucheAjouter();
	}
	couchePremiere();
	afficher();
}
void Canevas::coucheTranslater(int deltaX, int deltaY) {
	couches.obtenirCourant()->translater(deltaX, deltaY);
	afficher();
}

void Canevas::ajouterCercle(int x, int y, int r) {
	Cercle* c = new Cercle(x,y,r);
	Couche* coucheCourante = couches.obtenirCourant();
	if (coucheCourante != nullptr) {
		couches.obtenirCourant()->ajouter(c);
		afficher();
	}
}

void Canevas::ajouterRectangle(int x, int y, int l, int h) {
	Rectangle* r = new Rectangle(x,y,l,h);
	Couche* coucheCourante = couches.obtenirCourant();
	if (coucheCourante != nullptr) {
		couches.obtenirCourant()->ajouter(r);
		afficher();
	}
}
void Canevas::ajouterCarre(int x, int y, int c) {
	Carre* carre = new Carre(x,y,c);
	Couche* coucheCourante = couches.obtenirCourant();
	if (coucheCourante != nullptr) {
		couches.obtenirCourant()->ajouter(carre);
		afficher();
	}
}
void Canevas::retirerForme() {
	Couche* coucheCourante = couches.obtenirCourant();
	if (coucheCourante != nullptr) {
		coucheCourante->retirerCourant();
		afficher();
	}
}
void Canevas::modePileChange(bool mode) {
	modePile = mode;
	afficher();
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
	afficher();
}
void Canevas::coucheSuivante() {
	if (couches.getTaille() == 0) return;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches++;
	couches.obtenirCourant()->changerEtat(ACTIVE);
	afficher();
}
void Canevas::coucheDerniere() {
	if (couches.getTaille() == 0) return;
	int index = couches.getTaille() - 1;
	couches.obtenirCourant()->changerEtat(INACTIVE);
	couches.definirIndexCourant(index);
	couches.obtenirCourant()->changerEtat(ACTIVE);
	afficher();
}
void Canevas::formePremiere() {
	Couche* couche = couches.obtenirCourant();
	if (couche == nullptr) return;
	couche->formePremiere();
	afficher();
}

void Canevas::formePrecedente() {
	Couche* couche = couches.obtenirCourant();
	if (couche == nullptr) return;
	couche->formePrecedente();
	afficher();
}

void Canevas::formeSuivante() {
	Couche* couche = couches.obtenirCourant();
	if (couche == nullptr) return;
	couche->formeSuivante();
	afficher();
}

void Canevas::formeDerniere() {
	Couche* couche = couches.obtenirCourant();
	if (couche == nullptr) return;
	couche->formeDerniere();
	afficher();
}

void Canevas::mettreAJourInfo() {
	Informations info;
	info.nbCouches = couches.getTaille();
	info.nbFormesCanevas = nombreDeForme();
	if (couches.estVide()) info.coucheActive = -1;
	else info.coucheActive = couches.obtenirIndexCourant();
	info.aireCanevas = aire();

	if (info.nbCouches == 0) {
		info.nbFormesCouche = 0;
		strncpy(info.etatCouche, "Aucune couche", 13);
		info.aireCouche = 0;
		info.formeActive = -1;
	}
	else {
		info.nbFormesCouche = couches.obtenirCourant()->nombreDeForme();
		strncpy(info.etatCouche, "Active", 6);
		info.aireCouche = couches.obtenirCourant()->aire();
		info.formeActive = couches.obtenirCourant()->obtenirIndexFormeCourant();
	}

	if (info.formeActive != -1) {
		info.coordX = couches.obtenirCourant()->obtenirCourant()->getAncrage().x;
		info.coordY = couches.obtenirCourant()->obtenirCourant()->getAncrage().y;
		info.aireForme = couches.obtenirCourant()->obtenirCourant()->aire();
		ostringstream os;
		couches.obtenirCourant()->obtenirCourant()->afficher(os);
		string s = os.str();
		if (!s.empty() && s.back() == '\n') s.pop_back();
		s += "\0";
		strncpy(info.informationForme, s.c_str(), s.length());
	}
	else {
		info.coordX = 0;
		info.coordY = 0;
		info.aireForme = 0;
		strncpy(info.informationForme, "Aucune forme", 12);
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
	if (modePile) {
		for (int i = couches.getTaille() - 1; i >= 0; i--) {
			couches[i]->afficher(oss);
		}
	}
	else {
		for (int i = 0; i < couches.getTaille(); i++) {
			couches[i]->afficher(oss);
		}
	}
	dessiner(oss.str().c_str());
	oss.str("");
	mettreAJourInfo();
}

bool Canevas::ouvrirFichier(const char* nom) {

	ifstream file(nom);
	if (!file.is_open()) return false;
	reinitialiserCanevas();
	string line;
	Vecteur<Couche> temp;
	Couche* c = nullptr;
	int indexCount = 0;
	int activeIndex = 0;
	while (getline(file, line)) {
		int count = 0;
		switch (line[0])
		{
		case ('L'): {
			c = new Couche();
			if (line[2] == 'a') {
				c->changerEtat(ACTIVE);
				activeIndex = indexCount;
			}
			else if (line[2] == 'x') c->changerEtat(INACTIVE);
			temp += c;
			indexCount++;
			break;
		}
		case ('R'): {
			string rX = "";
			string rY = "";
			string l = "";
			string h = "";
			for (int i = 2; i < line.length(); i++) {
				if (line[i] == ' ') {
					count++;
					continue;
				}
				if (line[i] == '\n') break;
				if (count == 0) rX += line[i];
				else if (count == 1) rY += line[i];
				else if (count == 2) l += line[i];
				else h += line[i];
			}
			Rectangle* r = new Rectangle(stoi(rX), stoi(rY), stoi(l), stoi(h));
			c->ajouter(r);
		}
				  break;
		case ('K'): {
			string kX = "";
			string kY = "";
			string cote = "";
			for (int i = 2; i < line.length(); i++) {
				if (line[i] == ' ') {
					count++;
					continue;
				}
				if (line[i] == '\n') break;
				if (count == 0) kX += line[i];
				else if (count == 1) kY += line[i];
				else if (count == 2) cote += line[i];
			}
			Carre* k = new Carre(stoi(kX), stoi(kY), stoi(cote));
			c->ajouter(k);
		}
				  break;
		case ('C'): {
			string cX = "";
			string cY = "";
			string rayon = "";
			for (int i = 2; i < line.length(); i++) {
				if (line[i] == ' ') {
					count++;
					continue;
				}
				if (line[i] == '\n') break;
				if (count == 0) cX += line[i];
				else if (count == 1) cY += line[i];
				else if (count == 2) rayon += line[i];
			}
			Cercle* cercle = new Cercle(stoi(cX), stoi(cY), stoi(rayon));
			c->ajouter(cercle);
		}
				  break;
		default:
			break;
		}
	}
	for (int i = 0; i < couches.getCapacite(); i++) {
		if (couches[i] != nullptr) {
			delete couches[i];
			couches[i] = nullptr;
		}
	}
	couches = temp;
	couches.definirIndexCourant(activeIndex);
	file.close();
	afficher();
	return true;
}

bool Canevas::sauvegarderFichier(const char* nom) {
	ofstream file(nom);
	if (!file.is_open()) return false;
	file << couches;
	file.close();
	return true;
}