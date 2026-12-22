#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <conio.h>
#include <windows.h>

struct NodoSegmento {
    int x;
    int y;
    NodoSegmento* sig;
    NodoSegmento* ant;

    NodoSegmento(int px, int py) : x(px), y(py), sig(nullptr), ant(nullptr) {}
};

class Serpiente {
private:
    NodoSegmento* cabeza;
    NodoSegmento* cola;
    int longitud;

public:
    Serpiente() : cabeza(nullptr), cola(nullptr), longitud(0) {}

    ~Serpiente() {
        limpiar();
    }

    void limpiar() {
        while (cabeza != nullptr) {
            NodoSegmento* temp = cabeza;
            cabeza = cabeza->sig;
            delete temp;
        }
        cola = nullptr;
        longitud = 0;
    }

    void insertarCabeza(int x, int y) {
        NodoSegmento* nuevo = new NodoSegmento(x, y);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            nuevo->sig = cabeza;
            cabeza->ant = nuevo;
            cabeza = nuevo;
        }
        longitud++;
    }

    void eliminarCola() {
        if (cola == nullptr) {
            return;
        }
        if (cabeza == cola) {
            delete cola;
            cabeza = nullptr;
            cola = nullptr;
            longitud = 0;
            return;
        }
        NodoSegmento* temp = cola;
        cola = cola->ant;
        cola->sig = nullptr;
        delete temp;
        longitud--;
    }

    void crecer(int x, int y) {
        insertarCabeza(x, y);
    }

    bool contiene(int x, int y) const {
        NodoSegmento* actual = cabeza;
        while (actual != nullptr) {
            if (actual->x == x && actual->y == y) {
                return true;
            }
            actual = actual->sig;
        }
        return false;
    }

    bool esCabeza(int x, int y) const {
        return cabeza != nullptr && cabeza->x == x && cabeza->y == y;
    }

    int getCabezaX() const {
        return cabeza != nullptr ? cabeza->x : -1;
    }

    int getCabezaY() const {
        return cabeza != nullptr ? cabeza->y : -1;
    }

    int getLongitud() const {
        return longitud;
    }
};

class ConsolaWin {
private:
    HANDLE hOut;
    WORD colorDefault;

    WORD detectarColorDefault() const {
        CONSOLE_SCREEN_BUFFER_INFO info;
        if (GetConsoleScreenBufferInfo(hOut, &info)) {
            return info.wAttributes;
        }
        return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }

public:
    static const WORD VERDE = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    static const WORD ROJO = FOREGROUND_RED | FOREGROUND_INTENSITY;

    ConsolaWin() {
        hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        colorDefault = detectarColorDefault();
        ocultarCursor();
    }

    ~ConsolaWin() {
        restaurarColor();
        mostrarCursor();
    }

    void irInicio() const {
        COORD pos = {0, 0};
        SetConsoleCursorPosition(hOut, pos);
    }

    void limpiarPantalla() const {
        std::system("cls");
        irInicio();
    }

    void setColor(WORD atributo) const {
        SetConsoleTextAttribute(hOut, atributo);
    }

    void restaurarColor() const {
        SetConsoleTextAttribute(hOut, colorDefault);
    }

    void ocultarCursor() const {
        CONSOLE_CURSOR_INFO cursorInfo;
        if (GetConsoleCursorInfo(hOut, &cursorInfo)) {
            cursorInfo.bVisible = FALSE;
            SetConsoleCursorInfo(hOut, &cursorInfo);
        }
    }

    void mostrarCursor() const {
        CONSOLE_CURSOR_INFO cursorInfo;
        if (GetConsoleCursorInfo(hOut, &cursorInfo)) {
            cursorInfo.bVisible = TRUE;
            SetConsoleCursorInfo(hOut, &cursorInfo);
        }
    }
};

class JuegoSnake {
private:
    static const int ANCHO = 20;
    static const int ALTO = 15;
    static const int PAUSA_HORIZONTAL_MS = 140;
    static const int PAUSA_VERTICAL_MS = 195;
    Serpiente serpiente;
    ConsolaWin consola;
    int comidaX;
    int comidaY;
    int puntaje;
    char dirActual;
    bool gameOver;
    bool salirSolicitado;

    bool esOpuesta(char nuevaDir, char actualDir) const {
        return (nuevaDir == 'W' && actualDir == 'S') ||
               (nuevaDir == 'S' && actualDir == 'W') ||
               (nuevaDir == 'A' && actualDir == 'D') ||
               (nuevaDir == 'D' && actualDir == 'A');
    }

    int obtenerPausaActual() const {
        if (dirActual == 'W' || dirActual == 'S') {
            return PAUSA_VERTICAL_MS;
        }
        return PAUSA_HORIZONTAL_MS;
    }

    void generarComida() {
        int libreX = 1;
        int libreY = 1;
        do {
            libreX = 1 + (std::rand() % (ANCHO - 2));
            libreY = 1 + (std::rand() % (ALTO - 2));
        } while (serpiente.contiene(libreX, libreY));
        comidaX = libreX;
        comidaY = libreY;
    }

    void inicializar() {
        serpiente.limpiar();
        int centroX = ANCHO / 2;
        int centroY = ALTO / 2;
        serpiente.insertarCabeza(centroX - 1, centroY);
        serpiente.insertarCabeza(centroX, centroY);
        serpiente.insertarCabeza(centroX + 1, centroY);
        dirActual = 'D';
        puntaje = 0;
        gameOver = false;
        salirSolicitado = false;
        generarComida();
    }

