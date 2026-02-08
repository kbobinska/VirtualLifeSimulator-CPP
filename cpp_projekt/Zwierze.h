#pragma once
#include "Organizm.h"

class Zwierze : public Organizm
{
protected:
	Zwierze(Wspolrzedne _polozenie, unsigned int _sila, unsigned int _inicjatywa, char _symbol)
		: Organizm(_polozenie, _sila, _inicjatywa, _symbol) {
	}
	// Klasa jest abstrakcyjna, bo ma czysto wirtualn¹ metodê z klasy pochodnej
	// stworzDziecko i getNazwa

	void rozmnoz(const Zwierze& partner, Swiat& swiat);
	void obsluzRuchLubKolizje(const Wspolrzedne& nowePole, Swiat& mojSwiat);
	void wechLubUnik(const Wspolrzedne& poleZKtoregoUciekam, Swiat& swiat); // u¿ywa lis oraz cz³owiek

public:
	bool czyTenSamGatunek(const Organizm& inny) const;

	virtual bool czyOdbilAtak(const Organizm& atakujacy, Swiat& mojSwiat) const { return false; }
	virtual unsigned int zasiegRuchu() const { return 1; }

	void zwiekszSile(const int& dodatkowaSila) override { this->sila += dodatkowaSila; }

	// Implementacja/nadpisanie wirtualnych metod z klasy bazowej
	bool czyZwierze() const override { return true; }
	void przesunSie(Swiat& mojSwiat, const Wspolrzedne& nowePole) override;
	void akcja(Swiat& mojSwiat) override;
	void kolizja(Organizm& atakujacy, Swiat& mojSwiat) override;
	void reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat) override;
};