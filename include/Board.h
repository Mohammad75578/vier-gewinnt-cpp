// ============================================================================
// Datei:    Board.h
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Deklaration der Klasse Board (Spielfeld).
//
// Verantwortung der Klasse Board:
//   - Das Spielfeld als 2D-Raster speichern (Zeilen x Spalten).
//   - Die Feldgröße abhängig von der Spieleranzahl ZENTRAL berechnen:
//       2 Spieler ->  7 Spalten x  6 Reihen (Grundgröße)
//       3 Spieler ->  9 Spalten x  8 Reihen
//       4 Spieler -> 11 Spalten x 10 Reihen
//     Regel: pro Spieler über 2 kommen 2 Spalten und 2 Reihen dazu.
//   - Einen Spielstein in eine Spalte "fallen lassen" (placeToken).
//   - Das Spielfeld auf der Konsole ausgeben (display).
//   - Prüfen, ob eine Spalte oder das ganze Feld voll ist.
//   - Prüfen, ob ein Spieler vier Steine in einer Reihe hat (checkWin):
//     waagrecht, senkrecht und in beiden diagonalen Richtungen.
//     (Meilenstein Dezember, 17.12.2026)
// ============================================================================

#ifndef BOARD_H
#define BOARD_H

#include <vector>

class Board {
public:
    // ---- Konstanten für die Spielfeldgröße (an EINER Stelle definiert) ----
    static constexpr int BASE_PLAYERS = 2;    // Grundversion: 2 Spieler
    static constexpr int BASE_COLUMNS = 7;    // klassische Breite
    static constexpr int BASE_ROWS    = 6;    // klassische Höhe
    static constexpr int GROWTH       = 2;    // +2 Spalten/Reihen je Zusatzspieler
    static constexpr int MIN_PLAYERS  = 2;
    static constexpr int MAX_PLAYERS  = 4;
    static constexpr char EMPTY       = '.';  // Zeichen für ein leeres Feld
    static constexpr int WIN_LENGTH   = 4;    // so viele Steine in einer Reihe gewinnen

    // Berechnet die Spaltenanzahl für eine Spieleranzahl (z. B. 4 -> 11).
    static int columnsFor(int playerCount);
    // Berechnet die Reihenanzahl für eine Spieleranzahl (z. B. 4 -> 10).
    static int rowsFor(int playerCount);

    // Konstruktor: erzeugt ein leeres Spielfeld passend zur Spieleranzahl.
    explicit Board(int playerCount);

    // Lässt einen Stein in die Spalte 'column' fallen (0-basiert!).
    // Rückgabe: true  = Stein wurde gesetzt
    //           false = Spalte ungültig oder schon voll (Feld bleibt unverändert)
    bool placeToken(int column, char symbol);

    // Gibt das Spielfeld mit Spaltennummern auf der Konsole aus.
    void display() const;

    // true, wenn in der Spalte kein Platz mehr ist.
    bool isColumnFull(int column) const;

    // true, wenn das gesamte Spielfeld voll ist (-> Unentschieden).
    bool isFull() const;

    // true, wenn 'symbol' irgendwo vier Steine in einer Reihe hat
    // (waagrecht, senkrecht oder diagonal). Gilt für jede Feldgröße.
    bool checkWin(char symbol) const;

    // Getter für die Feldgröße.
    int getRows() const;
    int getColumns() const;

private:
    int rows;                                // Anzahl Reihen
    int columns;                             // Anzahl Spalten
    std::vector<std::vector<char>> grid;     // grid[reihe][spalte], Reihe 0 = oben

    // Hilfsmethode für checkWin: Liegen ab Feld (row, col) in Richtung
    // (rowStep, colStep) vier gleiche Steine 'symbol' hintereinander?
    bool hasLineFrom(int row, int col, int rowStep, int colStep, char symbol) const;
};

#endif // BOARD_H
