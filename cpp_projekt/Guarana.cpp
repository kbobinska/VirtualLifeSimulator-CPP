#include "Guarana.h"
#include "Swiat.h"

std::unique_ptr<Organizm> Guarana::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<Guarana>(polozenie);
}

void Guarana::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	Roslina::kolizja(atakujacy, mojSwiat);
	atakujacy.zwiekszSile(3);

	std::stringstream ss;
	ss << atakujacy.getNazwa() << " zwiêksza swoj¹ si³ê o 3 po zjedzeniu " << this->getNazwa();
	mojSwiat.dodajLog(ss.str());
}