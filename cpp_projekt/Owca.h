#pragma once
#include "Zwierze.h"

class Owca : public Zwierze
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Owca(Wspolrzedne polozenie) : Zwierze(polozenie, 4, 4, 'O') {}
	Owca(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Zwierze(polozenie, s, i, 'O')
	{
		this->wiek = w;
	}
	std::string getNazwa() const override { return "Owca"; }
};