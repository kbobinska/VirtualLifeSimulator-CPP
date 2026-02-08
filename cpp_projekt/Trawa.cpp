#include "Trawa.h"

std::unique_ptr<Organizm> Trawa::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Trawa>(polozenie);
}