#include "Zwierze.h"
#include "Swiat.h" // konieczne do u¿ycia metod klasy Swiat
#include <typeinfo>
#include <algorithm>

void Zwierze::akcja(Swiat& mojSwiat)
{
	// Znalezienie s¹siednich pól oraz wylosowanie jednego z nich
	auto sasiedniePola = mojSwiat.znajdzSasiedniePola(this->polozenie, this->zasiegRuchu());
	Wspolrzedne wylosowanePole = mojSwiat.losujPole(sasiedniePola);

	this->obsluzRuchLubKolizje(wylosowanePole, mojSwiat);
}

void Zwierze::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	if (this->czyTenSamGatunek(atakujacy))
	{
		// Jeœli zwierzêta tego samego typu - rozmna¿anie
		auto* partner = dynamic_cast<Zwierze*>(&atakujacy);
		this->rozmnoz(*partner, mojSwiat);
	}
	else
	{
		// Atak

		// Czy atakowany odbija atak
		if (this->czyOdbilAtak(atakujacy, mojSwiat))
			return;

		if (this->sila > atakujacy.getSila())
		{
			// Wygrywa atakowany
			atakujacy.reakcjaNaSmierc(this->polozenie, this->getNazwa(), mojSwiat);
		}
		else
		{
			// Wygrywa atakuj¹cy
			this->reakcjaNaSmierc(this->polozenie, atakujacy.getNazwa(), mojSwiat);
			atakujacy.przesunSie(mojSwiat, this->polozenie);
		}
	}
}

void Zwierze::obsluzRuchLubKolizje(const Wspolrzedne& nowePole, Swiat& mojSwiat)
{
	Organizm* atakowany = mojSwiat.znajdzOrganizm(nowePole);

	// Jeœli pole jest puste - zmieniæ pozycjê organizmu
	if (atakowany == nullptr)
	{
		this->przesunSie(mojSwiat, nowePole);
	}
	// Jeœli pole ma w³aœciciela - kolizja
	else
	{
		atakowany->kolizja(*this, mojSwiat);
	}
}

void Zwierze::przesunSie(Swiat& mojSwiat, const Wspolrzedne& nowePole)
{
	mojSwiat.wyczyscPole(this->polozenie);
	this->polozenie = nowePole;
	mojSwiat.dodajDoPlanszy(*this);
}

void Zwierze::rozmnoz(const Zwierze& partner, Swiat& swiat)
{
	auto polaA = swiat.filtrujWolnePola(swiat.znajdzSasiedniePola(this->polozenie));
	auto polaB = swiat.filtrujWolnePola(swiat.znajdzSasiedniePola(partner.getPolozenie()));

	std::vector<Wspolrzedne> kandydaci;

	// Wspólne pola
	for (const auto& pole : polaA)
	{
		if (std::find(polaB.begin(), polaB.end(), pole) != polaB.end())
			kandydaci.push_back(pole);
	}

	// Jeœli brak wspólnych - suma wolnych pól wokó³ rodziców
	if (kandydaci.empty())
	{
		kandydaci = polaA;
		for (const auto& pole : polaB)
		{
			if (std::find(kandydaci.begin(), kandydaci.end(), pole) == kandydaci.end())
				kandydaci.push_back(pole); // unikniêcie duplikatów
		}
	}

	if (kandydaci.empty())
		return; // brak miejsca na dziecko

	auto noweZwierze = this->stworzDziecko(swiat.losujPole(kandydaci));

	if (noweZwierze) // cz³owiek siê nie rozmna¿a
		swiat.dodajOrganizm(std::move(noweZwierze));
}

bool Zwierze::czyTenSamGatunek(const Organizm& inny) const
{
	return typeid(*this) == typeid(inny);
}

void Zwierze::wechLubUnik(const Wspolrzedne& poleZKtoregoUciekam, Swiat& swiat)
{
	auto mozliwePola = swiat.znajdzPolaBezSilniejszych(this->sila, poleZKtoregoUciekam);

	if (mozliwePola.empty())
	{
		return; // jeœli dooko³a tylko silniejsi przeciwnicy - zostaæ na miejscu
	}

	auto wylosowanePole = swiat.losujPole(mozliwePola);
	this->obsluzRuchLubKolizje(wylosowanePole, swiat);
}

void Zwierze::reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat)
{
	// metoda z klasy bazowej
	// komunikat

	Organizm::reakcjaNaSmierc(poleZabijanego, nazwaZabijajacego, swiat);

	std::stringstream ss;
	ss << nazwaZabijajacego << " zabil " << this->getNazwa() << " na polu: "
		<< poleZabijanego.x << ", " << poleZabijanego.y;

	swiat.dodajLog(ss.str());
}