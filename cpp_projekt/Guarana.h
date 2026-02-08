#pragma once
#include "Roslina.h"

class Guarana : public Roslina
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Guarana(Wspolrzedne polozenie) : Roslina(polozenie, 0, 'G') {}
	Guarana(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Roslina(polozenie, s, 'G')
	{
		this->wiek = w;
	}

	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Guarana"; }
};