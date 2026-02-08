#pragma once
#include "Roslina.h"

class WilczeJagody : public Roslina
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	WilczeJagody(Wspolrzedne polozenie) : Roslina(polozenie, 99, 'J') {}
	WilczeJagody(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Roslina(polozenie, s, 'J')
	{
		this->wiek = w;
	}

	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Wilcze jagody"; }
};