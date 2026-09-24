#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

const int BOARD_SIZE = 8;

// Codigos de escape ANSI para dar color en la consola
const string COLOR_RESET   = "\033[0m";
const string COLOR_GREEN   = "\033[1;32m"; // Jugador 1
const string COLOR_RED     = "\033[1;31m"; // Jugador 2
const string COLOR_YELLOW  = "\033[1;33m"; // Advertencias y notas
const string COLOR_CYAN    = "\033[1;36m"; // Opciones de movimiento
const string COLOR_GRAY    = "\033[90m";   // Bordes del tablero

struct Move {
    int r1, c1, r2, c2;
};

class Checkers {
private:
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer; // 1 o 2
    vector<Move> history;

    // Inicializa la posicion de las fichas en el tablero
    void initBoard() {
        currentPlayer = 1;
        history.clear();

        for (int i = 0; i < BOARD_SIZE; ++i) {
            for (int j = 0; j < BOARD_SIZE; ++j) {
                board[i][j] = ' ';
                if ((i + j) % 2 != 0) {
                    if (i < 3) board[i][j] = 'o';      // Jugador 1 (Verde)
                    else if (i > 4) board[i][j] = 'x'; // Jugador 2 (Rojo)
                }
            }
        }
    }

    // Dibuja el tablero con colores en la consola
    void printBoard() const {
        cout << "\n    ";
        for (int j = 0; j < BOARD_SIZE; ++j) cout << j << "   ";
        cout << "\n  " << COLOR_GRAY << "+-------------------------------+" << COLOR_RESET << "\n";
        for (int i = 0; i < BOARD_SIZE; ++i) {
            cout << i << COLOR_GRAY << " | " << COLOR_RESET;
            for (int j = 0; j < BOARD_SIZE; ++j) {
                if ((i + j) % 2 == 0) {
                    cout << COLOR_GRAY << ". " << COLOR_RESET << COLOR_GRAY << "| " << COLOR_RESET;
                } else {
                    char p = board[i][j];
                    if (p == 'o' || p == 'O') {
                        cout << COLOR_GREEN << p << COLOR_RESET << COLOR_GRAY << " | " << COLOR_RESET;
                    } else if (p == 'x' || p == 'X') {
                        cout << COLOR_RED << p << COLOR_RESET << COLOR_GRAY << " | " << COLOR_RESET;
                    } else {
                        cout << "  " << COLOR_GRAY << "| " << COLOR_RESET;
                    }
                }
            }
            cout << "\n  " << COLOR_GRAY << "+-------------------------------+" << COLOR_RESET;
            if (i == 3) {
                cout << "   [ Turno: Jugador " << currentPlayer << " (";
                if (currentPlayer == 1) cout << COLOR_GREEN << "Verde o/O" << COLOR_RESET;
                else cout << COLOR_RED << "Rojo x/X" << COLOR_RESET;
                cout << ") ]";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    // Comprueba si la pieza pertenece al jugador activo
    bool isCurrentPlayerPiece(char p) const {
        if (currentPlayer == 1) return p == 'o' || p == 'O';
        if (currentPlayer == 2) return p == 'x' || p == 'X';
        return false;
    }

    // Comprueba si la pieza pertenece al rival
    bool isOpponentPiece(char p) const {
        if (currentPlayer == 1) return p == 'x' || p == 'X';
        if (currentPlayer == 2) return p == 'o' || p == 'O';
        return false;
    }

    // Identifica si la pieza es una dama
    bool isKing(char p) const {
        return p == 'O' || p == 'X';
    }

    // Valida desplazamientos simples de una casilla en diagonal
    bool isValidSimpleMove(int r1, int c1, int r2, int c2) const {
        if (r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) return false;
        if (board[r2][c2] != ' ') return false;

        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 1) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 1) return false;  // Jugador 1 avanza hacia abajo
            if (currentPlayer == 2 && rowDiff != -1) return false; // Jugador 2 avanza hacia arriba
        } else {
            if (abs(rowDiff) != 1) return false;
        }
        return true;
    }

