#pragma once
#include "Zwierze.h"

class Lis : public Zwierze
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Lis(Wspolrzedne polozenie) : Zwierze(polozenie, 3, 7, 'L') {}
	Lis(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Zwierze(polozenie, s, i, 'L')
	{
		this->wiek = w;
	}

	// Nadpisanie metod wirtualnych
	void akcja(Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Lis"; }
};