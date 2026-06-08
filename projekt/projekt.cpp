#include "raylib.h" //biblioteka do grafiki
#include <deque>//do przesuwaania aut na pasach
#include <vector>// do listy pasow
#include <iostream>
#include <fstream> // do plikow
#include <string> 
#include <stdexcept> // do wyjatkow
using namespace std;
const int skala = 40;
template <typename T>
void LogujZdarzenie(T komunikat) { //typy generyczne do logowania
	cout<< "[LOG] " << komunikat << endl;
}
class obiekt_w_grze { // klasa abstrakcyjna dla obiektow w grze, interfejs dla obiektow rysowalnych
public:
	int x, y;
	virtual void Draw() = 0; //funkcja wirtualna
	virtual ~obiekt_w_grze() {} // wirtualny destruktor
};
class Player : public obiekt_w_grze { // dziedziczenie po obiekt_w_grze, reprezentuje gracza
public:

	Player(int szerokosc) { x = szerokosc / 2; y = 0; } // ustawienie gracza na gorze i po srodku 
	void Draw() override { //nadpisanie metody w klasie pochodnej, polimorfizm
		DrawCircle(x * skala + skala / 2, y * skala + skala / 2, skala / 3, ORANGE); // rysowanie gracza jako pomaranczowe kolko
	}
};
class MenadzerWynikow {
public:
	static void ZapiszWynik(int pkt) { // metoda statyczna do zapisywania wyniku do pliku
		try { // obsługa wyjątków
			ofstream plik("wynik.txt"); // do zapisu pliku z wynikiem wynik.txt
			if(!plik.is_open()) throw runtime_error("Nie mozna otworzyc pliku do zapisu wyniku.");
			plik << " Najlepszy wynik: " << pkt;
			plik.close();
		}
		catch (const exception& e) {
			cerr << "Blad: " << e.what() << endl; // wypisanie błędu
		}
	}
};
class Lane {
private:
	deque<bool> auta; // przechowuje inf gdzie jest auto (true) a gdzie pusto (false), kolekcja do zarzadzania rucherm
	bool kierunek_prawo;
public:
	Lane(int szerokosc) {
		for (int i = 0; i < szerokosc; i++)
			auta.push_back(false); // wypelnienie pasa pustymi miejscami
		kierunek_prawo = rand() % 2; // losowanie kierunku ruchu aut
	}
	void Move() { // przesuwanie aut
		if (kierunek_prawo) {
			auta.push_front(rand() % 10 == 1); // dodawanie auta z szansa 1 na 10 na poczatek pasa
			auta.pop_back(); // usuwa auto z konca pasa
		}
		else {
			auta.push_back(rand() % 10 == 1); //dodwanie auta z szansa 1 na 10 na koniec pasa
			auta.pop_front(); // usuwa auto z poczatku pasa
		}
	}
	bool SprawdzKolizje(int pozycja) { return auta[pozycja]; } // sprawdza czy na danej pozycji jest auto
	void zmien_strone() { kierunek_prawo = !kierunek_prawo; }// zmiana kierunku jazdy na przeciwny
};
class Game { 
	class Konfiguracja{ // klasa zagnieżdźona wewnątrz klasy Game
	public:
		int minSzerokosc = 10;
		Color kolorUlicy = VIOLET;
	};
private:
	bool wyjscie; // czy gra sie skonczyla
	int liczbapasow;
	int szerokosc;
	int punkty;
	Player* player; // wskaznik na obiekt gracza
	vector<Lane*> map; // kolekcja przechowujaca pasy ruchu
	Konfiguracja ustawienia;
public: // konstruktor
	Game(int w = 20, int h = 10) { // domyslne wymiary mapy 20x10
		liczbapasow = h;
		szerokosc = w;
		punkty = 0;
		wyjscie = false;
		for (int i = 0; i < liczbapasow; i++) // petla z tworzeniem pasow
			map.push_back(new Lane(szerokosc));
		player = new Player(szerokosc); // tworzenie gracza
		LogujZdarzenie("Start nowej sesji gry."); // logowanie zdarzenia
	}
	~Game() { // destruktor do zwalniania pamieci
		delete player;
		for (auto l : map) delete l;
		LogujZdarzenie("Gra zakonczona, pamiec zwolniona."); // logowanie zdarzenia
	}
	void Draw() {
		BeginDrawing();
		ClearBackground(BLACK); // czyszczenie ekranu na czarno 
		for (int i = 0; i < liczbapasow; i++) { // petla po kazdym pasie
			if (i == 0) DrawRectangle(0, i * skala, szerokosc * skala, skala, PINK);
			else if (i == liczbapasow - 1) DrawRectangle(0, i * skala, szerokosc * skala, skala, PINK); // gorny pas na rozowo
			else DrawRectangle(0, i * skala, szerokosc * skala, skala, VIOLET); // ulica na fioletowo
			for (int j = 0; j < szerokosc; j++) { // petla po kazdym polu w pasie
				if (map[i]->SprawdzKolizje(j) && i != 0 && i != liczbapasow - 1) { // jesli na mapie jest auto
					DrawRectangle(j * skala + 2, i * skala + 5, skala - 4, skala - 10, BLUE); // auto jako niebieski prostokat
				}
				player->Draw(); //wywolanie polimofriczne
				DrawText(TextFormat("PUNKTY: %i", punkty), 10, 10, 20, WHITE); // wyswietlanie wyniku w rogu
				if (player->x == j && player->y == i) { // jesli to jest pozycja gracza
					DrawCircle(j * skala + skala / 2, i * skala + skala / 2, skala / 3, ORANGE); // gracz jako pomaranczowe kolko
				}
			}
		}
		DrawText(TextFormat("PUNKTY: %i", punkty), 10, 10, 20, WHITE); // wyswietlanie wyniku w rogu
		if (wyjscie) { // jesli przegrana
			DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.8f));  // przyciemnienie ekranu
			DrawText("GRA PRZEGRANA!", GetScreenWidth() / 2 - 100, GetScreenHeight() / 2 - 20, 40, WHITE); // napis koncowy GRA PRZEGRANA
		}
		EndDrawing(); // renderowanie klatki
	}
	void Input() { // obluga klawiatury (a,d,w,s)
		if (IsKeyPressed(KEY_A) && player->x > 0) player->x--;
		if (IsKeyPressed(KEY_D) && player->x < szerokosc - 1) player->x++;
		if (IsKeyPressed(KEY_W) && player->y > 0) player->y--;
		if (IsKeyPressed(KEY_S) && player->y < liczbapasow - 1) player->y++;
	}
	void Logic() { // logika gry
		for (int i = 1; i < liczbapasow - 1; i++) { // petla po pasach
			if (rand() % 10 == 1) map[i]->Move(); // losowe przesuwanie aut z szansa 1 na 10
			if (map[i]->SprawdzKolizje(player->x) && player->y == i) { //sprawdza czy auto uderzylo w gracza
				wyjscie = true;
				MenadzerWynikow::ZapiszWynik(punkty); // zapisuje wynik do pliku
			}
		}
		if (player->y == liczbapasow - 1) { // jesli gracz dotarl do mety
			punkty++; // nabija punkty
			player->y = 0; // wrzuca gracza na sama gore
			map[rand() % (liczbapasow - 2) + 1]->zmien_strone(); // losowo zmienia kierunek jazdy na jednym z pasow
		}
	}
	bool isFinished() { return wyjscie; } // zwraca czy gra sie skonczyla
	void Run() {
		while (!WindowShouldClose() && !wyjscie) { // dziala dopoki okno jest otwarte i gra sie nie skonczyla && gracz nie uderzy w auto
			Input(); // sprawdz czy gracz nacisnal klawisz
			Logic(); // przesuwa auta i sprawdza kolizje
			Draw(); // rysuje aktualny stan gry
		}
		if (wyjscie) { // jesli gra sie skonczyla z powodu kolizji
			double CZASstart = GetTime(); // pobiera czas rozpoczecia przegranej
			while (GetTime() - CZASstart < 2.0 && !WindowShouldClose()) { // przez 2 sek widzimy napis GRA PRZEGRANA
				Draw(); // ekran z inf o porazce
			}
		}
	}
};
int main() {
	srand(time(NULL));
	const int ekranSzer = 30 * skala;
	const int ekranWys = 5 * skala;
	InitWindow(ekranSzer, ekranWys, "PROJEKT PROGRAMOWANIE JULIA");  // otwieranie okna gry
	SetTargetFPS(60); //ustawienie klatek na sek
	while (!WindowShouldClose()) { // glowna petla gry
		Game moja_gra(30, 5); // tworzenie nowej gry
		moja_gra.Run(); // uruchamia gre
	}
	CloseWindow(); // zamyka okno 
	return 0;
}