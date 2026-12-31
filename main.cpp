
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <limits>
#include <algorithm>
#include <stdexcept>

using namespace std;

// Struktura reprezentująca pojedynczego gracza
struct Gracz {
    string imie;
    int punkty;
};

// Stałe ułatwiające ewentualną modyfikację na obronie
const int MIN_GRACZY = 1;
const int MAX_GRACZY = 3;
const int MIN_RUND = 1;
const int MAX_RUND = 10;

// --- FUNKCJE POMOCNICZE I WALIDACJA ---

// Usuwa spacje i inne białe znaki z początku oraz końca napisu
string przytnijSpacje(const string& tekst) {
    size_t start = 0;
    while (start < tekst.length() && isspace(static_cast<unsigned char>(tekst[start]))) {
        start++;
    }
    size_t koniec = tekst.length();
    while (koniec > start && isspace(static_cast<unsigned char>(tekst[koniec - 1]))) {
        koniec--;
    }
    return tekst.substr(start, koniec - start);
}

// Bezpieczne wczytywanie liczby całkowitej z określonego przedziału (bez śmieci na końcu)
int wczytajLiczbe(const string& komunikat, int minVal, int maxVal) {
    string wejscie;
    while (true) {
        cout << komunikat;
        if (!getline(cin, wejscie) || wejscie.empty()) {
            cout << "  [!] Blad: wejscie nie moze byc puste.\n";
            continue;
        }

        // Sprawdzamy, czy każdy znak w napisie jest cyfrą
        bool sameCyfry = true;
        for (size_t i = 0; i < wejscie.length(); i++) {
            if (!isdigit(static_cast<unsigned char>(wejscie[i]))) {
                sameCyfry = false;
                break;
            }
        }

        if (!sameCyfry) {
            cout << "  [!] Blad: wpisz wylacznie liczbe calkowita bez liter i spacji.\n";
            continue;
        }

        try {
            int wartosc = stoi(wejscie);
            if (wartosc >= minVal && wartosc <= maxVal) {
                return wartosc;
            }
        } catch (const out_of_range&) {
            // Obsługa sytuacji, gdy ktoś wpisze np. 99999999999999999999
        }

        cout << "  [!] Blad: podaj liczbe z zakresu [" << minVal << "-" << maxVal << "].\n";
    }
}

// Zamiana całego napisu na wielkie litery (ułatwia porównywanie)
string naWielkieLitery(string tekst) {
    for (size_t i = 0; i < tekst.length(); i++) {
        tekst[i] = toupper(static_cast<unsigned char>(tekst[i]));
    }
    return tekst;
}

// Wczytywanie pojedynczej, nieużytej jeszcze litery
char wczytajLitere(const vector<char>& uzyteLitery) {
    string wejscie;
    while (true) {
        cout << "  > Podaj litere: ";
        getline(cin, wejscie);

        // Sprawdzamy, czy wpisano dokładnie 1 znak i czy jest to litera alfabetu
        if (wejscie.length() != 1 || !isalpha(static_cast<unsigned char>(wejscie[0]))) {
            cout << "  [!] Podaj dokladnie jedna litere (A-Z).\n";
            continue;
        }

        char litera = toupper(static_cast<unsigned char>(wejscie[0]));

        // Sprawdzamy, czy litera nie była już podana w tej rundzie
        bool juzUzyta = false;
        for (size_t i = 0; i < uzyteLitery.size(); i++) {
            if (uzyteLitery[i] == litera) {
                juzUzyta = true;
                break;
            }
        }

        if (juzUzyta) {
            cout << "  [!] Litera '" << litera << "' byla juz wykorzystana. Wybierz inna.\n";
            continue;
        }

        return litera;
    }
}

// --- LOGIKA BAZY HASEŁ I KOŁA ---

