#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <fstream>
#include <ctime>

using namespace std;

const int SIRINA = 60;
const int TLO_Y = 14;
const int DINO_X = 8;

// Struktura za prepreke i bonuse
struct Objekt {
    int x;
    int y;
    int sirina;
    int visina;
    int tip; // 0 = mali kaktus, 1 = veliki kaktus, 2 = ptica (u zraku), 3 = štit
};

int dinoY;
int brzinaSkoka;
bool uSkoku;
bool sagnut;
int trajanjeSaginjanja;
bool imaStit;

vector<Objekt> objekti;
int razmakDoSljedeceg;

int bodovi;
int rekord;
int brzinaIgre;
bool nocniNacin;
bool krajIgre;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void UcitajRekord() {
    ifstream datoteka("highscore.txt");
    if (datoteka.is_open()) {
        datoteka >> rekord;
        datoteka.close();
    }
    else {
        rekord = 0;
    }
}

void SpremiRekord() {
    if (bodovi > rekord) {
        rekord = bodovi;
        ofstream datoteka("highscore.txt");
        if (datoteka.is_open()) {
            datoteka << rekord;
            datoteka.close();
        }
    }
}

void PostaviBoju(int boja) {
    SetConsoleTextAttribute(hConsole, boja);
}

void Postavke() {
    dinoY = TLO_Y;
    brzinaSkoka = 0;
    uSkoku = false;
    sagnut = false;
    trajanjeSaginjanja = 0;
    imaStit = false;

    objekti.clear();
    razmakDoSljedeceg = 15;

    bodovi = 0;
    brzinaIgre = 45;
    nocniNacin = false;
    krajIgre = false;

    UcitajRekord();
    srand(time(0));
    system("cls");
}

void StvoriObjekt() {
    Objekt novi;
    novi.x = SIRINA - 2;
    int nasumicno = rand() % 100;

    if (nasumicno < 35) {
        // Mali kaktus (1x2)
        novi.tip = 0; novi.y = TLO_Y - 1; novi.sirina = 1; novi.visina = 2;
    }
    else if (nasumicno < 65) {
        // Veliki dvostruki kaktus (2x2)
        novi.tip = 1; novi.y = TLO_Y - 1; novi.sirina = 2; novi.visina = 2;
    }
    else if (nasumicno < 90) {
        // Pterodaktil u zraku (visina taman da udari uspravnog dinosaura!)
        novi.tip = 2; novi.y = TLO_Y - 1; novi.sirina = 2; novi.visina = 1;
    }
    else {
        // Power-up: Štit (lebdi malo iznad tla)
        novi.tip = 3; novi.y = TLO_Y - 3; novi.sirina = 1; novi.visina = 1;
    }

    objekti.push_back(novi);
    razmakDoSljedeceg = 18 + (rand() % 18); // Nasumi?an razmak do idu?e prepreke
}

void Crtanje() {
    SetConsoleCursorPosition(hConsole, { 0, 0 });

    // Boja zaglavlja
    PostaviBoju(nocniNacin ? 11 : 14);
    cout << "BODOVI: " << bodovi << "  |  REKORD: " << rekord;
    cout << "  |  STIT: " << (imaStit ? "[AKTIVAN]" : "[NEMA]   ") << endl;
    cout << "Kontrole: [W / SPACE] Skok  |  [S] Saginjanje  |  [X] Izlaz" << endl;

    // Odre?ivanje visine dinosaura (1 red ako je sagnut, 2 reda ako stoji)
    int dinoVisina = sagnut ? 1 : 2;
    int dinoGornjiY = sagnut ? TLO_Y : dinoY - 1;

    for (int y = 0; y <= TLO_Y + 1; y++) {
        for (int x = 0; x < SIRINA; x++) {
            // 1. Crtanje tla
            if (y == TLO_Y + 1) {
                PostaviBoju(nocniNacin ? 8 : 6);
                cout << ((x + bodovi) % 4 == 0 ? "^" : "=");
                continue;
            }

            // 2. Crtanje dinosaura
            if (x == DINO_X && y >= dinoGornjiY && y < dinoGornjiY + dinoVisina) {
                PostaviBoju(imaStit ? 11 : 10); // Plavi ako ima štit, ina?e zeleni
                if (sagnut) {
                    cout << ">"; // Sagnuti dinosaur
                }
                else {
                    cout << (y == dinoGornjiY ? "R" : "|"); // Glava i tijelo
                }
                continue;
            }

            // 3. Crtanje prepreka i bonusa
            bool nacrtano = false;
            for (const auto& obj : objekti) {
                if (x >= obj.x && x < obj.x + obj.sirina &&
                    y >= obj.y && y < obj.y + obj.visina) {

                    if (obj.tip == 0 || obj.tip == 1) {
                        PostaviBoju(12); // Crveni kaktus
                        cout << "#";
                    }
                    else if (obj.tip == 2) {
                        PostaviBoju(13); // Ljubi?asta ptica (animacija krila)
                        cout << ((bodovi % 2 == 0) ? "W" : "M");
                    }
                    else if (obj.tip == 3) {
                        PostaviBoju(9);  // Plavi štit
                        cout << "@";
                    }
                    nacrtano = true;
                    break;
                }
            }

            if (!nacrtano) {
                // Zvijezde na nebu u no?nom na?inu
                if (nocniNacin && y < 5 && (x * 7 + y * 13) % 47 == 0) {
                    PostaviBoju(15);
                    cout << ".";
                }
                else {
                    cout << " ";
                }
            }
        }
        cout << endl;
    }
    PostaviBoju(7); // Vrati standardnu boju
}

