#include "Organizm.h"
#include "Swiat.h"

// Ze wzglêdu na const pola w klasie konieczne jest zastosowanie listy inicjalizacyjnej
Organizm::Organizm(Wspolrzedne _polozenie,
    unsigned int _sila,
    unsigned int _inicjatywa,
    char _symbol,
    unsigned int _wiek)
    : inicjatywa(_inicjatywa),
    symbol(_symbol),
    sila(_sila),
    wiek(_wiek), // wiek to zawsze pocz¹tkowo 0
    martwy(false), // na pocz¹tku zawsze ¿yje
    polozenie(_polozenie) {
}

void Organizm::rysowanie(std::ostream& out) const
{
    out << symbol;
}

void Organizm::reakcjaNaSmierc(const Wspolrzedne& poleZabijanego, const std::string& nazwaZabijajacego, Swiat& swiat)
{
    this->setMartwy();
    swiat.wyczyscPole(this->polozenie);
}

void Organizm::zapisz(std::ostream& out) const
{
    out << this->symbol << " " << this->polozenie.x << " " << this->polozenie.y
        << " " << this->sila << " " << this->inicjatywa << " " << this->wiek << "\n";
}