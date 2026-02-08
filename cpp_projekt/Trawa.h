#pragma once
#include "Roslina.h"

class Trawa : public Roslina
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Trawa(Wspolrzedne polozenie) : Roslina(polozenie, 0, 'T') {}
	Trawa(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Roslina(polozenie, s, 'T')
	{
		this->wiek = w;
	}
	std::string getNazwa() const override { return "Trawa"; }
};