    // Valida saltos sobre piezas enemigas
    bool isValidJump(int r1, int c1, int r2, int c2) const {
        if (r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) return false;
        if (board[r2][c2] != ' ') return false;

        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 2) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 2) return false;  // Jugador 1 salta hacia abajo
            if (currentPlayer == 2 && rowDiff != -2) return false; // Jugador 2 salta hacia arriba
        } else {
            if (abs(rowDiff) != 2) return false;
        }

        int midR = (r1 + r2) / 2;
        int midC = (c1 + c2) / 2;

        return isOpponentPiece(board[midR][midC]);
    }

    // Devuelve las coordenadas de las piezas que tienen capturas obligatorias
    vector<pair<int, int>> getPiecesWithJumps() const {
        vector<pair<int, int>> pieces;
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (isCurrentPlayerPiece(board[r][c])) {
                    if (isValidJump(r, c, r + 2, c + 2) || isValidJump(r, c, r + 2, c - 2) ||
                        isValidJump(r, c, r - 2, c + 2) || isValidJump(r, c, r - 2, c - 2)) {
                        pieces.push_back({r, c});
                    }
                }
            }
        }
        return pieces;
    }

    // Retorna las casillas de destino disponibles para una ficha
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

    // Aplica el movimiento seleccionado y cambia el turno
    bool makeMove(int r1, int c1, int r2, int c2) {
        bool isJump = abs(r1 - r2) == 2;

        if (isJump) {
            int midR = (r1 + r2) / 2;
            int midC = (c1 + c2) / 2;
            board[midR][midC] = ' '; // Quitar pieza capturada
        }

        // Trasladar la ficha
        board[r2][c2] = board[r1][c1];
        board[r1][c1] = ' ';

        // Promover a dama si alcanza la ultima fila
        if (currentPlayer == 1 && r2 == BOARD_SIZE - 1) board[r2][c2] = 'O';
        if (currentPlayer == 2 && r2 == 0) board[r2][c2] = 'X';

        history.push_back({r1, c1, r2, c2});

        // Pasar turno al siguiente jugador
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        return true;
    }

    // Verifica si al jugador actual le quedan movimientos posibles
    bool hasMovesLeft() const {
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (isCurrentPlayerPiece(board[r][c])) {
                    if (isValidSimpleMove(r, c, r + 1, c + 1) || isValidSimpleMove(r, c, r + 1, c - 1) ||
                        isValidSimpleMove(r, c, r - 1, c + 1) || isValidSimpleMove(r, c, r - 1, c - 1) ||
                        isValidJump(r, c, r + 2, c + 2) || isValidJump(r, c, r + 2, c - 2) ||
                        isValidJump(r, c, r - 2, c + 2) || isValidJump(r, c, r - 2, c - 2)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    // Guarda el registro del juego en un archivo plano
    void saveLog() const {
        if (history.empty()) {
            cout << "No hay movimientos para guardar.\n";
            return;
        }

        cout << "Deseas guardar el registro de esta partida? (s/n): ";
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
    void playGame() {
        initBoard();

        while (hasMovesLeft()) {
            printBoard();

            vector<pair<int, int>> piecesWithJumps = getPiecesWithJumps();
            bool hasJumps = !piecesWithJumps.empty();

            if (hasJumps) {
                cout << COLOR_YELLOW << ">>> DEBES COMER OBLIGATORIAMENTE <<<" << COLOR_RESET << "\n";
                cout << COLOR_YELLOW << "Las unicas fichas con las que puedes jugar son: ";
                for (size_t i = 0; i < piecesWithJumps.size(); ++i) {
                    cout << "(" << piecesWithJumps[i].first << "," << piecesWithJumps[i].second << ")"
                         << (i + 1 < piecesWithJumps.size() ? ", " : "");
                }
                cout << COLOR_RESET << "\n";
            }

            int r1 = -1, c1 = -1;
            vector<pair<int, int>> validDests;

            // Paso 1: Seleccionar la ficha a mover
            while (true) {
                cout << "Que ficha quieres mover? (Fila Columna): ";
                if (!(cin >> r1 >> c1)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << COLOR_YELLOW << "Entrada invalida. Ingresa dos numeros." << COLOR_RESET << "\n";
                    continue;
                }

                if (r1 < 0 || r1 >= BOARD_SIZE || c1 < 0 || c1 >= BOARD_SIZE) {
                    cout << COLOR_YELLOW << "Coordenadas fuera del tablero. Intenta de nuevo." << COLOR_RESET << "\n";
                    continue;
                }

                if (!isCurrentPlayerPiece(board[r1][c1])) {
                    cout << COLOR_YELLOW << "Esa casilla no contiene una ficha tuya." << COLOR_RESET << "\n";
                    continue;
                }

                if (hasJumps) {
                    bool isValidSelection = false;
                    for (const auto& p : piecesWithJumps) {
                        if (p.first == r1 && p.second == c1) {
                            isValidSelection = true;
                            break;
                        }
                    }
                    if (!isValidSelection) {
                        cout << COLOR_YELLOW << "Esta ficha no puede comer. Debes seleccionar una ficha con captura obligatoria." << COLOR_RESET << "\n";
                        continue;
                    }
                }

                validDests = getValidDestinations(r1, c1, hasJumps);
                if (validDests.empty()) {
                    cout << COLOR_YELLOW << "La ficha seleccionada no tiene movimientos validos. Elige otra." << COLOR_RESET << "\n";
                    continue;
                }

                break; // Ficha valida
            }

            // Mostrar opciones de destino para la ficha elegida
            cout << COLOR_CYAN << "Opciones de movimiento para la ficha (" << r1 << "," << c1 << "):" << COLOR_RESET << "\n";
            for (const auto& dest : validDests) {
                string dir = "";
                if (dest.second < c1) dir = "Izquierda";
                else dir = "Derecha";

                if (dest.first < r1) dir += " Arriba";
                else dir += " Abajo";

                cout << COLOR_CYAN << "  -> Hacia la " << dir << " a la casilla: (" << dest.first << ", " << dest.second << ")" << COLOR_RESET << "\n";
            }

            // Paso 2: Seleccionar el destino
            int r2 = -1, c2 = -1;
            while (true) {
                cout << "Hacia donde la quieres mover? (Fila_Destino Columna_Destino): ";
                if (!(cin >> r2 >> c2)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << COLOR_YELLOW << "Entrada invalida. Ingresa dos numeros." << COLOR_RESET << "\n";
                    continue;
                }

                bool isChosenValid = false;
                for (const auto& dest : validDests) {
                    if (dest.first == r2 && dest.second == c2) {
                        isChosenValid = true;
                        break;
                    }
                }

                if (!isChosenValid) {
                    cout << COLOR_YELLOW << "Esa no es una casilla de destino valida. Elige una de las opciones mostradas arriba." << COLOR_RESET << "\n";
                    continue;
                }

                break; // Destino valido
            }

            makeMove(r1, c1, r2, c2);
        }

        printBoard();
        cout << "========================================\n";
        cout << "           FIN DEL JUEGO                \n";
        cout << "========================================\n";
        int winner = (currentPlayer == 1) ? 2 : 1;
        cout << "El Jugador " << winner << " (" << (winner == 1 ? "Verde" : "Rojo") << ") ha ganado la partida!\n";

        saveLog();
    }

    void replayGame() {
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

                makeMove(r1, c1, r2, c2);
                printBoard();
                step++;
            }
        }

        cout << "--- Fin de la reproduccion ---\n";
        file.close();
    }
};

int main() {
    Checkers game;
    int option = 0;

    while (option != 3) {
        cout << "\n====================================\n";
        cout << "     DAMAS INGLESAS (CHECKERS)      \n";
        cout << "====================================\n";
        cout << "1. Jugar nueva partida (2 Jugadores)\n";
        cout << "2. Reproducir partida guardada (Log)\n";
        cout << "3. Salir\n";
        cout << "Selecciona una opcion: ";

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
                cout << "Hasta luego!\n";
                break;
            default:
                cout << "Opcion invalida.\n";
                break;
        }
    }

    return 0;
}