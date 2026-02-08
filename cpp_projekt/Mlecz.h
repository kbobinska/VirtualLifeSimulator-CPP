#pragma once
#include "Roslina.h"

class Mlecz : public Roslina
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Mlecz(Wspolrzedne polozenie) : Roslina(polozenie, 0, 'M') {}
	Mlecz(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Roslina(polozenie, s, 'M')
	{
		this->wiek = w;
	}

	void akcja(Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Mlecz"; }
};