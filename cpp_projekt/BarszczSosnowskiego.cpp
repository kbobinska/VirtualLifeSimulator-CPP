#include "BarszczSosnowskiego.h"
#include "Swiat.h"

std::unique_ptr<Organizm> BarszczSosnowskiego::stworzDziecko(const Wspolrzedne& polozenie)
{
	return std::make_unique<BarszczSosnowskiego>(polozenie);
}

void BarszczSosnowskiego::akcja(Swiat& mojSwiat)
{
	auto sasiedniePola = mojSwiat.znajdzSasiedniePola(this->polozenie);

	// jeœli bêdzie cyber-owca - zamieniæ czyZwierze() na warunek o odpornoœci
	for (auto& pole : sasiedniePola)
	{
		auto kandydat = mojSwiat.znajdzOrganizm(pole);
		if (kandydat && kandydat->czyZwierze())
		{
			auto poleZabijanego = kandydat->getPolozenie();
			kandydat->reakcjaNaSmierc(poleZabijanego, this->getNazwa(), mojSwiat);
		}
	}

	// Na koñcu te¿ próbuje siê rozsiaæ?
	Roslina::akcja(mojSwiat);
}

void BarszczSosnowskiego::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
	// jeœli bêdzie cyber-owca - zamieniæ czyZwierze() na warunek o odpornoœci i dodaæ

	this->zabijAtakujacego(atakujacy, mojSwiat);
}