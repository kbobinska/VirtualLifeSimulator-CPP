#include "Roslina.h"
#include "Swiat.h"

void Roslina::akcja(Swiat& mojSwiat)
{
	bool powinnaSieRozprzestrzenic = (rand() % 10 == 0);
	std::vector<Wspolrzedne> wolnePola = mojSwiat.filtrujWolnePola(mojSwiat.znajdzSasiedniePola(this->polozenie));

	if (!powinnaSieRozprzestrzenic || wolnePola.empty())
	{
		return;
	}

	Wspolrzedne wylosowanePole = mojSwiat.losujPole(wolnePola);

	auto nowaRoslina = this->stworzDziecko(wylosowanePole);
	mojSwiat.dodajOrganizm(std::move(nowaRoslina));
}

void Roslina::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	this->dodajLogOZjedzeniu(atakujacy, mojSwiat);

	atakujacy.przesunSie(mojSwiat, this->polozenie);
	this->setMartwy();
}

void Roslina::zabijAtakujacego(Organizm& atakujacy, Swiat& mojSwiat)
{
	// Roœlina jest zjadana
	mojSwiat.wyczyscPole(this->polozenie);
	this->setMartwy();

	this->dodajLogOZjedzeniu(atakujacy, mojSwiat);

	// Atakuj¹cy umiera
	atakujacy.reakcjaNaSmierc(this->polozenie, this->getNazwa(), mojSwiat);
}

void Roslina::dodajLogOZjedzeniu(const Organizm& atakujacy, Swiat& mojSwiat) const
{
	std::stringstream ss;
	ss << this->getNazwa() << " na polu: " << this->polozenie.x << ", " << this->polozenie.y
		<< " zosta³ zjedzony przez " << atakujacy.getNazwa();
	mojSwiat.dodajLog(ss.str());
}