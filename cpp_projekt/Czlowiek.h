#pragma once
#include "Zwierze.h"

class Czlowiek : public Zwierze
{
	unsigned int czasTrwaniaUmiejetnosci;
	unsigned int czasCoolDown;

	Wspolrzedne obliczCel(const int& strzalka, const Swiat& swiat) const;
	std::unique_ptr<Organizm> stworzDziecko(const Wspolrzedne& polozenie) override { return nullptr; }
	bool czySuperMocAktywna() const { return czasTrwaniaUmiejetnosci > 0; }
	void zmniejszLiczniki();

public:
	Czlowiek(Wspolrzedne polozenie)
		: Zwierze(polozenie, 5, 4, 'C'),
		czasTrwaniaUmiejetnosci(0),
		czasCoolDown(0) {
	}
	Czlowiek(Wspolrzedne polozenie, unsigned int s, unsigned int i, unsigned int w, unsigned int czasTrwaniaUm, unsigned int czasCoolDown)
		: Zwierze(polozenie, s, i, 'C')
	{
		this->wiek = w;
		this->czasTrwaniaUmiejetnosci = czasTrwaniaUm;
		this->czasCoolDown = czasCoolDown;
	}

	void zapisz(std::ostream& out) const override;

	// Implementacja wirtualnych metod z klasy bazowej
	void reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat) override;
	void akcja(Swiat& mojSwiat) override;
	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	std::string getNazwa() const override { return "Cz³owiek"; }
};