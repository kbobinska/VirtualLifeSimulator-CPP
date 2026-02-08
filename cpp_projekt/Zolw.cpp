#include "Zolw.h"
#include "Swiat.h"

std::unique_ptr<Organizm> Zolw::stworzDziecko(const Wspolrzedne& polozenie)
{
    return std::make_unique<Zolw>(polozenie);
}

void Zolw::akcja(Swiat& mojSwiat)
{
    if (rand() % 4 != 0) // 75% szans na brak ruchu
    {
        return;
    }

    Zwierze::akcja(mojSwiat);
}

// ¯ó³w odbija ataki napastników o sile <5
bool Zolw::czyOdbilAtak(const Organizm& atakujacy, Swiat& mojSwiat) const
{
    if (atakujacy.getSila() < 5)
    {
        std::stringstream ss;
        ss << this->getNazwa() << " na polu: " << this->polozenie.x << ", " << this->polozenie.y << " odbija atak " << atakujacy.getNazwa();
        mojSwiat.dodajLog(ss.str());

        return true;
    }
    return false;
}