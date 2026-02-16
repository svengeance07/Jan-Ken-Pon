#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>
using namespace std;

struct janKenPon {
	char p1, p2;
	bool playerWon;
};

struct player {
	int id;
	string name;
	int score;
};

static int nextPlayerId = 1;

void createUserWithId(player& p) {
	cout << "Bienvenido al apartado de creacion de usuario" << endl;
	cout << "Ingresa tu nombre: ";
	cin >> p.name;
	p.score = 0;
}

void addPlayer(vector<player>& players) {
	player p;
	p.id = nextPlayerId++;
	createUserWithId(p);
	players.push_back(p);
	cout << "Usuario registrado con id: " << p.id << " y nombre: " << p.name << endl;
}

void listPlayers(const vector<player>& players) {
	if (players.empty()) {
		cout << "No hay jugadores registrados." << endl;
		return;
	}
	cout << "Jugadores registrados:" << endl;
	for (const auto& p : players) {
		cout << "  id: " << p.id << "  nombre: " << p.name << "  score: " << p.score << endl;
	}
}

player* findPlayerById(vector<player>& players, int id) {
	for (auto& p : players) {
		if (p.id == id) return &p;
	}
	return nullptr;
}

int menu() {
	int opc;
	cout << "Bienvenido al juego de Jan Ken Pon" << endl;
	cout << "1. Jugar" << endl;
	cout << "2. Salir" << endl;
	cout << "Selecciona una opcion: ";
	cin >> opc;
	while(opc < 1 || opc > 2){
		system("cls");
		cout << "Opción inválida, por favor selecciona una opcion valida" << endl;
		cout << "1. Jugar" << endl;
		cout << "2. Salir" << endl;
		cout << "Selecciona una opcion: ";
		cin >> opc;
	}
	return opc;
}

int secondMenu() {
	int opc;
	cout << "JAN-KEN-PON!!!" << endl;
	cout << "1. Registrar un nuevo jugador" << endl;
	cout << "2. Elegir un jugador registrado" << endl;
	cout << "Selecciona una opcion: ";
	cin >> opc;
	while (opc < 1 || opc > 2) {
		cout << endl << "Opcion invalida, por favor selecciona una opcion (1 o 2): ";
		cin >> opc;
	}
	return opc;
}

void machinePlay(janKenPon& game) {
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dis(1, 3);
	switch (dis(gen)) {
		case 1:
			game.p2 = 'R';
			break;
		case 2:
			game.p2 = 'P';
			break;
		case 3:
			game.p2 = 'S';
			break;
	}
}

bool decideWinner(janKenPon& game) {
	if (game.p1 == game.p2) {
		cout << "Empate! Ambos eligieron " << game.p1 << endl;
		return false;
	}
	if ((game.p1 == 'R' && game.p2 == 'S') ||
		(game.p1 == 'P' && game.p2 == 'R') ||
		(game.p1 == 'S' && game.p2 == 'P')) {
		cout << "Ganaste! Elegiste " << game.p1 << " y la maquina eligio " << game.p2 << endl;
		return true;
	}
	cout << "Perdiste. Elegiste " << game.p1 << " y la maquina eligio " << game.p2 << endl;
	return false;
}

char getPlayerMove() {
	char move;
	cout << "Selecciona tu movimiento (R para Piedra, P para Papel, S para Tijeras) [acepta mayúsculas y minúsculas]: ";
	cin >> move;
	move = static_cast<char>(toupper(static_cast<unsigned char>(move)));
	while (move != 'R' && move != 'P' && move != 'S') {
		cout << endl << "Movimiento inválido. Por favor selecciona R, P o S (mayúscula o minúscula): ";
		cin >> move;
		move = static_cast<char>(toupper(static_cast<unsigned char>(move)));
	}
	return move;
}

void playTheFuckingGame(int opc, vector<player>& players, janKenPon& game) {
	switch (opc) {
		case 1: {
			int opc2 = secondMenu();
			if (opc2 == 1) {
				addPlayer(players);
			}
			else {
				if (players.empty()) {
					cout << "No hay jugadores registrados. Registra uno primero." << endl;
					return;
				}
				listPlayers(players);
				cout << "Ingresa el id del jugador para seleccionar: ";
				int id; cin >> id;
				player* selected = findPlayerById(players, id);
				if (!selected) {
					cout << "Jugador con id " << id << " no encontrado." << endl;
				}
				else {
					cout << "Seleccionado: " << selected->name << " (id " << selected->id << ")" << endl;
					game.p1 = getPlayerMove();
					machinePlay(game);
					game.playerWon = decideWinner(game);
					if (game.playerWon) {
						selected->score++;
						cout << "Puntuacion de " << selected->name << ": " << selected->score << endl;
					}
					else {
						cout << "Puntuacion de " << selected->name << ": " << selected->score << endl;
					}
				}
			}
			break;
		}
		case 2:
			system("cls");
			cout << "ADIOS" << endl;
			break;
	}
}

int main() {
	vector<player> players;
	janKenPon game;
	while (true) {
		int opc = menu();
		if (opc == 2) { playTheFuckingGame(opc, players, game); break; }
		playTheFuckingGame(opc, players, game);
		cout << endl;
	}
	return 0;
}
