#pragma once
#include "Zwierze.h"

class Wilk : public Zwierze
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Wilk(Wspolrzedne polozenie) : Zwierze(polozenie, 9, 5, 'W') {}
	Wilk(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Zwierze(polozenie, s, i, 'W')
	{
		this->wiek = w;
	}

	std::string getNazwa() const override { return "Wilk"; }
};