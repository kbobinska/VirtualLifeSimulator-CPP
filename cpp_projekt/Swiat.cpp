#include "Swiat.h"
#include <algorithm>
#include <conio.h>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <windows.h>

constexpr auto KLAWISZ_ESCAPE = 27;

Swiat::Swiat(unsigned int szer, unsigned int wys)
	: szerokosc(szer),
	wysokosc(wys),
	koniecGry(false),
	czlowiekZyje(true)
{
	// Seed do losowania
	srand(static_cast<unsigned>(time(nullptr)));

	// Ustawienie rozmiaru planszy
	this->plansza.resize(wysokosc);

	std::vector<Wspolrzedne> pustePola;

	// Ustawienie planszy na nullptr, wype³nienie listy pustych pól
	for (unsigned int i = 0; i < wysokosc; i++)
	{
		this->plansza[i].resize(szerokosc, nullptr);

		for (unsigned int j = 0; j < szerokosc; j++)
		{
			pustePola.push_back({ j, i });
		}
	}

	this->ustawPoczatkowyStanOrganizmow(pustePola);
}

void Swiat::ustawPoczatkowyStanOrganizmow(std::vector<Wspolrzedne>& pustePola)
{
	unsigned int powierzchnia = this->szerokosc * this->wysokosc;

	if (pustePola.empty())
		return;

	std::unique_ptr<Czlowiek> mojCzlowiek = std::make_unique<Czlowiek>(this->losujPole(pustePola));
	this->dodajOrganizm(std::move(mojCzlowiek), false);

	unsigned int standardowaLiczba = (std::max)(MINIMUM, powierzchnia / WSP_INNE);

	// Zwierzêta
	dodajWieleOrganizmow<Owca>((std::max)(MINIMUM, powierzchnia / WSP_OWCA), pustePola);
	dodajWieleOrganizmow<Lis>((std::max)(MINIMUM, powierzchnia / WSP_LIS), pustePola);
	dodajWieleOrganizmow<Wilk>(standardowaLiczba, pustePola);
	dodajWieleOrganizmow<Zolw>(standardowaLiczba, pustePola);
	dodajWieleOrganizmow<Antylopa>(standardowaLiczba, pustePola);

	// Roœliny
	dodajWieleOrganizmow<Trawa>((std::max)(MINIMUM, powierzchnia / WSP_TRAWA), pustePola);
	dodajWieleOrganizmow<Guarana>(standardowaLiczba, pustePola);
	dodajWieleOrganizmow<Mlecz>((std::max)(MINIMUM, powierzchnia / WSP_MLECZ), pustePola);
	dodajWieleOrganizmow<WilczeJagody>((std::max)(MINIMUM, powierzchnia / WSP_JAGODY), pustePola);
	dodajWieleOrganizmow<BarszczSosnowskiego>((std::max)(MINIMUM, powierzchnia / WSP_BARSZCZ), pustePola);
}

void Swiat::sortujOrganizmy()
{
	std::sort(organizmy.begin(), organizmy.end(),
		[](const std::unique_ptr<Organizm>& orgLewa, const std::unique_ptr<Organizm>& orgPrawa)
		{
			if (orgLewa->getInicjatywa() != orgPrawa->getInicjatywa()) // jeœli inicjatywy ró¿ne
				return orgLewa->getInicjatywa() > orgPrawa->getInicjatywa(); // sortowanie po inicjatywie
			return orgLewa->getWiek() > orgPrawa->getWiek(); // w przeciwnym razie sortowanie po wieku
		});
}

void Swiat::przeprowadzGre()
{
	// DODAÆ - wyœwietl pocz¹tkowy stan planszy i komunikat pocz¹tkowy
	std::cout << "Witaj w wirtualnej grze w ¿ycie!" << std::endl;
	std::cout << "[STRZA£KI] - ruch na planszy | [S] - zapisz |  [W] - wczytaj grê z zapisu | [ESC] - wyjœcie" << std::endl;
	Sleep(2500);
	
	while (!this->getKoniecGry())
	{
		this->rysujSwiat();
		this->wyswietlZdarzenia();
		this->wykonajTure();

		// Jeœli cz³owiek zgin¹³, musimy rêcznie zatrzymaæ turê
		if (!this->czyCzlowiekZyje())
		{
			this->zarzadzanieBezCzlowieka();
		}
	}
}