    void leerEntrada() {
        while (_kbhit()) {
            char tecla = static_cast<char>(_getch());
            tecla = static_cast<char>(std::toupper(static_cast<unsigned char>(tecla)));

            if (tecla == 'Q') {
                salirSolicitado = true;
            } else if (tecla == 'W' || tecla == 'A' || tecla == 'S' || tecla == 'D') {
                if (!esOpuesta(tecla, dirActual)) {
                    dirActual = tecla;
                }
            }
        }
    }

    void avanzar() {
        int nx = serpiente.getCabezaX();
        int ny = serpiente.getCabezaY();

        if (dirActual == 'W') ny--;
        else if (dirActual == 'S') ny++;
        else if (dirActual == 'A') nx--;
        else if (dirActual == 'D') nx++;

        if (nx <= 0 || nx >= ANCHO - 1 || ny <= 0 || ny >= ALTO - 1) {
            gameOver = true;
            return;
        }

        if (serpiente.contiene(nx, ny)) {
            gameOver = true;
            return;
        }

        if (nx == comidaX && ny == comidaY) {
            serpiente.crecer(nx, ny);
            puntaje += 10;
            generarComida();
        } else {
            serpiente.insertarCabeza(nx, ny);
            serpiente.eliminarCola();
        }
    }

    void renderizar() const {
        char lienzo[ALTO][ANCHO];

        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                if (y == 0 || y == ALTO - 1 || x == 0 || x == ANCHO - 1) {
                    lienzo[y][x] = '#';
                } else {
                    lienzo[y][x] = ' ';
                }
            }
        }

        if (comidaY > 0 && comidaY < ALTO - 1 && comidaX > 0 && comidaX < ANCHO - 1) {
            lienzo[comidaY][comidaX] = '*';
        }

        for (int y = 1; y < ALTO - 1; y++) {
            for (int x = 1; x < ANCHO - 1; x++) {
                if (serpiente.esCabeza(x, y)) {
                    lienzo[y][x] = '@';
                } else if (serpiente.contiene(x, y)) {
                    lienzo[y][x] = 'o';
                }
            }
        }

        consola.irInicio();
        consola.restaurarColor();
        std::cout << "Puntaje: " << puntaje << " | Longitud: " << serpiente.getLongitud() << "      \n";

        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                char celda = lienzo[y][x];
                if (celda == '#') {
                    consola.setColor(ConsolaWin::VERDE);
                    std::cout << celda;
                    consola.restaurarColor();
                } else if (celda == '*') {
                    consola.setColor(ConsolaWin::ROJO);
                    std::cout << celda;
                    consola.restaurarColor();
                } else {
                    std::cout << celda;
                }
            }
            std::cout << '\n';
        }

        consola.restaurarColor();
        std::cout << "Controles: W/A/S/D girar | Q salir al menu      \n";
    }

    void mostrarInstrucciones() const {
        consola.limpiarPantalla();
        consola.restaurarColor();
        std::cout << "=== INSTRUCCIONES DEL JUEGO ===\n\n";
        std::cout << "- La serpiente avanza sola en su direccion actual.\n";
        std::cout << "- Usa W (arriba), S (abajo), A (izquierda) y D (derecha) para girar.\n";
        std::cout << "- No puedes girar 180 grados de forma inmediata sobre tu mismo eje.\n";
        std::cout << "- Come las manzanas (*) en rojo para crecer y sumar +10 puntos.\n";
        std::cout << "- Evita chocar contra los bordes (#) en verde o contra tu propio cuerpo (o).\n";
        std::cout << "- Presiona Q durante una partida para volver al menu principal.\n\n";
        std::cout << "Presiona cualquier tecla para regresar al menu...";
        _getch();
    }

    void jugarPartida() {
        inicializar();
        consola.limpiarPantalla();

        while (!gameOver && !salirSolicitado) {
            renderizar();
            leerEntrada();
            if (salirSolicitado) {
                break;
            }
            avanzar();
            Sleep(obtenerPausaActual());
        }

        renderizar();
        consola.restaurarColor();
        if (gameOver) {
            std::cout << "\nGAME OVER - Puntaje final: " << puntaje << " | Longitud final: " << serpiente.getLongitud() << "\n";
        } else {
            std::cout << "\nPartida detenida. Regresando al menu...\n";
        }
        std::cout << "Presiona cualquier tecla para continuar...";
        _getch();
    }

public:
    JuegoSnake() : comidaX(1), comidaY(1), puntaje(0), dirActual('D'), gameOver(false), salirSolicitado(false) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }

    void ejecutarMenu() {
        bool salirPrograma = false;

        while (!salirPrograma) {
            consola.limpiarPantalla();
            consola.restaurarColor();
            std::cout << "=== SNAKE EN CONSOLA ===\n\n";
            std::cout << "1).- Iniciar el juego\n";
            std::cout << "2).- Ver las instrucciones del juego\n";
            std::cout << "3).- Salir\n\n";
            std::cout << "Elige una opcion (1-3): ";

            char opcion = static_cast<char>(_getch());
            std::cout << opcion << "\n";

            if (opcion == '1') {
                jugarPartida();
            } else if (opcion == '2') {
                mostrarInstrucciones();
            } else if (opcion == '3') {
                salirPrograma = true;
            }
        }

        consola.limpiarPantalla();
        consola.restaurarColor();
        std::cout << "Saliendo del programa...\n";
    }
};

int main() {
    JuegoSnake juego;
    juego.ejecutarMenu();
    return 0;
}