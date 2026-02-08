#include "Mlecz.h"

std::unique_ptr<Organizm> Mlecz::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Mlecz>(polozenie);
}

void Mlecz::akcja(Swiat& mojSwiat)
{
	for (int i = 0; i < 3; i++)
		Roslina::akcja(mojSwiat);
}