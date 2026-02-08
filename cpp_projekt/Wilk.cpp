#include "Wilk.h"

std::unique_ptr<Organizm> Wilk::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Wilk>(polozenie);
}