// Inicjalizacja bazy kategorii i haseł (bez polskich znaków dla pełnej zgodności konsoli)
map<string, vector<string>> utworzBazeHasel() {
    map<string, vector<string>> baza;

    baza["INFORMATYKA"] = {
        "JEZYK PROGRAMOWANIA",
        "SYSTEM OPERACYJNY",
        "KARTA GRAFICZNA",
        "BAZA DANYCH",
        "ALGORYTM SORTOWANIA",
        "PAMIEC OPERACYJNA"
    };

    baza["SPORT"] = {
        "LIGA MISTRZOW",
        "RZUT KARNY",
        "SKOKI NARCIARSKIE",
        "IGRZYSKA OLIMPIJSKIE",
        "PIERWSZA LIGA",
        "MARATON WARSZAWSKI"
    };

    baza["FILM I KINO"] = {
        "GWIEZDNE WOJNY",
        "WLADCA PIERSCIENI",
        "OJCIEC CHRZESTNY",
        "SKAZANI NA SHAWSHANK",
        "EFEKT MOTYLA",
        "ZIELONA MILA"
    };

    baza["GEOGRAFIA"] = {
        "MORZE BALTYCKIE",
        "KORONA GOR POLSKI",
        "PUSTYNIA SAHARA",
        "WIELKI KANION",
        "NIZINA MAZOWIECKA"
    };

    return baza;
}

// Losuje kategorię i hasło z puli nieużytych jeszcze haseł (bez ryzyka nieskończonej pętli)
pair<string, string> wylosujUnikalneHaslo(const map<string, vector<string>>& baza, vector<string>& uzyteHasla) {
    vector<pair<string, string>> dostepneHasla;

    for (const auto& para : baza) {
        string kategoria = para.first;
        for (const string& haslo : para.second) {
            if (find(uzyteHasla.begin(), uzyteHasla.end(), haslo) == uzyteHasla.end()) {
                dostepneHasla.push_back(make_pair(kategoria, haslo));
            }
        }
    }

    // Zabezpieczenie na wypadek wyczerpania całej bazy
    if (dostepneHasla.empty()) {
        return make_pair("", "");
    }

    int indeks = rand() % dostepneHasla.size();
    uzyteHasla.push_back(dostepneHasla[indeks].second);
    return dostepneHasla[indeks];
}

// Losuje pole na kole: liczby dodatnie = punkty, -1 = STOP, -2 = BANKRUT
int zakrecKolem() {
    vector<int> polaKola = {
        100, 200, 300, 400, 500, 600, 800, 1000,
        -1, // STOP
        -2  // BANKRUT
    };
    int indeks = rand() % polaKola.size();
    return polaKola[indeks];
}

// Tworzy zakrytą wersję hasła (np. "LIGA" -> "____", spacje zostają widoczne)
string zamaskujHaslo(const string& haslo) {
    string zakryte = "";
    for (size_t i = 0; i < haslo.length(); i++) {
        if (haslo[i] == ' ') {
            zakryte += ' ';
        } else {
            zakryte += '_';
        }
    }
    return zakryte;
}

// Odkrywa podaną literę w haśle i zwraca liczbę jej wystąpień
int odkryjLitere(const string& oryginalneHaslo, string& zakryteHaslo, char litera) {
    int trafienia = 0;
    for (size_t i = 0; i < oryginalneHaslo.length(); i++) {
        if (oryginalneHaslo[i] == litera) {
            zakryteHaslo[i] = litera;
            trafienia++;
        }
    }
    return trafienia;
}

// --- INTERFEJS UŻYTKOWNIKA ---

void wyswietlBanerPowitalny() {
    cout << "+------------------------------------------------+\n";
    cout << "|            K O L O   F O R T U N Y             |\n";
    cout << "|         Konsolowa gra slowna w C++             |\n";
    cout << "+------------------------------------------------+\n\n";
}

void wyswietlStanRundy(int runda, int wszystkieRundy, const string& kategoria,
                       const string& zakryteHaslo, const vector<char>& uzyteLitery,
                       const vector<Gracz>& gracze, int indeksAktualnegoGracza) {
    cout << "\n+------------------------------------------------+\n";
    cout << "  RUNDA " << runda << " z " << wszystkieRundy << "  |  Kategoria: " << kategoria << "\n";
    cout << "+------------------------------------------------+\n";

    // Wyświetlanie hasła z odstępami między znakami dla czytelności
    cout << "\n  HASLO:   ";
    for (size_t i = 0; i < zakryteHaslo.length(); i++) {
        if (zakryteHaslo[i] == ' ') {
            cout << "   "; // szerszy odstęp między słowami
        } else {
            cout << zakryteHaslo[i] << " ";
        }
    }
    cout << "\n\n";

    // Wykorzystane litery w bieżącej rundzie
    cout << "  Uzyte litery: ";
    if (uzyteLitery.empty()) {
        cout << "(brak)";
    } else {
        for (size_t i = 0; i < uzyteLitery.size(); i++) {
            cout << uzyteLitery[i] << " ";
        }
    }
    cout << "\n";

    // Tabela wyników ze strzałką wskazującą aktywnego gracza
    cout << "+------------------------------------------------+\n";
    cout << "  TABELA WYNIKOW:\n";
    for (size_t i = 0; i < gracze.size(); i++) {
        if (static_cast<int>(i) == indeksAktualnegoGracza) {
            cout << "  -> " << gracze[i].imie << ": " << gracze[i].punkty << " pkt\n";
        } else {
            cout << "     " << gracze[i].imie << ": " << gracze[i].punkty << " pkt\n";
        }
    }
    cout << "+------------------------------------------------+\n";
}

