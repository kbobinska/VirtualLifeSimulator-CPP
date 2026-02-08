#include "Czlowiek.h"
#include "Swiat.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

// Kody klawiszy
constexpr auto KLAWISZ_ESCAPE = 27;
constexpr auto STRZALKA = 224; // pocz¹tek dla znaku specjalnego - strza³ka
constexpr auto GORA = 72;
constexpr auto DOL = 80;
constexpr auto LEWO = 75;
constexpr auto PRAWO = 77;

// D³ugoœæ trwania umiejêtnoœci
constexpr auto LICZBA_TUR = 5;

void Czlowiek::akcja(Swiat& mojSwiat)
{
	std::cout << "\n==== STATYSTYKI CZ£OWIEKA ====" << std::endl;
	std::cout << "========== SI£A: " << this->sila << " ===========" << std::endl;

	// Dekrementacja liczników
	this->zmniejszLiczniki();

	bool wykonanoRuch = false;
	while (!wykonanoRuch)
	{
		int znak = _getch();
		if (znak == STRZALKA)
		{
			int strzalka = _getch();
			Wspolrzedne nowePole = this->obliczCel(strzalka, mojSwiat);

			if (nowePole != this->polozenie) // Jeœli valid ruch
			{
				this->obsluzRuchLubKolizje(nowePole, mojSwiat);
				wykonanoRuch = true;
			}
		}
		else if (char(znak) == 'n') // przycisk umiejêtnoœci
		{
			if (this->czasTrwaniaUmiejetnosci == 0 && this->czasCoolDown == 0)
			{
				// czasTrwaniaUmiejetnosci = czasCoolDown = LICZBA_TUR;
				czasTrwaniaUmiejetnosci = LICZBA_TUR;
				std::cout << "NIEŒMIERTELNOŒÆ AKTYWOWANA!" << std::endl;
			}
			else if (czasTrwaniaUmiejetnosci == 0 && czasCoolDown > 0)
				std::cout << "Umiejêtnoœæ jeszcze siê regeneruje! Pozosta³o tur: " << czasCoolDown << std::endl;
		}
		else if (char(znak) == KLAWISZ_ESCAPE) // klawisz wyjœcia z gry
		{
			std::cout << "GRA ZAKOÑCZONA" << std::endl;
			mojSwiat.zakonczGre();
			wykonanoRuch = true;
		}
		else if (char(znak) == 's' || char(znak) == 'S')
			mojSwiat.zapiszGre();
		else if (char(znak) == 'w' || char(znak) == 'W')
		{
			mojSwiat.wczytajGre();
			return;
		}
	}
}

void Czlowiek::zmniejszLiczniki()
{
	if (this->czasTrwaniaUmiejetnosci > 0)
	{
		czasTrwaniaUmiejetnosci--;
		if (czasTrwaniaUmiejetnosci == 0) {
			std::cout << "Supermoc wygas³a!" << std::endl;
			czasCoolDown = LICZBA_TUR;
		}
		else
			std::cout << "Nieœmiertelnoœæ aktywna (pozosta³o tur: " << czasTrwaniaUmiejetnosci << ")" << std::endl;
	}
	else if (this->czasCoolDown > 0)
	{
		czasCoolDown--;
		if (czasCoolDown == 0)
			std::cout << "Supermoc ponownie gotowa do u¿ycia!" << std::endl;
	}
}

void Czlowiek::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	if (atakujacy.getSila() >= this->sila && this->czySuperMocAktywna())
	{
		Wspolrzedne pierwotnePolozenie = this->polozenie;

		this->wechLubUnik(this->polozenie, mojSwiat);
		Wspolrzedne polozeniePoUniku = this->polozenie;

		if (polozeniePoUniku != pierwotnePolozenie)
			atakujacy.przesunSie(mojSwiat, pierwotnePolozenie);

		return;
	}

	Zwierze::kolizja(atakujacy, mojSwiat); // jeœli atakuj¹cy s³abszy - klasyczna kolizja
}

Wspolrzedne Czlowiek::obliczCel(const int& strzalka, const Swiat& swiat) const
{
	Wspolrzedne cel = this->polozenie;

	switch (strzalka)
	{
	case GORA:
		if (cel.y > 0)
			cel.y--;
		break;
	case DOL:
		if (cel.y + 1 < swiat.getWysokosc())
			cel.y++;
		break;
	case LEWO:
		if (cel.x > 0)
			cel.x--;
		break;
	case PRAWO:
		if (cel.x + 1 < swiat.getSzerokosc())
			cel.x++;
		break;
	}

	return cel;
}

void Czlowiek::reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat)
{
	// W przypadku super mocy
	if (this->czySuperMocAktywna())
	{
		this->wechLubUnik(poleZabijanego, swiat);

		std::stringstream ss;
		ss << "Cz³owiek na polu: " << poleZabijanego.x << ", " << poleZabijanego.y
			<< " wykona³ unik przed " << nazwaZabijajacego;
		swiat.dodajLog(ss.str());

		return;
	}

	Organizm::reakcjaNaSmierc(poleZabijanego, nazwaZabijajacego, swiat);
	swiat.czlowiekZginal();

	std::stringstream ss;
	ss << "Cz³owiek zosta³ zabity przez " << nazwaZabijajacego;
	swiat.dodajLog(ss.str());

	std::cout << "Cz³owiek zgin¹³" << std::endl;
	Sleep(2000);
}

void Czlowiek::zapisz(std::ostream& out) const
{
	out << this->symbol << " " << this->polozenie.x << " " << this->polozenie.y
		<< " " << this->sila << " " << this->inicjatywa << " " << this->wiek
		<< " " << this->czasTrwaniaUmiejetnosci << " " << this->czasCoolDown << "\n";
}