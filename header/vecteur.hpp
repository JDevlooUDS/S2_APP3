#ifndef VECTEUR_H
#define VECTEUR_H
#include <iostream>
using namespace std;

template < typename T >
class Vecteur {

public:
	Vecteur();
	~Vecteur();
	int getCapacite();
	int getTaille();
	void reinitialiser();
	bool estVide();
	bool ajouter(T* obj);
	T* retirer(int index);
	T* obtenir(int index);
	T* obtenirCourant();
	void definirIndexCourant(int index);
	int obtenirIndexCourant();
	void afficher(ostream& s);
	T*& operator [](int index);
	void operator++(int);
	void operator--(int);
	Vecteur<T>& operator+=(T* obj);
	Vecteur<T>& operator=(Vecteur<T>& other);

private:
	void aggrandir();

	int capacite = 1;
	int taille = 0;
	int indexCourant = -1;
	T** list = nullptr;
	T* courant = nullptr;

};

template <typename T>
Vecteur<T>::Vecteur() {
	list = new T * [capacite];
	list[0] = nullptr;
}

template <typename T>
Vecteur<T>::~Vecteur() {
	delete[] list;
}

template <typename T>
int Vecteur<T>::getCapacite() {
	return capacite;
}

template <typename T>
int Vecteur<T>::getTaille() {
	return taille;
}

template <typename T>
bool Vecteur<T>::ajouter(T* obj) {
	for (int i = 0; i < capacite; i++) {
		if (list[i] != nullptr && i == (capacite - 1)) aggrandir();
		else if (list[i] == nullptr) {
			list[i] = obj;
			taille++;
			courant = obj;
			indexCourant = i;
			return true;
		}
	}
	return false;
}

template <typename T>
T* Vecteur<T>::retirer(int index) {
	if (index < 0 || index >= capacite) return nullptr;
	T* obj = list[index];
	list[index] = nullptr;
	T** temp = new T * [capacite];
	for (int i = 0; i < capacite; i++) {
		temp[i] = nullptr;
	}
	int j = 0;
	for (int i = 0; i < capacite; i++) {
		if (list[i] != nullptr) {
			temp[j] = list[i];
			j++;
		}
	}

	delete[] list;
	list = nullptr;
	list = temp;

	if (list[0] == nullptr) {
		indexCourant = -1;
		courant = nullptr;
	}
	else if (indexCourant == 0) {
		courant = list[indexCourant];
	}
	else {
		indexCourant--;
		courant = list[indexCourant];
	}
	taille--;
	return obj;
}

template <typename T>
T* Vecteur<T>::obtenir(int index) {
	if (index < 0 || index >= capacite) return nullptr;
	return list[index];
}

template <typename T>
void Vecteur<T>::reinitialiser() {
	delete[] list;
	list = nullptr;
	capacite = 1;
	taille = 0;
	list = new T*[capacite];
	list[0] = nullptr;
}

template <typename T>
bool Vecteur<T>::estVide() {
	return getTaille() == 0;
}

template <typename T>
void Vecteur<T>::afficher(ostream& s) {
	for (int i = 0; i < capacite; i++) {
		if (list[i] != nullptr) list[i]->afficher(s);
	}
}

template <typename T>
void Vecteur<T>::aggrandir() {
	int newCapacite = capacite * 2;
	T** newList = new T * [newCapacite];

	for (int i = 0; i < newCapacite; i++) {
		newList[i] = nullptr;
	}

	for (int i = 0; i < capacite; i++) {
		newList[i] = list[i];
	}
	delete[] list;
	capacite = newCapacite;
	list = newList;

}

template <typename T>
T*& Vecteur<T>::operator[](int index) {
	return list[index];
}

template <typename T>
void Vecteur<T>::operator++(int) {
	if (list[0] == nullptr) return;
	if (indexCourant == taille - 1) indexCourant = 0;
	else {
		indexCourant++;
	}
	courant = list[indexCourant];
}

template <typename T>
void Vecteur<T>::operator--(int) {
	if (list[0] == nullptr) return;
	if (indexCourant == 0) indexCourant = taille - 1;
	else {
		indexCourant--;
	}
	courant = list[indexCourant];
}

template <typename T>
Vecteur<T>& Vecteur<T>::operator+=(T* obj) {
	ajouter(obj);
	return *this;
}

template <typename T>
T* Vecteur<T>::obtenirCourant() {
	return courant;
}

template <typename T>
void Vecteur<T>::definirIndexCourant(int index) {
	if (list[0] == nullptr) return;
	indexCourant = index;
	courant = list[index];
}

template <typename T>
int Vecteur<T>::obtenirIndexCourant() {
	return indexCourant;
}

template <typename T>
ostream& operator<<(ostream& os, Vecteur<T>& v) {
	v.afficher(os);
	return os;
}

template <typename T>
ostream& operator>>(ostream& os, Vecteur<T>& v) {
	return os;
}

template <typename T>
Vecteur<T>& Vecteur<T>::operator=(Vecteur<T>& other) {
	if (this != &other) {
		delete[] list;
		capacite = other.capacite;
		taille = other.taille;
		indexCourant = other.indexCourant;
		courant = other.courant;
		list = new T * [capacite];
		for (int i = 0; i < capacite; i++) {
			list[i] = nullptr;
		}
		for (int i = 0; i < taille; i++) {
			list[i] = other.list[i];
		}
	}
	return *this;
}

#endif