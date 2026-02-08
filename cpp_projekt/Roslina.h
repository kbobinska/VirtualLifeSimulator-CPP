#pragma once
#include "Organizm.h"

class Roslina : public Organizm
{
protected:
	Roslina(Wspolrzedne _polozenie, unsigned int _sila, char _symbol)
		: Organizm(_polozenie, _sila, 0, _symbol) {
	}

	// Klasa jest abstrakcyjna, bo ma czysto wirtualne metody z klasy bazowej - jak Zwierze
	void zabijAtakujacego(Organizm& atakujacy, Swiat& mojSwiat);
	void dodajLogOZjedzeniu(const Organizm& atakujacy, Swiat& mojSwiat) const;
public:
	// Implementacja/nadpisanie wirtualnych metod z klasy bazowej
	bool czyZwierze() const override { return false; }
	void akcja(Swiat& mojSwiat) override;
	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
};