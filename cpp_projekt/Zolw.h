#pragma once

#include "Zwierze.h"

class Zolw : public Zwierze
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Zolw(Wspolrzedne polozenie) : Zwierze(polozenie, 2, 1, 'Z') {}
	Zolw(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Zwierze(polozenie, s, i, 'Z')
	{
		this->wiek = w;
	}

	bool czyOdbilAtak(const Organizm& atakujacy, Swiat& mojSwiat) const override;

	// Nadpisanie wirtualnych metod z klasy bazowej
	void akcja(Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "¯ó³w"; }
};