void Swiat::zarzadzanieBezCzlowieka()
{
	bool wykonanoRuch = false;
	std::cout << "--- OBSERWATOR: [SPACJA] - nastêpna tura | [S] - zapisz |  [W] - wczytaj grê z zapisu | [ESC] - wyjœcie ---" << std::endl;
	while (!wykonanoRuch)
	{
		char znak = _getch();
		if (znak == KLAWISZ_ESCAPE) // klawisz wyjœcia z gry
		{
			std::cout << "GRA ZAKOÑCZONA" << std::endl;
			this->zakonczGre();
			wykonanoRuch = true;
		}
		else if (char(znak) == 's' || char(znak) == 'S')
		{
			this->zapiszGre();
		}
		else if (char(znak) == 'w' || char(znak) == 'W')
		{
			this->wczytajGre();
			wykonanoRuch = true;
		}
		else
			wykonanoRuch = true;
	}
}

void Swiat::wykonajTure()
{
	this->dziennikZdarzen.clear();
	this->graWczytanaWTejTurze = false; // reset flagi na start

	// Postd::sortowanie organizmów
	this->sortujOrganizmy();

	// Wykonanie akcji organizmów
	for (size_t i = 0; i < organizmy.size(); ++i) {
		if (!organizmy[i]->getMartwy()) {
			organizmy[i]->akcja(*this);

			// Jeœli w trakcie akcji wczytano grê - od razu przerwaæ
			if (this->graWczytanaWTejTurze) {
				return;
			}
		}
	}

	// Aktualizacja stanu œwiata
	this->zaktualizujStany();
}

Organizm* Swiat::znajdzOrganizm(const Wspolrzedne& wsp) const
{
	if (wsp.y >= wysokosc || wsp.x >= szerokosc) 
	{
		return nullptr;
	}
	return plansza[wsp.y][wsp.x];
}

void Swiat::dodajDoPlanszy(Organizm& org)
{
	Wspolrzedne wsp = org.getPolozenie();
	if (wsp.y < wysokosc && wsp.x < szerokosc)
		plansza[wsp.y][wsp.x] = &org;
}

void Swiat::wyczyscPole(const Wspolrzedne& wsp)
{
	plansza[wsp.y][wsp.x] = nullptr;
}

// Znajduje pola w s¹siedztwie {zasieg - domyœlnie 1} nale¿¹ce do planszy -> do 8 pól
std::vector<Wspolrzedne> Swiat::znajdzSasiedniePola(const Wspolrzedne& pole, const unsigned int& zasieg) const
{
	std::vector<Wspolrzedne> wsp;

	// Ze wzglêdu na mo¿liwoœæ otrzymania liczb ujemnych
	int y = static_cast<int>(pole.y);
	int x = static_cast<int>(pole.x);

	int z = static_cast<int>(zasieg);

	for (int dy = y - z; dy <= y + z; dy += z)
	{
		for (int dx = x - z; dx <= x + z; dx += z)
		{
			if (dy == y && dx == x) // bez œrodkowego pola
				continue;
			if (dy >= 0 && dy < static_cast<int>(wysokosc) && dx >= 0 && dx < static_cast<int>(szerokosc))
			{
				Wspolrzedne mozliwePole = { static_cast<unsigned int>(dx), static_cast<unsigned int>(dy) };
				wsp.push_back(mozliwePole);
			}
		}
	}

	return wsp;
}

// Znajduje wolne pola w liœcie pól
std::vector<Wspolrzedne> Swiat::filtrujWolnePola(const std::vector<Wspolrzedne>& listaPol) const
{
	std::vector<Wspolrzedne> wolnePola;

	for (const auto& pole : listaPol)
	{
		if (znajdzOrganizm(pole) == nullptr)
		{
			wolnePola.push_back(pole);
		}
	}

	return wolnePola;
}

// Modyfikuje listê pól - usuwa wylosowane pole
Wspolrzedne Swiat::losujPole(std::vector<Wspolrzedne>& listaPol) const
{
	// Losowanie indeksu
	unsigned int losowyIndeks = rand() % listaPol.size();

	// Wylosowane pole z pustych pól
	Wspolrzedne wylosowanePole = listaPol[losowyIndeks];

	// Usuñ wylosowane pole z pustych pól poniewa¿ nie jest ju¿ puste
	listaPol.erase(listaPol.begin() + losowyIndeks);

	return wylosowanePole;
}

