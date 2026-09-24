#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <limits>
#include <chrono>
#include <thread>
#include <conio.h>
#include <windows.h>

using namespace std;

// Enumeración para abstraer los controles del teclado
enum KeyCode {
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_ENTER,
    KEY_CANCEL,
    KEY_SURRENDER,
    KEY_UNKNOWN
};

// Constantes de tiempo (3 minutos = 180 segundos) y colores ANSI para la consola
const int INITIAL_GAME_TIME = 180; 
const string COLOR_RESET  = "\033[0m";
const string COLOR_RED    = "\033[31m";
const string COLOR_GREEN  = "\033[32m";
const string COLOR_YELLOW = "\033[33m";
const string COLOR_CYAN   = "\033[36m";
const string COLOR_GRAY   = "\033[90m";

// Oculta el cursor de la terminal
void hideCursor() {
    cout << "\033[?25l" << flush;
}

// Muestra el cursor de la terminal
void showCursor() {
    cout << "\033[?25h" << flush;
}

// Limpia la pantalla de la consola en Windows
void clearConsoleScreen() {
    system("cls");
}

// Detecta si se presionó una tecla en Windows
bool kbhit_platform() {
    return _kbhit() != 0;
}

// Lee la tecla presionada y la convierte a KeyCode en Windows
KeyCode getKey_platform() {
    int c = _getch();
    if (c == 'r' || c == 'R') return KEY_SURRENDER;
    if (c == 'c' || c == 'C') return KEY_CANCEL;
    if (c == 13) return KEY_ENTER;
    if (c == 0 || c == 224) {
        switch (_getch()) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
        }
    }
    return KEY_UNKNOWN;
}

// Estructura para registrar cada jugada (origen y destino)
struct Move {
    int r1, c1;
    int r2, c2;
};

// Clase principal que maneja la lógica del juego
class Checkers {
private:
    static const int BOARD_SIZE = 8;
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    vector<Move> history;

    double p1TimeLeft;
    double p2TimeLeft;

    // Coloca las fichas en sus posiciones iniciales y reinicia tiempos
    void initBoard() {
        currentPlayer = 1;
        p1TimeLeft = INITIAL_GAME_TIME;
        p2TimeLeft = INITIAL_GAME_TIME;
        history.clear();
        for (int i = 0; i < BOARD_SIZE; ++i) {
            for (int j = 0; j < BOARD_SIZE; ++j) {
                board[i][j] = ' ';
                if ((i + j) % 2 != 0) {
                    if (i < 3) board[i][j] = 'o';      // Fichas Jugador 1
                    else if (i > 4) board[i][j] = 'x'; // Fichas Jugador 2
                }
            }
        }
    }

    // Convierte segundos a formato de texto MM:SS
    string formatTime(double seconds) const {
        int sec = static_cast<int>(ceil(seconds));
        if (sec < 0) sec = 0;
        int m = sec / 60;
        int s = sec % 60;
        stringstream ss;
        ss << (m < 10 ? "0" : "") << m << ":" << (s < 10 ? "0" : "") << s;
        return ss.str();
    }