void wyswietlPodsumowanieGry(const vector<Gracz>& gracze, int rozegraneRundy) {
    cout << "\n+------------------------------------------------+\n";
    cout << "|               K O N I E C   G R Y              |\n";
    cout << "+------------------------------------------------+\n";
    cout << "  Rozegrane rundy: " << rozegraneRundy << "\n\n";
    cout << "  WYNIKI KONCOWE:\n";

    int maxPunkty = -1;
    for (size_t i = 0; i < gracze.size(); i++) {
        cout << "   * " << gracze[i].imie << " : " << gracze[i].punkty << " pkt\n";
        if (gracze[i].punkty > maxPunkty) {
            maxPunkty = gracze[i].punkty;
        }
    }

    // Obsługa pojedynczego zwycięzcy lub remisu
    cout << "\n  ZWYCIEZCA: ";
    bool pierwszy = true;
    for (size_t i = 0; i < gracze.size(); i++) {
        if (gracze[i].punkty == maxPunkty) {
            if (!pierwszy) cout << ", ";
            cout << gracze[i].imie << " (" << maxPunkty << " pkt)";
            pierwszy = false;
        }
    }
    cout << "\n+------------------------------------------------+\n";
}

// --- KONFIGURACJA I PRZEBIEG RUNDY ---

vector<Gracz> konfigurujGraczy() {
    int liczbaGraczy = wczytajLiczbe("Podaj liczbe graczy [1-3]: ", MIN_GRACZY, MAX_GRACZY);
    vector<Gracz> gracze;

    for (int i = 0; i < liczbaGraczy; i++) {
        string imie;
        while (true) {
            cout << "Podaj imie gracza " << (i + 1) << ": ";
            getline(cin, imie);

            bool maZnak = false;
            for (size_t j = 0; j < imie.length(); j++) {
                if (!isspace(static_cast<unsigned char>(imie[j]))) {
                    maZnak = true;
                    break;
                }
            }

            if (maZnak) {
                imie = przytnijSpacje(imie);
                break;
            }
            cout << "  [!] Imie nie moze byc puste ani skladac sie z samych spacji.\n";
        }
        Gracz nowyGracz;
        nowyGracz.imie = imie;
        nowyGracz.punkty = 0;
        gracze.push_back(nowyGracz);
    }
    return gracze;
}

