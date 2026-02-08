#include "Owca.h"

std::unique_ptr<Organizm> Owca::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Owca>(polozenie);
}