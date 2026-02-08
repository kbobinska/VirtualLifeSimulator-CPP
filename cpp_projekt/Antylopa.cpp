#include "Antylopa.h"
#include "Swiat.h"

std::unique_ptr<Organizm> Antylopa::stworzDziecko(const Wspolrzedne& polozenie)
{
    return std::make_unique<Antylopa>(polozenie);
}

void Antylopa::kolizja(Organizm& atakujacy, Swiat& mojSwiat)
{
    bool tenSamGatunek = this->czyTenSamGatunek(atakujacy);
    if (tenSamGatunek)
    {
        auto* partner = dynamic_cast<Antylopa*>(&atakujacy);
        this->rozmnoz(*partner, mojSwiat);
        return;
    }

    bool czyAntylopaPowinnaUciec = (rand() % 2 != 0);
    Wspolrzedne polozenieAtakowanego = this->polozenie;
    auto wolneSasiedniePola = mojSwiat.filtrujWolnePola(mojSwiat.znajdzSasiedniePola(polozenieAtakowanego));

    if (czyAntylopaPowinnaUciec && !wolneSasiedniePola.empty())
    {
        Wspolrzedne nowePole = mojSwiat.losujPole(wolneSasiedniePola);

        this->przesunSie(mojSwiat, nowePole);
        atakujacy.przesunSie(mojSwiat, polozenieAtakowanego);

        std::stringstream ss;
        ss << this->getNazwa() << " uciek³a przed walk¹ z " << atakujacy.getNazwa() << " z pola: "
            << polozenieAtakowanego.x << ", " << polozenieAtakowanego.y << " na pole: "
            << nowePole.x << ", " << nowePole.y;
        mojSwiat.dodajLog(ss.str());

        return;
    }
    Zwierze::kolizja(atakujacy, mojSwiat);
}