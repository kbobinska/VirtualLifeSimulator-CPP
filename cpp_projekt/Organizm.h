#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <sstream> 
#include "Wspolrzedne.h"

using namespace std;

class Swiat; // Komunikat - bêdziemy odnosiæ siê do klasy Swiat

class Organizm
{
protected:
	// Sta³e w³asnoœci
	const unsigned int inicjatywa;
	const char symbol;

	// Zmienne w³asnoœci
	unsigned int sila;
	unsigned int wiek;
	bool martwy;
	Wspolrzedne polozenie;

	// Protected konstruktor - dla klas pochodnych
	Organizm(Wspolrzedne _polozenie, unsigned int _sila, unsigned int _inicjatywa, char _symbol, unsigned int wiek = 0);
	virtual std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) = 0;
public:
	virtual ~Organizm() = default; // dla poprawnego dzia³ania std::unique_ptr

	// Gettery i settery
	unsigned int getInicjatywa() const { return this->inicjatywa; }
	unsigned int getSila() const { return this->sila; }
	Wspolrzedne getPolozenie() const { return this->polozenie; }
	void setPolozenie(Wspolrzedne nowePolozenie) { this->polozenie = nowePolozenie; }
	bool getMartwy() const { return this->martwy; }
	void setMartwy(bool _martwy = true) { this->martwy = _martwy; }
	unsigned int getWiek() const { return this->wiek; }
	void zwiekszWiek(unsigned int doDodania = 1) { this->wiek += doDodania; }

	void rysowanie(std::ostream& out = std::cout) const;

	virtual void zapisz(std::ostream& out) const;
	virtual void reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat);
	virtual void zwiekszSile(const int& dodatkowaSila) {}; // ewentualnie do zmiany i do dodania tylko u zwierzêcia
	virtual void przesunSie(Swiat& mojSwiat, const Wspolrzedne& nowePole) {}; // domyœlnie brak ruchu
	// Metody czysto wirtualne
	virtual void akcja(Swiat& mojSwiat) = 0;
	virtual void kolizja(Organizm& atakujacy, Swiat& mojSwiat) = 0;
	virtual bool czyZwierze() const = 0;
	virtual std::string getNazwa() const = 0;
};