std::vector<Wspolrzedne> Swiat::znajdzPolaBezSilniejszych(const unsigned int& wartoscSily, const Wspolrzedne& pole) const
{
	auto sasiedniePola = this->znajdzSasiedniePola(pole);

	std::vector<Wspolrzedne> mozliwePola;
	for (auto& pole : sasiedniePola)
	{
		Organizm* kandydat = this->znajdzOrganizm(pole);
		if (kandydat == nullptr || kandydat->getSila() <= wartoscSily)
			mozliwePola.push_back(pole);
	}

	return mozliwePola;
}

// Dodaje organizm do planszy oraz listy organizmów
void Swiat::dodajOrganizm(std::unique_ptr<Organizm> org, bool nowonarodzony)
{
	dodajDoPlanszy(*org);
	if (!nowonarodzony)
	{
		organizmy.push_back(std::move(org));
		return;
	}
	nowonarodzeni.push_back(std::move(org));
}

void Swiat::dodajLog(const std::string& komunikat)
{
	dziennikZdarzen.push_back(komunikat);
}

void Swiat::wyswietlZdarzenia() const
{
	for (std::string zdarzenie : this->dziennikZdarzen)
	{
		std::cout << zdarzenie << std::endl;
	}
}

void Swiat::rysujSwiat() const
{
	system("cls"); // czyszczenie konsoli

	std::cout << "Karolina Bobiñska, s207390\n" << std::endl;

	for (unsigned int i = 0; i < wysokosc; i++)
	{
		for (unsigned int j = 0; j < 2 * szerokosc; j++)
			std::cout << "-";
		std::cout << std::endl;
		std::cout << "|";
		for (unsigned int j = 0; j < szerokosc; j++)
		{
			if (plansza[i][j] == nullptr)
				std::cout << " ";
			else
				plansza[i][j]->rysowanie();
			std::cout << "|";
		}
		std::cout << std::endl;
	}
	for (unsigned int j = 0; j < 2 * szerokosc; j++)
		std::cout << "-";
	std::cout << std::endl;
}

void Swiat::zaktualizujStany()
{
	// Usuniêcie martwych z tablicy organizmy
	auto doUsuniecia = std::remove_if(organizmy.begin(), organizmy.end(),
		[](const std::unique_ptr<Organizm>& org) { return org->getMartwy(); });
	organizmy.erase(doUsuniecia, organizmy.end());

	// Postarzenie organizmów o 1 turê
	for (auto& organizm : organizmy)
	{
		organizm->zwiekszWiek();
	}

	// Usuniêcie martwych z tablicy nowonarodzeni
	doUsuniecia = std::remove_if(nowonarodzeni.begin(), nowonarodzeni.end(),
		[](const std::unique_ptr<Organizm>& org) { return org->getMartwy(); });
	nowonarodzeni.erase(doUsuniecia, nowonarodzeni.end());

	// Przeniesienie nowonarodzonych do organizmów
	for (auto& organizm : nowonarodzeni)
	{
		organizmy.push_back(std::move(organizm));
	}
	nowonarodzeni.clear();
}

void Swiat::zapiszGre() const
{
	// Otwórz plik
	std::ofstream mojPlik("save.txt");

	if (!mojPlik.is_open()) {
		std::cout << "B£¥D: Nie mo¿na otworzyæ pliku do zapisu." << std::endl;
		return;
	}

	// Zapisz do pliku
	mojPlik << "SWIAT " << this->szerokosc << " " << this->wysokosc << "\n";

	for (auto& org : this->organizmy)
	{
		if (!org->getMartwy()) 
			org->zapisz(mojPlik);
	}

	if (mojPlik.fail()) 
	{
		std::cout << "B£¥D: Wyst¹pi³ b³¹d podczas zapisywania danych do pliku." << std::endl;
	}
	else 
	{
		std::cout << "Zapisano grê do pliku save.txt" << std::endl;
	}

	// Zamknij plik
	mojPlik.close();
}

