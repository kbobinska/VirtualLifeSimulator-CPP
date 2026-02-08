#include <iostream>
#include <windows.h>
#include <limits>

#include "Swiat.h"


int main()
{
    // Do poprawnego wyświetlania polskich znaków konsoli
    SetConsoleOutputCP(1250);

    unsigned int szerokosc, wysokosc;
    while (true)
    {
        std::cout << "Podaj (po spacji) wymiary swiata (NxM): ";
        if (!(std::cin >> szerokosc >> wysokosc))
        {
            std::cout << "Nieprawidłowe dane. Podaj (po spacji) dwie liczby całkowite: ";
            std::cin.clear(); // reset flagi błędu std::cin
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            continue;
        }

        if (szerokosc * wysokosc < Swiat::MINIMALNA_POWIERZCHNIA)
        {
            std::cout << "Plansza jest zbyt mała, aby pomieścić podstawową populację. Minimalna powierzchnia: "
                << Swiat::MINIMALNA_POWIERZCHNIA << std::endl;
            continue;
        }
        break;
    }

    Swiat mojSwiat(szerokosc, wysokosc);
    mojSwiat.przeprowadzGre();

    return 0;
}