// Zwraca false, jeśli użytkownik przerwał całą grę lub zabrakło haseł
bool rozegrajRunde(int numerRundy, int liczbaRund, const map<string, vector<string>>& baza,
                   vector<string>& uzyteHasla, vector<Gracz>& gracze, int& aktualnyGracz) {
    pair<string, string> wylosowane = wylosujUnikalneHaslo(baza, uzyteHasla);
    string kategoria = wylosowane.first;
    string haslo = wylosowane.second;

    if (haslo.empty()) {
        cout << "\n  [!] Wyczerpano wszystkie hasla w bazie! Koniec gry.\n";
        return false;
    }

    string zakryteHaslo = zamaskujHaslo(haslo);
    vector<char> uzyteLitery;

    // Zapamiętujemy punkty z początku rundy, aby BANKRUT zerował tylko dorobek z tej rundy
    vector<int> punktyNaStartRundy(gracze.size());
    for (size_t i = 0; i < gracze.size(); i++) {
        punktyNaStartRundy[i] = gracze[i].punkty;
    }

    bool rundaTrwa = true;

    while (rundaTrwa) {
        wyswietlStanRundy(numerRundy, liczbaRund, kategoria, zakryteHaslo,
                          uzyteLitery, gracze, aktualnyGracz);

        cout << "  Tura gracza: [" << gracze[aktualnyGracz].imie << "]\n";
        cout << "  1. Zakrec kolem\n";
        cout << "  2. Odgadnij cale haslo\n";
        cout << "  3. Zakoncz gre\n";

        int wybor = wczytajLiczbe("  > Wybierz akcje [1-3]: ", 1, 3);

        if (wybor == 1) {
            cout << "\n  Kolo sie kreci...\n";
            int wynikKola = zakrecKolem();

            if (wynikKola == -1) {
                cout << "  >>> Wylosowano: STOP! Tracisz kolejke.\n";
                aktualnyGracz = (aktualnyGracz + 1) % gracze.size();
            } else if (wynikKola == -2) {
                cout << "  >>> Wylosowano: BANKRUT! Tracisz punkty zdobyte w tej rundzie i kolejke.\n";
                gracze[aktualnyGracz].punkty = punktyNaStartRundy[aktualnyGracz];
                aktualnyGracz = (aktualnyGracz + 1) % gracze.size();
            } else {
                cout << "  >>> Wylosowano: " << wynikKola << " punktow!\n";
                char litera = wczytajLitere(uzyteLitery);
                uzyteLitery.push_back(litera);

                int trafienia = odkryjLitere(haslo, zakryteHaslo, litera);

                if (trafienia > 0) {
                    int zdobyte = trafienia * wynikKola;
                    gracze[aktualnyGracz].punkty += zdobyte;
                    cout << "  [+] Brawo! Litera '" << litera << "' wystepuje " << trafienia
                         << " raz(y). Zdobywasz " << zdobyte << " pkt!\n";

                    // Sprawdzenie, czy odkryto wszystkie litery hasła
                    if (zakryteHaslo == haslo) {
                        cout << "\n  *** WSZYSTKIE LITERY ODKRYTE! HASLO: " << haslo << " ***\n";
                        rundaTrwa = false;
                    }
                } else {
                    cout << "  [-] Niestety, litery '" << litera << "' nie ma w hasle. Koniec kolejki.\n";
                    aktualnyGracz = (aktualnyGracz + 1) % gracze.size();
                }
            }
        } else if (wybor == 2) {
            cout << "  > Podaj cale haslo: ";
            string proba;
            getline(cin, proba);

            if (naWielkieLitery(przytnijSpacje(proba)) == haslo) {
                cout << "\n  *** GRATULACJE! Odgadnieto haslo: " << haslo << " ***\n";
                rundaTrwa = false;
            } else {
                cout << "  [-] Bledne haslo! Tracisz kolejke.\n";
                aktualnyGracz = (aktualnyGracz + 1) % gracze.size();
            }
        } else if (wybor == 3) {
            cout << "\n  Przerwano gre na zyczenie gracza.\n";
            return false;
        }
    }

    return true;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    wyswietlBanerPowitalny();

    vector<Gracz> gracze = konfigurujGraczy();
    int liczbaRund = wczytajLiczbe("Podaj liczbe rund [1-10]: ", MIN_RUND, MAX_RUND);

    map<string, vector<string>> bazaHasel = utworzBazeHasel();
    vector<string> uzyteHasla;

    int aktualnyGracz = 0;
    int rozegraneRundy = 0;

    for (int runda = 1; runda <= liczbaRund; runda++) {
        bool kontynuowac = rozegrajRunde(runda, liczbaRund, bazaHasel, uzyteHasla, gracze, aktualnyGracz);
        if (!kontynuowac) {
            break;
        }
        rozegraneRundy++;

        // Jeśli zostały jeszcze rundy, zapytaj czy grać dalej (wybór 1 lub 2)
        if (runda < liczbaRund) {
            cout << "\n  Czy chcesz rozpoczac kolejna runde?\n";
            cout << "  1. Tak, rozpocznij kolejna runde\n";
            cout << "  2. Nie, zakoncz gre\n";
            int decyzja = wczytajLiczbe("  > Wybierz akcje [1-2]: ", 1, 2);
            if (decyzja == 2) {
                cout << "\n  Zakonczono gre po " << rozegraneRundy << " rundzie/rundach.\n";
                break;
            }
        }
    }

    wyswietlPodsumowanieGry(gracze, rozegraneRundy);

    return 0;
}