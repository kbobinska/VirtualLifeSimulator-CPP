#include "Lis.h"
#include "Swiat.h"

std::unique_ptr<Organizm> Lis::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Lis>(polozenie);
}

void Lis::akcja(Swiat& mojSwiat)
{
	this->wechLubUnik(this->polozenie, mojSwiat);
}