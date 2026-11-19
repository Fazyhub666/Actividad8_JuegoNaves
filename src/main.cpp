/* 
   ============================================================================================
   Materia: Laboratorio de Programación (LPR) — 5° Año
   Institución: E.E.S.T. N° 1 "Eduardo Ader" — Vicente López
   Archivo: src/main.cpp
   Actividad 8: Introducción a POO - Motor de Juego de Naves (Clases, Objetos y Constructores)
   Docente: Yamil Ganduglia De Jesus & Mansilla Muñoz York
   Estudiante: Benjamín Hlynczuk
   ============================================================================================
*/

#include <iostream>
#include <windows.h>
#include <conio.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <string>

using namespace std;

// ============================================================
// FUNCIONES AUXILIARES
// ============================================================

void gotoxy(int x, int y) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;

    dwPos.X = x;
    dwPos.Y = y;

    SetConsoleCursorPosition(hCon, dwPos);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;

    cci.dwSize = 2;
    cci.bVisible = FALSE;

    SetConsoleCursorInfo(hCon, &cci);
}

// ============================================================
// CLASE NAVE (JUGADOR)
// ============================================================

class Nave {
private:
    int x, y;
    int vidas;

public:
    // Constructor
    Nave(int _x, int _y, int _vidas) {
        x = _x;
        y = _y;
        vidas = _vidas;
    }

    // Metodos de acceso
    int getX() {
        return x;
    }

    int getY() {
        return y;
    }

    int getVidas() {
        return vidas;
    }

    // Reduce una vida
    void reducirVida() {
        vidas--;
    }

    // Dibuja la nave
    void pintar() {
        gotoxy(x, y);
        cout << " ^ ";

        gotoxy(x, y + 1);
        cout << " (O) ";

        gotoxy(x, y + 2);
        cout << "^^^^ ";
    }

    // Borra la nave
    void borrar() {
        gotoxy(x, y);
        cout << "     ";

        gotoxy(x, y + 1);
        cout << "     ";

        gotoxy(x, y + 2);
        cout << "     ";
    }

    // Mueve la nave segun la tecla presionada
    void mover(char tecla) {
        borrar();

        if (tecla == 'a' && x > 2)
            x--;

        if (tecla == 'd' && x < 70)
            x++;

        if (tecla == 'w' && y > 3)
            y--;

        if (tecla == 's' && y < 20)
            y++;

        pintar();
    }
};

// ============================================================
// CLASE ASTEROIDE
// ============================================================

class Asteroide {
private:
    int x, y;

public:
    // Constructor
    Asteroide(int _x, int _y) {
        x = _x;
        y = _y;
    }

    int getX() {
        return x;
    }

    int getY() {
        return y;
    }

    // Dibuja el asteroide
    void pintar() {
        gotoxy(x, y);
        cout << "O";
    }

    // Borra el asteroide
    void borrar() {
        gotoxy(x, y);
        cout << " ";
    }

    // Mueve el asteroide hacia abajo
    void mover() {
        borrar();

        y++;

        if (y > 23) {
            y = 4;
            x = (rand() % 70) + 2;
        }

        pintar();
    }
};

// ============================================================
// CLASE BALA
// ============================================================

class Bala {
private:
    int x, y;

public:
    // Constructor
    Bala(int _x, int _y) {
        x = _x;
        y = _y;
    }

    int getX() {
        return x;
    }

    int getY() {
        return y;
    }

    // Mueve la bala hacia arriba
    void mover() {
        gotoxy(x, y);
        cout << " ";

        y--;

        gotoxy(x, y);
        cout << "|";
    }

    // Comprueba si la bala salio de la pantalla
    bool fueraDeRango() {
        return y < 4;
    }
};

// ============================================================
// PROGRAMA PRINCIPAL
// ============================================================