    // Dibuja el tablero, el cursor y el panel de información en pantalla
    void printBoard(int cursorR = -1, int cursorC = -1, int selectedR = -1, int selectedC = -1, bool hasJumps = false, bool isSelectingDest = false) const {
        stringstream ss;

        // Reposiciona el cursor al inicio sin borrar toda la pantalla (evita parpadeo)
        ss << "\033[1;1H";

        ss << "  ===========================================\n";
        ss << "  " << COLOR_CYAN << "[CONTROLES]" << COLOR_RESET << " Flechas: Mover cursor | Enter: Seleccionar   \n";
        ss << "              " << COLOR_YELLOW << "C" << COLOR_RESET << ": Cancelar seleccion | " << COLOR_RED << "R" << COLOR_RESET << ": Rendirse\n";
        ss << "  ===========================================\n\n";

        ss << "    ";
        for (int j = 0; j < BOARD_SIZE; ++j) ss << j << "   ";
        ss << "                                    \n  " << COLOR_GRAY << "+-------------------------------+" << COLOR_RESET << " \n";
        
        for (int i = 0; i < BOARD_SIZE; ++i) {
            ss << i << COLOR_GRAY << " | " << COLOR_RESET;
            for (int j = 0; j < BOARD_SIZE; ++j) {
                bool isCursor = (i == cursorR && j == cursorC);
                bool isSelected = (i == selectedR && j == selectedC);

                if (isCursor) ss << "\033[7m"; // Invierte color para mostrar el cursor

                if ((i + j) % 2 == 0) {
                    ss << COLOR_GRAY << ". " << COLOR_RESET << (isCursor ? "\033[0m" : "") << COLOR_GRAY << "| " << COLOR_RESET;
                } else {
                    char p = board[i][j];
                    if (isSelected) {
                        ss << COLOR_YELLOW << "*" << p << "*" << COLOR_RESET << (isCursor ? "\033[0m" : "") << COLOR_GRAY << "| " << COLOR_RESET;
                    } else if (p == 'o' || p == 'O') {
                        ss << COLOR_GREEN << p << COLOR_RESET << (isCursor ? "\033[0m" : "") << COLOR_GRAY << " | " << COLOR_RESET;
                    } else if (p == 'x' || p == 'X') {
                        ss << COLOR_RED << p << COLOR_RESET << (isCursor ? "\033[0m" : "") << COLOR_GRAY << " | " << COLOR_RESET;
                    } else {
                        ss << "  " << (isCursor ? "\033[0m" : "") << COLOR_GRAY << "| " << COLOR_RESET;
                    }
                }
            }
            
            // Muestra turno y cronómetros a la derecha del tablero
            if (i == 1) {
                ss << "   [ Turno: Jugador " << currentPlayer << " (";
                if (currentPlayer == 1) ss << COLOR_GREEN << "Verde o/O" << COLOR_RESET;
                else ss << COLOR_RED << "Rojo x/X" << COLOR_RESET;
                ss << ") ]            ";
            } else if (i == 3) {
                ss << "   " << COLOR_GREEN << "J1 (Verde) Tiempo: " << formatTime(p1TimeLeft) << COLOR_RESET;
                if (currentPlayer == 1) ss << COLOR_YELLOW << " <--" << COLOR_RESET << "    ";
                else ss << "       ";
            } else if (i == 4) {
                ss << "   " << COLOR_RED << "J2 (Rojo)  Tiempo: " << formatTime(p2TimeLeft) << COLOR_RESET;
                if (currentPlayer == 2) ss << COLOR_YELLOW << " <--" << COLOR_RESET << "    ";
                else ss << "       ";
            } else {
                ss << "                                     ";
            }
            
            ss << "\n";
        }

        ss << "  " << COLOR_GRAY << "+-------------------------------+" << COLOR_RESET << "                                    \n\n  ";
        
        // Mensajes de estado en la parte inferior
        if (hasJumps) {
            ss << COLOR_YELLOW << ">>> DEBES COMER OBLIGATORIAMENTE <<<                      \n" << COLOR_RESET;
        } else if (isSelectingDest) {
            ss << COLOR_CYAN << "Casillas válidas disponibles. Presiona Enter ('C' cancela).\n" << COLOR_RESET;
        } else {
            ss << "                                                          \n";
        }

        cout << ss.str() << flush;
    }

    // Comprueba si la ficha pertenece al jugador actual
    bool isCurrentPlayerPiece(char p) const {
        if (currentPlayer == 1) return p == 'o' || p == 'O';
        if (currentPlayer == 2) return p == 'x' || p == 'X';
        return false;
    }

    // Comprueba si la ficha pertenece al oponente
    bool isOpponentPiece(char p) const {
        if (currentPlayer == 1) return p == 'x' || p == 'X';
        if (currentPlayer == 2) return p == 'o' || p == 'O';
        return false;
    }

    // Revisa si es una reina o dama
    bool isKing(char p) const {
        return p == 'O' || p == 'X';
    }