void Unos() {
    if (_kbhit()) {
        char tipka = _getch();
        // Skok
        if ((tipka == ' ' || tipka == 'w' || tipka == 'W') && !uSkoku) {
            uSkoku = true;
            sagnut = false;
            brzinaSkoka = -4;
        }
        // Saginjanje (ako je u zraku, ubrzava pad prema dolje!)
        else if (tipka == 's' || tipka == 'S') {
            if (uSkoku) {
                brzinaSkoka = 3; // Brzi pad (fast-fall)
            }
            else {
                sagnut = true;
                trajanjeSaginjanja = 10; // Ostaje sagnut 10 okvira (frameova)
            }
        }
        else if (tipka == 'x' || tipka == 'X') {
            krajIgre = true;
        }
    }
}

void Logika() {
    // 1. Fizika skoka
    if (uSkoku) {
        dinoY += brzinaSkoka;
        brzinaSkoka++;
        if (dinoY >= TLO_Y) {
            dinoY = TLO_Y;
            uSkoku = false;
            brzinaSkoka = 0;
        }
    }

    // 2. Trajanje saginjanja
    if (sagnut) {
        trajanjeSaginjanja--;
        if (trajanjeSaginjanja <= 0) {
            sagnut = false;
        }
    }

    // 3. Generiranje novih objekata
    razmakDoSljedeceg--;
    if (razmakDoSljedeceg <= 0) {
        StvoriObjekt();
    }

    // 4. Pomicanje objekata i provjera sudara
    int dinoGornjiY = sagnut ? TLO_Y : dinoY - 1;
    int dinoDonjiY = TLO_Y - (TLO_Y - dinoY);

    for (int i = 0; i < objekti.size(); i++) {
        objekti[i].x--;

        // Provjera preklapanja (AABB sudar)
        bool sudarX = (DINO_X >= objekti[i].x && DINO_X < objekti[i].x + objekti[i].sirina);
        bool sudarY = (dinoDonjiY >= objekti[i].y && dinoGornjiY < objekti[i].y + objekti[i].visina);

        if (sudarX && sudarY) {
            if (objekti[i].tip == 3) {
                // Pokupio štit!
                imaStit = true;
                bodovi += 25;
                objekti.erase(objekti.begin() + i);
                i--;
                continue;
            }
            else {
                // Udario u prepreku
                if (imaStit) {
                    imaStit = false; // Štit spašava život i uništava prepreku
                    objekti.erase(objekti.begin() + i);
                    i--;
                    continue;
                }
                else {
                    krajIgre = true;
                }
            }
        }

        // Brisanje objekata koji su izašli s ekrana
        if (objekti[i].x + objekti[i].sirina < 0) {
            objekti.erase(objekti.begin() + i);
            i--;
        }
    }

    // 5. Bodovanje, ubrzanje i ciklus dan/no?
    bodovi++;
    if (bodovi % 150 == 0 && brzinaIgre > 18) {
        brzinaIgre -= 2;
    }
    if (bodovi % 300 == 0) {
        nocniNacin = !nocniNacin; // Svakih 300 bodova mijenja dan i no?
    }
}

int main() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    char ponovno;
    do {
        Postavke();
        while (!krajIgre) {
            Crtanje();
            Unos();
            Logika();
            Sleep(brzinaIgre);
        }

        SpremiRekord();
        PostaviBoju(12);
        cout << "\n==========================================" << endl;
        cout << "   GAME OVER! Konacni bodovi: " << bodovi << endl;
        cout << "   Najbolji rezultat (Rekord): " << rekord << endl;
        cout << "==========================================" << endl;
        PostaviBoju(7);
        cout << "Zelis li igrati ponovno? (d/n): ";
        cin >> ponovno;
    } while (ponovno == 'd' || ponovno == 'D');

    return 0;
}


