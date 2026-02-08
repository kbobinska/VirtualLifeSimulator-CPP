#pragma once

#include "Zwierze.h"

class Antylopa : public Zwierze
{
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override;
public:
	Antylopa(Wspolrzedne polozenie) : Zwierze(polozenie, 4, 4, 'A') {}
	Antylopa(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w)
		: Zwierze(polozenie, s, i, 'A')
	{
		this->wiek = w;
	}

	// Nadpisanie metod wirtualnych
	unsigned int zasiegRuchu() const override { return 2; }
	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Antylopa"; }
};