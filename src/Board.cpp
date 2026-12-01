// ============================================================================
// Datei:    Board.cpp
// Zweck:    Implementierung der Klasse Board (siehe Board.h).
// ============================================================================

#include "Board.h"

#include <iomanip>     // std::setw für saubere Spaltenausgabe
#include <iostream>
#include <stdexcept>   // std::invalid_argument

// ---------------------------------------------------------------------------
// Zentrale Berechnung der Feldgröße.
// Beispiel: 3 Spieler -> 7 + (3 - 2) * 2 = 9 Spalten
// ---------------------------------------------------------------------------
int Board::columnsFor(int playerCount) {
    return BASE_COLUMNS + (playerCount - BASE_PLAYERS) * GROWTH;
}

int Board::rowsFor(int playerCount) {
    return BASE_ROWS + (playerCount - BASE_PLAYERS) * GROWTH;
}

// ---------------------------------------------------------------------------
// Konstruktor: Prüft die Spieleranzahl und legt ein leeres Raster an.
// grid wird als Vektor aus 'rows' Zeilen erzeugt, jede Zeile hat 'columns'
// Felder, die alle mit EMPTY ('.') gefüllt sind.
// ---------------------------------------------------------------------------
Board::Board(int playerCount) {
    if (playerCount < MIN_PLAYERS || playerCount > MAX_PLAYERS) {
        throw std::invalid_argument("Spieleranzahl muss zwischen 2 und 4 liegen.");
    }
    rows = rowsFor(playerCount);
    columns = columnsFor(playerCount);
    grid = std::vector<std::vector<char>>(rows, std::vector<char>(columns, EMPTY));
}

// ---------------------------------------------------------------------------
// Stein einwerfen:
// Wie beim echten Spiel fällt der Stein nach UNTEN. Deshalb suchen wir in der
// gewählten Spalte von der untersten Reihe (rows - 1) nach oben das erste
// freie Feld und setzen dort das Symbol.
// ---------------------------------------------------------------------------
bool Board::placeToken(int column, char symbol) {
    // 1) Ungültige Spalte abfangen (Schutz vor Zugriff außerhalb des Vektors)
    if (column < 0 || column >= columns) {
        return false;
    }
    // 2) Von unten nach oben das erste freie Feld suchen
    for (int row = rows - 1; row >= 0; --row) {
        if (grid[row][column] == EMPTY) {
            grid[row][column] = symbol;
            return true;          // Stein gesetzt
        }
    }
    // 3) Kein freies Feld gefunden -> Spalte ist voll
    return false;
}

// ---------------------------------------------------------------------------
// Ausgabe des Spielfelds, z. B. bei 7 Spalten:
//
//     1   2   3   4   5   6   7
//   | . | . | . | . | . | . | . |
//   ...
//   +---+---+---+---+---+---+---+
//
// Jede Zelle ist 4 Zeichen breit, damit auch zweistellige Spaltennummern
// (10, 11 bei 4 Spielern) sauber über den Zellen stehen.
// ---------------------------------------------------------------------------
void Board::display() const {
    std::cout << '\n';

    // Kopfzeile mit Spaltennummern (für den Benutzer ab 1 gezählt)
    for (int col = 0; col < columns; ++col) {
        std::cout << std::setw(3) << (col + 1) << ' ';
    }
    std::cout << '\n';

    // Spielfeldzeilen von oben nach unten
    for (int row = 0; row < rows; ++row) {
        std::cout << '|';
        for (int col = 0; col < columns; ++col) {
            std::cout << ' ' << grid[row][col] << " |";
        }
        std::cout << '\n';
    }

    // Unterer Rand
    std::cout << '+';
    for (int col = 0; col < columns; ++col) {
        std::cout << "---+";
    }
    std::cout << "\n\n";
}

// Eine Spalte ist voll, wenn ihr OBERSTES Feld (Reihe 0) belegt ist.
bool Board::isColumnFull(int column) const {
    if (column < 0 || column >= columns) {
        return true;   // ungültige Spalte wird wie "voll" behandelt
    }
    return grid[0][column] != EMPTY;
}

// Das Feld ist voll, wenn jede Spalte voll ist.
bool Board::isFull() const {
    for (int col = 0; col < columns; ++col) {
        if (!isColumnFull(col)) {
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// Gewinnprüfung (Meilenstein Dezember).
//
// Idee: Wir gehen JEDES Feld des Spielfelds durch. Liegt dort ein Stein des
// gesuchten Symbols, prüfen wir von diesem Feld aus vier Richtungen:
//
//     (0, +1)  -> nach rechts          = waagrecht   ----
//     (+1, 0)  -> nach unten           = senkrecht   |
//     (+1, +1) -> nach rechts unten    = diagonal    \  (fallend)
//     (+1, -1) -> nach links unten     = diagonal    /  (steigend)
//
// Die Gegenrichtungen (links, oben, ...) brauchen wir nicht: Eine Reihe
// nach links ist dieselbe Reihe wie nach rechts, nur von ihrem anderen Ende
// aus gesehen – und dieses andere Ende besuchen wir ja auch.
// ---------------------------------------------------------------------------
bool Board::checkWin(char symbol) const {
    // Richtungen als Paare (Schritt in Reihen, Schritt in Spalten)
    const int directions[4][2] = {
        {0, 1},    // waagrecht
        {1, 0},    // senkrecht
        {1, 1},    // diagonal nach rechts unten
        {1, -1}    // diagonal nach links unten
    };

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (grid[row][col] != symbol) {
                continue;   // hier liegt nicht unser Stein -> nächstes Feld
            }
            for (const auto& dir : directions) {
                if (hasLineFrom(row, col, dir[0], dir[1], symbol)) {
                    return true;   // vier in einer Reihe gefunden
                }
            }
        }
    }
    return false;   // nirgends vier in einer Reihe
}

// ---------------------------------------------------------------------------
// Prüft genau eine Reihe: Startfeld (row, col), dann WIN_LENGTH - 1 Schritte
// in Richtung (rowStep, colStep). Jedes Feld muss im Spielfeld liegen UND
// das Symbol enthalten. Sobald eins davon nicht stimmt -> false.
// ---------------------------------------------------------------------------
bool Board::hasLineFrom(int row, int col, int rowStep, int colStep, char symbol) const {
    for (int i = 0; i < WIN_LENGTH; ++i) {
        int r = row + i * rowStep;
        int c = col + i * colStep;

        // Außerhalb des Spielfelds? Dann kann hier keine Viererreihe sein.
        // (Diese Prüfung verhindert auch einen Zugriff außerhalb des Vektors.)
        if (r < 0 || r >= rows || c < 0 || c >= columns) {
            return false;
        }
        if (grid[r][c] != symbol) {
            return false;
        }
    }
    return true;
}

int Board::getRows() const {
    return rows;
}

int Board::getColumns() const {
    return columns;
}