void Swiat::wczytajGre()
{
	// Otwórz plik
	std::ifstream mojPlik("save.txt");
	
	if (!mojPlik) {
		this->dodajLog("B£¥D: Nie znaleziono pliku save.txt!");
		return;
	}

	// Wczytaj dane z pliku
	std::string linia;
	if (!std::getline(mojPlik, linia)) 
		return;

	// std::getline zawiera np. SWIAT 10 10
	std::stringstream ss(linia);
	std::string identyfikator;
	unsigned int _szerokosc, _wysokosc;

	if (!(ss >> identyfikator >> _szerokosc >> _wysokosc) || identyfikator != "SWIAT")
	{
		this->dodajLog("B£¥D: Niepoprawny format nag³ówka pliku.");
		return;
	}

	this->szerokosc = _szerokosc;
	this->wysokosc = _wysokosc;

	this->resetujSwiat(_szerokosc, _wysokosc);

	while (std::getline(mojPlik, linia))
	{
		if (linia.empty()) 
			continue;

		try
		{
			stworzWczytywanyOrganizm(linia);
		}
		catch (const std::exception& e)
		{
			std::stringstream ss;
			ss << "Pominiêto wczytywanie niepoprawnego organizmu (" << e.what() << "): " << linia;
			this->dodajLog(ss.str());
		}
	}

	mojPlik.close();

	this->graWczytanaWTejTurze = true;
	this->dodajLog("Gra zosta³a wczytana pomyœlnie");
}

void Swiat::resetujSwiat(unsigned int nowaSzer, unsigned int nowaWys)
{
	this->organizmy.clear();
	this->nowonarodzeni.clear();
	this->dziennikZdarzen.clear();

	this->szerokosc = nowaSzer;
	this->wysokosc = nowaWys;

	this->plansza.assign(wysokosc, std::vector<Organizm*>(szerokosc, nullptr));

	this->koniecGry = false;
	this->czlowiekZyje = false; // jeœli podczas wczytywania bêdzie cz³owiek -> true
}

void Swiat::stworzWczytywanyOrganizm(const std::string& linia)
{
	std::stringstream ss(linia);
	// symbol x y si³a inicjatywa wiek + C - czasTrwaniaUmiejetnosci czasCoolDown
	char symbol;
	unsigned int x, y, sila, inicjatywa, wiek;

	// Wspólny blok danych
	if (!(ss >> symbol >> x >> y >> sila >> inicjatywa >> wiek)) 
	{
		throw std::runtime_error("B³¹d formatu danych podstawowych.");
	}

	Wspolrzedne wsp = { x, y };

	switch (symbol)
	{
	case 'C':
	{
		// C - dodatkowo czasTrwaniaUmiejetnosci i czasCoolDown
		unsigned int czasTrwaniaUm, czasCoolDown;
		if (!(ss >> czasTrwaniaUm >> czasCoolDown)) 
		{
			throw std::runtime_error("B³¹d parametrów specjalnych Cz³owieka.");
		}
		if (czasTrwaniaUm > 0)
			czasTrwaniaUm++;
		else if (czasCoolDown > 0)
			czasCoolDown++;
		auto mojC = std::make_unique<Czlowiek>(wsp, sila, inicjatywa, wiek, czasTrwaniaUm, czasCoolDown);
		this->dodajOrganizm(std::move(mojC), false);
		this->czlowiekZyje = true;
		break;
	}
	case 'A': this->dodajOrganizm(std::make_unique<Antylopa>(wsp, sila, inicjatywa, wiek), false); break;
	case 'W': this->dodajOrganizm(std::make_unique<Wilk>(wsp, sila, inicjatywa, wiek), false); break;
	case 'O': this->dodajOrganizm(std::make_unique<Owca>(wsp, sila, inicjatywa, wiek), false); break;
	case 'L': this->dodajOrganizm(std::make_unique<Lis>(wsp, sila, inicjatywa, wiek), false); break;
	case 'Z': this->dodajOrganizm(std::make_unique<Zolw>(wsp, sila, inicjatywa, wiek), false); break;
	case 'T': this->dodajOrganizm(std::make_unique<Trawa>(wsp, sila, inicjatywa, wiek), false); break;
	case 'M': this->dodajOrganizm(std::make_unique<Mlecz>(wsp, sila, inicjatywa, wiek), false); break;
	case 'G': this->dodajOrganizm(std::make_unique<Guarana>(wsp, sila, inicjatywa, wiek), false); break;
	case 'J': this->dodajOrganizm(std::make_unique<WilczeJagody>(wsp, sila, inicjatywa, wiek), false); break;
	case 'B': this->dodajOrganizm(std::make_unique<BarszczSosnowskiego>(wsp, sila, inicjatywa, wiek), false); break;
	default:
		throw std::runtime_error("Nieznany symbol organizmu.");
	}
}