    // Valida un movimiento simple a una casilla adyacente libre
    bool isValidSimpleMove(int r1, int c1, int r2, int c2) const {
        if (r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) return false;
        if (board[r2][c2] != ' ') return false;

        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 1) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 1) return false;
            if (currentPlayer == 2 && rowDiff != -1) return false;
        } else {
            if (abs(rowDiff) != 1) return false;
        }
        return true;
    }

    // Valida un movimiento de captura saltando sobre una ficha enemiga
    bool isValidJump(int r1, int c1, int r2, int c2) const {
        if (r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) return false;
        if (board[r2][c2] != ' ') return false;

        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 2) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 2) return false;
            if (currentPlayer == 2 && rowDiff != -2) return false;
        } else {
            if (abs(rowDiff) != 2) return false;
        }

        int midR = (r1 + r2) / 2;
        int midC = (c1 + c2) / 2;

        return isOpponentPiece(board[midR][midC]);
    }

    // Verifica si una ficha específica tiene alguna captura disponible
    bool hasJumpAvailable(int r, int c) const {
        return isValidJump(r, c, r + 2, c + 2) || isValidJump(r, c, r + 2, c - 2) ||
               isValidJump(r, c, r - 2, c + 2) || isValidJump(r, c, r - 2, c - 2);
    }

    // Devuelve todas las fichas del jugador actual que están obligadas a capturar
    vector<pair<int, int>> getPiecesWithJumps() const {
        vector<pair<int, int>> pieces;
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (isCurrentPlayerPiece(board[r][c])) {
                    if (hasJumpAvailable(r, c)) {
                        pieces.push_back({r, c});
                    }
                }
            }
        }
        return pieces;
    }

    // Obtiene las casillas a las que se puede mover una ficha
    vector<pair<int, int>> getValidDestinations(int r, int c, bool requireJumps) const {
        vector<pair<int, int>> dests;
        if (requireJumps) {
            if (isValidJump(r, c, r + 2, c - 2)) dests.push_back({r + 2, c - 2});
            if (isValidJump(r, c, r + 2, c + 2)) dests.push_back({r + 2, c + 2});
            if (isValidJump(r, c, r - 2, c - 2)) dests.push_back({r - 2, c - 2});
            if (isValidJump(r, c, r - 2, c + 2)) dests.push_back({r - 2, c + 2});
        } else {
            if (isValidSimpleMove(r, c, r + 1, c - 1)) dests.push_back({r + 1, c - 1});
            if (isValidSimpleMove(r, c, r + 1, c + 1)) dests.push_back({r + 1, c + 1});
            if (isValidSimpleMove(r, c, r - 1, c - 1)) dests.push_back({r - 1, c - 1});
            if (isValidSimpleMove(r, c, r - 1, c + 1)) dests.push_back({r - 1, c + 1});
        }
        return dests;
    }

    // Ejecuta el movimiento en la matriz, corona si llega al final y guarda la jugada
    bool makeMove(int r1, int c1, int r2, int c2) {
        bool isJump = abs(r1 - r2) == 2;

        if (isJump) {
            int midR = (r1 + r2) / 2;
            int midC = (c1 + c2) / 2;
            board[midR][midC] = ' '; // Elimina la ficha capturada
        }

        board[r2][c2] = board[r1][c1];
        board[r1][c1] = ' ';

        // Coronación a Reina
        if (currentPlayer == 1 && r2 == BOARD_SIZE - 1) board[r2][c2] = 'O';
        if (currentPlayer == 2 && r2 == 0) board[r2][c2] = 'X';

        history.push_back({r1, c1, r2, c2});
        return isJump;
    }

    // Comprueba si al jugador actual le queda algún movimiento posible
    bool hasMovesLeft() const {
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (isCurrentPlayerPiece(board[r][c])) {
                    if (isValidSimpleMove(r, c, r + 1, c + 1) || isValidSimpleMove(r, c, r + 1, c - 1) ||
                        isValidSimpleMove(r, c, r - 1, c + 1) || isValidSimpleMove(r, c, r - 1, c - 1) ||
                        hasJumpAvailable(r, c)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    // Permite guardar la lista de movimientos en un archivo de texto al finalizar
    void saveLog() const {
        if (history.empty()) return;

        showCursor();
        cout << "\n¿Deseas guardar el registro (log) de esta partida? (s/n): ";
        char response;
        cin >> response;
        if (response == 's' || response == 'S') {
            cout << "Ingresa el nombre del archivo (ej. partida_damas.txt): ";
            string filename;
            cin >> filename;

            ofstream file(filename);
            if (file.is_open()) {
                for (const auto& m : history) {
                    file << m.r1 << " " << m.c1 << " " << m.r2 << " " << m.c2 << "\n";
                }
                file.close();
                cout << "Partida guardada exitosamente en '" << filename << "'!\n";
            } else {
                cout << "Error al intentar guardar el archivo.\n";
            }
        }
    }

public:
    // Inicia y controla el bucle interactivo del juego
    void playGame() {
        initBoard();
        clearConsoleScreen();
        hideCursor();

        int cursorR = 0, cursorC = 0;
        bool surrender = false;
        bool timeout = false;

        auto lastTick = chrono::steady_clock::now();
        int lastDisplayedSecP1 = -1;
        int lastDisplayedSecP2 = -1;

        while (hasMovesLeft()) {
            vector<pair<int, int>> piecesWithJumps = getPiecesWithJumps();
            bool hasJumps = !piecesWithJumps.empty();

            int selectedR = -1, selectedC = -1;
            vector<pair<int, int>> validDests;

            bool redrawNeeded = true;

            // Paso 1: El jugador navega con las flechas y selecciona una ficha
            while (true) {
                auto now = chrono::steady_clock::now();
                double elapsed = chrono::duration<double>(now - lastTick).count();
                lastTick = now;

                // Descuenta tiempo al jugador activo
                if (currentPlayer == 1) p1TimeLeft -= elapsed;
                else p2TimeLeft -= elapsed;

                if (p1TimeLeft <= 0 || p2TimeLeft <= 0) {
                    timeout = true;
                    break;
                }

                // Vuelve a pintar el tablero solo cuando cambia un segundo o hay interacción
                int currentSecP1 = static_cast<int>(ceil(p1TimeLeft));
                int currentSecP2 = static_cast<int>(ceil(p2TimeLeft));
                if (currentSecP1 != lastDisplayedSecP1 || currentSecP2 != lastDisplayedSecP2) {
                    lastDisplayedSecP1 = currentSecP1;
                    lastDisplayedSecP2 = currentSecP2;
                    redrawNeeded = true;
                }

                if (redrawNeeded) {
                    printBoard(cursorR, cursorC, selectedR, selectedC, hasJumps, false);
                    redrawNeeded = false;
                }

                if (kbhit_platform()) {
                    KeyCode key = getKey_platform();

                    if (key == KEY_SURRENDER) {
                        surrender = true;
                        break;
                    } else if (key == KEY_UP && cursorR > 0) { cursorR--; redrawNeeded = true; }
                    else if (key == KEY_DOWN && cursorR < BOARD_SIZE - 1) { cursorR++; redrawNeeded = true; }
                    else if (key == KEY_LEFT && cursorC > 0) { cursorC--; redrawNeeded = true; }
                    else if (key == KEY_RIGHT && cursorC < BOARD_SIZE - 1) { cursorC++; redrawNeeded = true; }
                    else if (key == KEY_ENTER) {
                        if (isCurrentPlayerPiece(board[cursorR][cursorC])) {
                            // Aplica la regla de captura obligatoria
                            if (hasJumps) {
                                bool validSelection = false;
                                for (const auto& p : piecesWithJumps) {
                                    if (p.first == cursorR && p.second == cursorC) validSelection = true;
                                }
                                if (!validSelection) continue;
                            }

                            validDests = getValidDestinations(cursorR, cursorC, hasJumps);
                            if (!validDests.empty()) {
                                selectedR = cursorR;
                                selectedC = cursorC;
                                break;
                            }
                        }
                    }
                }

                this_thread::sleep_for(chrono::milliseconds(30));
            }

            if (timeout || surrender) break;

            // Paso 2: El jugador selecciona la casilla de destino
            bool turnFinished = false;
            bool cancelSelection = false;
            redrawNeeded = true;

            while (!turnFinished && !cancelSelection) {
                auto now = chrono::steady_clock::now();
                double elapsed = chrono::duration<double>(now - lastTick).count();
                lastTick = now;

                if (currentPlayer == 1) p1TimeLeft -= elapsed;
                else p2TimeLeft -= elapsed;

                if (p1TimeLeft <= 0 || p2TimeLeft <= 0) {
                    timeout = true;
                    break;
                }

                int currentSecP1 = static_cast<int>(ceil(p1TimeLeft));
                int currentSecP2 = static_cast<int>(ceil(p2TimeLeft));
                if (currentSecP1 != lastDisplayedSecP1 || currentSecP2 != lastDisplayedSecP2) {
                    lastDisplayedSecP1 = currentSecP1;
                    lastDisplayedSecP2 = currentSecP2;
                    redrawNeeded = true;
                }

                if (redrawNeeded) {
                    printBoard(cursorR, cursorC, selectedR, selectedC, false, true);
                    redrawNeeded = false;
                }

                if (kbhit_platform()) {
                    KeyCode key = getKey_platform();

                    if (key == KEY_SURRENDER) {
                        surrender = true;
                        break;
                    } else if (key == KEY_CANCEL) {
                        if (!hasJumps) {
                            cancelSelection = true; // Cancela la selección actual
                        }
                    } else if (key == KEY_UP && cursorR > 0) { cursorR--; redrawNeeded = true; }
                    else if (key == KEY_DOWN && cursorR < BOARD_SIZE - 1) { cursorR++; redrawNeeded = true; }
                    else if (key == KEY_LEFT && cursorC > 0) { cursorC--; redrawNeeded = true; }
                    else if (key == KEY_RIGHT && cursorC < BOARD_SIZE - 1) { cursorC++; redrawNeeded = true; }
                    else if (key == KEY_ENTER) {
                        for (const auto& dest : validDests) {
                            if (dest.first == cursorR && dest.second == cursorC) {
                                bool wasJump = makeMove(selectedR, selectedC, cursorR, cursorC);

                                // Si comió y puede seguir comiendo, le exige encadenar el salto
                                if (wasJump && hasJumpAvailable(cursorR, cursorC)) {
                                    selectedR = cursorR;
                                    selectedC = cursorC;
                                    validDests = getValidDestinations(selectedR, selectedC, true);
                                    redrawNeeded = true;
                                } else {
                                    turnFinished = true;
                                    currentPlayer = (currentPlayer == 1) ? 2 : 1; // Cambia de turno
                                }
                                break;
                            }
                        }
                    }
                }

                this_thread::sleep_for(chrono::milliseconds(30));
            }

            if (timeout || surrender) break;
        }

        // Muestra el mensaje final según el resultado de la partida
        showCursor();
        clearConsoleScreen();
        printBoard();
        cout << "\n========================================\n";
        cout << "            FIN DEL JUEGO               \n";
        cout << "========================================\n";

        if (timeout) {
            int loser = (p1TimeLeft <= 0) ? 1 : 2;
            int winner = (loser == 1) ? 2 : 1;
            cout << COLOR_RED << "¡TIEMPO AGOTADO! El Jugador " << loser << " ha perdido por reloj.\n" << COLOR_RESET;
            cout << "¡El Jugador " << winner << " es el ganador de la partida!\n";
        } else if (surrender) {
            cout << COLOR_YELLOW << "El Jugador " << currentPlayer << " se ha rendido.\n" << COLOR_RESET;
            int winner = (currentPlayer == 1) ? 2 : 1;
            cout << "¡El Jugador " << winner << " gana la partida!\n";
        } else {
            int winner = (currentPlayer == 1) ? 2 : 1;
            cout << "¡El Jugador " << winner << " (" << (winner == 1 ? "Verde" : "Rojo") << ") ha ganado la partida!\n";
        }

        saveLog();
    }

    // Lee un archivo de texto con una partida guardada y la reproduce paso a paso
    void replayGame() {
        showCursor();
        cout << "Ingresa el nombre del archivo de registro (.txt) a reproducir: ";
        string filename;
        cin >> filename;

        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No se pudo abrir el archivo especificado.\n";
            return;
        }

        initBoard();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        clearConsoleScreen();
        cout << "\n--- REPRODUCIENDO PARTIDA (" << filename << ") ---\n";
        printBoard();

        string line;
        int step = 1;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            int r1, c1, r2, c2;
            if (ss >> r1 >> c1 >> r2 >> c2) {
                cout << "Presiona ENTER para ver el movimiento " << step << " (J" << currentPlayer << ": " << r1 << "," << c1 << " -> " << r2 << "," << c2 << ")...";
                cin.get();

                bool isJump = abs(r1 - r2) == 2;
                makeMove(r1, c1, r2, c2);

                if (!isJump || !hasJumpAvailable(r2, c2)) {
                    currentPlayer = (currentPlayer == 1) ? 2 : 1;
                }

                printBoard();
                step++;
            }
        }

        cout << "--- Fin de la reproducción ---\n";
        file.close();
    }
};

// Menú principal del programa
int main() {
    Checkers game;
    int option = 0;

    while (option != 3) {
        showCursor();
        cout << "\n====================================\n";
        cout << "     DAMAS INGLESAS (CHECKERS)      \n";
        cout << "====================================\n";
        cout << "1. Jugar nueva partida (2 Jugadores)\n";
        cout << "2. Reproducir partida guardada (Log)\n";
        cout << "3. Salir\n";
        cout << "Selecciona una opción: ";

        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (option) {
            case 1:
                game.playGame();
                break;
            case 2:
                game.replayGame();
                break;
            case 3:
                cout << "¡Hasta luego!\n";
                break;
            default:
                cout << "Opción inválida.\n";
                break;
        }
    }

    return 0;
}