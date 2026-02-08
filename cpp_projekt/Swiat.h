#pragma once

#include "Owca.h"
#include "Wilk.h"
#include "Lis.h"
#include "Zolw.h"
#include "Antylopa.h"
#include "Trawa.h"
#include "Mlecz.h"
#include "Guarana.h"
#include "WilczeJagody.h"
#include "BarszczSosnowskiego.h"
#include "Czlowiek.h"

#include <cstdlib>
#include <ctime>
#include <memory>
#include <string>

// using namespace std;

class Swiat
{
	// Skalowanie liczby organizmów
	static constexpr unsigned int LICZBA_TYPOW_BEZ_C = 10;
	static constexpr unsigned int MINIMUM = 1;
	static constexpr unsigned int WSP_OWCA = 40;
	static constexpr unsigned int WSP_LIS = 50;
	static constexpr unsigned int WSP_TRAWA = 90;
	static constexpr unsigned int WSP_MLECZ = 120;
	static constexpr unsigned int WSP_JAGODY = 140;
	static constexpr unsigned int WSP_BARSZCZ = 150;
	static constexpr unsigned int WSP_INNE = 70;

	// Wymiary planszy
	unsigned int szerokosc;
	unsigned int wysokosc;

	// Kontenery z organizmami
	std::vector<std::unique_ptr<Organizm>> organizmy;
	std::vector<std::unique_ptr<Organizm>> nowonarodzeni;

	// Plansza ([y][x])
	std::vector<std::vector<Organizm*>> plansza;

	// Logi
	std::vector<std::string> dziennikZdarzen;

	// Koniec gry
	bool koniecGry;
	bool czlowiekZyje;

	// Flaga do wczytywania
	bool graWczytanaWTejTurze = false;

	// Metody pomocnicze
	void ustawPoczatkowyStanOrganizmow(std::vector<Wspolrzedne>& pustePola);
	void sortujOrganizmy();
	void zaktualizujStany();
	void stworzWczytywanyOrganizm(const std::string& linia);
	void resetujSwiat(unsigned int nowaSzer, unsigned int nowaWys);
	void zarzadzanieBezCzlowieka();

	// Szablon do pocz¹tkowego tworzenia organizmów - szablony powinniœmy dodawaæ w plikach .h
	template <typename T>
	void dodajWieleOrganizmow(const unsigned int& liczbaOrganizmow, std::vector<Wspolrzedne>& pustePola)
	{
		for (unsigned int i = 0; i < liczbaOrganizmow; i++)
		{
			if (pustePola.empty())
				return;
			auto nowyOrganizm = std::make_unique<T>(this->losujPole(pustePola));
			this->dodajOrganizm(std::move(nowyOrganizm), false);
		}
	}

public:
	Swiat(unsigned int szer, unsigned int wys);
	//~Swiat() {};

	// Gettery i settery
	unsigned int getWysokosc() const { return wysokosc; }
	unsigned int getSzerokosc() const { return szerokosc; }
	bool getKoniecGry() const { return koniecGry; }
	void zakonczGre() { this->koniecGry = true; }
	void czlowiekZginal() { this->czlowiekZyje = false; }
	bool czyCzlowiekZyje() const { return czlowiekZyje; }
	Organizm* znajdzOrganizm(const Wspolrzedne& wsp) const;
	void dodajOrganizm(std::unique_ptr<Organizm> org, bool nowonarodzony = true);
	void dodajDoPlanszy(Organizm& org);
	void wyczyscPole(const Wspolrzedne& wsp);
	void dodajLog(const std::string& komunikat);

	// Metody pomocnicze
	std::vector<Wspolrzedne> znajdzSasiedniePola(const Wspolrzedne& pole, const unsigned int& zasieg = 1) const;
	std::vector<Wspolrzedne> filtrujWolnePola(const std::vector<Wspolrzedne>& listaPol) const;
	std::vector<Wspolrzedne> znajdzPolaBezSilniejszych(const unsigned int& wartoscSily, const Wspolrzedne& pole) const;
	Wspolrzedne losujPole(std::vector<Wspolrzedne>& listaPol) const; // modyfikuje listê pól - usuwa wybrane pole

	// Zarz¹dzanie gr¹
	void przeprowadzGre();
	void wykonajTure();
	void rysujSwiat() const;
	void wyswietlZdarzenia() const;
	void zapiszGre() const;
	void wczytajGre();

	static constexpr unsigned int MINIMALNA_POWIERZCHNIA = 1 + (LICZBA_TYPOW_BEZ_C * MINIMUM);
};