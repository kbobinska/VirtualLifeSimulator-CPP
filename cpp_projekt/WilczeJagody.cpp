#include "WilczeJagody.h"
#include "Swiat.h"

std::unique_ptr<Organizm> WilczeJagody::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<WilczeJagody>(polozenie);
}

void WilczeJagody::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	this->zabijAtakujacego(atakujacy, mojSwiat);
}