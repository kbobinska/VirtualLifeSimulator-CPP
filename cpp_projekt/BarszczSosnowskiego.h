#pragma once
#include "Roslina.h"

class BarszczSosnowskiego : public Roslina
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	BarszczSosnowskiego(Wspolrzedne polozenie) : Roslina(polozenie, 10, 'B') {}
	BarszczSosnowskiego(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Roslina(polozenie, s, 'B')
	{
		this->wiek = w;
	}

	void akcja(Swiat& mojSwiat) override;
	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Barszcz sosnowskiego"; }
};