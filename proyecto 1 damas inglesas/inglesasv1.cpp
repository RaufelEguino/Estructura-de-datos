#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

const int BOARD_SIZE = 8;

// Representacion de fichas:
// ' ' -> Casilla vacia
// 'o' -> Ficha normal Jugador 1 | 'O' -> Dama Jugador 1
// 'x' -> Ficha normal Jugador 2 | 'X' -> Dama Jugador 2

struct Move {
    int r1, c1, r2, c2;
};

class Checkers {
private:
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer; // Puede ser 1 o 2
    vector<Move> history;

    // Coloca las fichas en sus posiciones iniciales
    void initBoard() {
        currentPlayer = 1;
        history.clear();

        for (int i = 0; i < BOARD_SIZE; ++i) {
            for (int j = 0; j < BOARD_SIZE; ++j) {
                board[i][j] = ' ';
                // Las fichas solo van en casillas oscuras
                if ((i + j) % 2 != 0) {
                    if (i < 3) board[i][j] = 'o';      // Jugador 1 avanza hacia abajo
                    else if (i > 4) board[i][j] = 'x'; // Jugador 2 avanza hacia arriba
                }
            }
        }
    }

    // Muestra el tablero formateado en consola
    void printBoard() const {
        cout << "\n    ";
        for (int j = 0; j < BOARD_SIZE; ++j) cout << j << "   ";
        cout << "\n  +-------------------------------+\n";
        for (int i = 0; i < BOARD_SIZE; ++i) {
            cout << i << " | ";
            for (int j = 0; j < BOARD_SIZE; ++j) {
                if ((i + j) % 2 == 0) cout << ". | "; // Casilla clara
                else cout << board[i][j] << " | ";   // Casilla oscura
            }
            cout << "\n  +-------------------------------+";
            if (i == 3) cout << "  [ Turno: Jugador " << currentPlayer << " (" << (currentPlayer == 1 ? "o/O" : "x/X") << ") ]";
            cout << "\n";
        }
        cout << "\n";
    }

    // Verifica si la pieza pertenece al jugador actual
    bool isCurrentPlayerPiece(char p) const {
        if (currentPlayer == 1) return p == 'o' || p == 'O';
        if (currentPlayer == 2) return p == 'x' || p == 'X';
        return false;
    }

    // Verifica si la pieza pertenece al oponente
    bool isOpponentPiece(char p) const {
        if (currentPlayer == 1) return p == 'x' || p == 'X';
        if (currentPlayer == 2) return p == 'o' || p == 'O';
        return false;
    }

    // Comprueba si la pieza es una dama
    bool isKing(char p) const {
        return p == 'O' || p == 'X';
    }

    // Valida un desplazamiento simple de una casilla en diagonal
    bool isValidSimpleMove(int r1, int c1, int r2, int c2) const {
        if (board[r2][c2] != ' ') return false;
        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 1) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 1) return false;  // El Jugador 1 solo baja
            if (currentPlayer == 2 && rowDiff != -1) return false; // El Jugador 2 solo sube
        } else {
            if (abs(rowDiff) != 1) return false;
        }
        return true;
    }

    // Valida si un salto sobre una pieza rival es correcto
    bool isValidJump(int r1, int c1, int r2, int c2) const {
        if (board[r2][c2] != ' ') return false;
        int rowDiff = r2 - r1;
        int colDiff = abs(c2 - c1);

        if (colDiff != 2) return false;

        char p = board[r1][c1];
        if (!isKing(p)) {
            if (currentPlayer == 1 && rowDiff != 2) return false;  // El Jugador 1 solo salta hacia abajo
            if (currentPlayer == 2 && rowDiff != -2) return false; // El Jugador 2 solo salta hacia arriba
        } else {
            if (abs(rowDiff) != 2) return false;
        }

        int midR = (r1 + r2) / 2;
        int midC = (c1 + c2) / 2;

        return isOpponentPiece(board[midR][midC]);
    }

    // Revisa si el jugador en turno tiene alguna captura obligatoria
    bool playerHasJumps() const {
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (isCurrentPlayerPiece(board[r][c])) {
                    if (isValidJump(r, c, r + 2, c + 2) || isValidJump(r, c, r + 2, c - 2) ||
                        isValidJump(r, c, r - 2, c + 2) || isValidJump(r, c, r - 2, c - 2)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    // Procesa el movimiento e intercambia el turno si es valido
    bool makeMove(int r1, int c1, int r2, int c2) {
        if (r1 < 0 || r1 >= BOARD_SIZE || c1 < 0 || c1 >= BOARD_SIZE ||
            r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) return false;

        if (!isCurrentPlayerPiece(board[r1][c1])) return false;

        bool hasJumps = playerHasJumps();
        bool isJump = abs(r1 - r2) == 2;

        // Regla: si hay capturas disponibles, no se permite un movimiento simple
        if (hasJumps && !isJump) {
            cout << ">>> Hay capturas obligatorias disponibles. Debes saltar sobre una ficha enemiga. <<<\n";
            return false;
        }

        if (isJump) {
            if (!isValidJump(r1, c1, r2, c2)) return false;
            int midR = (r1 + r2) / 2;
            int midC = (c1 + c2) / 2;
            board[midR][midC] = ' '; // Eliminar la ficha capturada
        } else {
            if (!isValidSimpleMove(r1, c1, r2, c2)) return false;
        }

        // Mover la ficha a la nueva posicion
        board[r2][c2] = board[r1][c1];
        board[r1][c1] = ' ';

        // Coronar si llega al extremo opuesto
        if (currentPlayer == 1 && r2 == BOARD_SIZE - 1) board[r2][c2] = 'O';
        if (currentPlayer == 2 && r2 == 0) board[r2][c2] = 'X';

        history.push_back({r1, c1, r2, c2});

        // Cambiar el turno
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        return true;
    }

    // Comprueba si el jugador actual tiene al menos un movimiento legal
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

    // Guarda el historial de jugadas en un archivo de texto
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
            int r1, c1, r2, c2;

            cout << "Jugador " << currentPlayer << " -> Ingrese movimiento (Fila_Orig Col_Orig Fila_Dest Col_Dest) [ej. 2 1 3 2]: ";
            if (!(cin >> r1 >> c1 >> r2 >> c2)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. Intenta nuevamente.\n";
                continue;
            }

            if (!makeMove(r1, c1, r2, c2)) {
                cout << ">>> Movimiento invalido. Revisa las reglas o el turno. <<<\n";
            }
        }

        printBoard();
        cout << "========================================\n";
        cout << "           FIN DEL JUEGO               \n";
        cout << "========================================\n";
        int winner = (currentPlayer == 1) ? 2 : 1;
        cout << "El Jugador " << winner << " ha ganado la partida!\n";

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