int main() {

    srand(time(NULL));

    // SISTEMA DE PUNTUACION
    int score = 0;

    // Solicita el nombre del jugador
    string nombrePiloto;

    cout << "Ingresa tu Nombre y Apellido: ";
    getline(cin, nombrePiloto);

    system("cls");
    ocultarCursor();

    bool gameOver = false;

    // Creacion del jugador
    Nave jugador(35, 20, 3);

    // Vectores de asteroides y balas
    vector<Asteroide*> asteroides;
    vector<Bala*> balas;

    // Generacion de cinco asteroides
    for (int i = 0; i < 5; i++) {
        asteroides.push_back(
            new Asteroide((rand() % 70) + 2, (rand() % 5) + 4)
        );
    }

    jugador.pintar();

    // ========================================================
    // BUCLE PRINCIPAL DEL JUEGO
    // ========================================================

    while (!gameOver) {

        // HUD: informacion del jugador
        gotoxy(2, 1);
        cout << "PILOTO: " << nombrePiloto << "          ";

        gotoxy(2, 2);
        cout << "VIDAS: " << jugador.getVidas() << "   ";

        // MOSTRAR PUNTUACION
        gotoxy(15, 2);
        cout << "SCORE: " << score << "     ";

        // ====================================================
        // CONTROL DEL JUGADOR
        // ====================================================

        if (_kbhit()) {

            char tecla = tolower(_getch());

            if (tecla == ' ') {
                balas.push_back(
                    new Bala(jugador.getX() + 2, jugador.getY() - 1)
                );
            }
            else {
                jugador.mover(tecla);
            }
        }

        // ====================================================
        // MOVIMIENTO DE LAS BALAS
        // ====================================================

        for (int i = 0; i < balas.size(); i++) {

            balas[i]->mover();

            if (balas[i]->fueraDeRango()) {

                gotoxy(balas[i]->getX(), balas[i]->getY());
                cout << " ";

                delete balas[i];
                balas.erase(balas.begin() + i);

                i--;
            }
        }

        // ====================================================
        // MOVIMIENTO Y COLISIONES DE ASTEROIDES
        // ====================================================

        for (int i = 0; i < asteroides.size(); i++) {

            asteroides[i]->mover();

            // COLISION ASTEROIDE -> JUGADOR

            if (
                asteroides[i]->getX() >= jugador.getX() &&
                asteroides[i]->getX() <= jugador.getX() + 4 &&
                asteroides[i]->getY() >= jugador.getY() &&
                asteroides[i]->getY() <= jugador.getY() + 2
            ) {

                jugador.borrar();

                jugador.reducirVida();

                asteroides[i]->borrar();

                delete asteroides[i];

                asteroides[i] = new Asteroide(
                    (rand() % 70) + 2, 4
                );

                jugador.pintar();

                if (jugador.getVidas() <= 0) {
                    gameOver = true;
                }
            }

            // COLISION BALA -> ASTEROIDE

            for (int j = 0; j < balas.size(); j++) {

                if (
                    asteroides[i]->getX() == balas[j]->getX() &&
                    (
                        asteroides[i]->getY() == balas[j]->getY() ||
                        asteroides[i]->getY() + 1 == balas[j]->getY()
                    )
                ) {

                    // Eliminar la bala
                    gotoxy(balas[j]->getX(), balas[j]->getY());
                    cout << " ";

                    delete balas[j];
                    balas.erase(balas.begin() + j);

                    // SUMAR 10 PUNTOS POR DESTRUIR UN ASTEROIDE
                    score += 10;

                    // Eliminar y generar un nuevo asteroide
                    asteroides[i]->borrar();

                    delete asteroides[i];

                    asteroides[i] = new Asteroide(
                        (rand() % 70) + 2, 4
                    );

                    break;
                }
            }
        }

        // Velocidad del juego
        Sleep(30);
    }

    // ========================================================
    // FINALIZACION DEL JUEGO
    // ========================================================

    system("cls");

    gotoxy(30, 10);
    cout << "G A M E O V E R... Perdiste!";

    gotoxy(30, 12);
    cout << "Puntuacion final: " << score;

    gotoxy(30, 14);
    cout << "Piloto: " << nombrePiloto;

    // Liberar la memoria utilizada
    for (int i = 0; i < asteroides.size(); i++) {
        delete asteroides[i];
    }

    for (int i = 0; i < balas.size(); i++) {
        delete balas[i];
    }

    gotoxy(30, 16);
    system("pause");

    return 0;
}
