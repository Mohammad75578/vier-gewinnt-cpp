// ============================================================================
// Datei:    test_board.cpp
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Automatische Tests für die Klassen Board und Player.
//
// Diese Datei ist ein EIGENES kleines Programm (nicht Teil des Spiels).
// Es prüft die Spiellogik ohne Tastatureingabe und meldet für jeden Test
// "OK" oder "FEHLER". Am Ende steht, wie viele Tests bestanden sind.
//
// Kompilieren und starten (im Projektordner):
//   g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_board.cpp src/Board.cpp src/Player.cpp -o test_board
//   ./test_board
// ============================================================================

#include <iostream>
#include <stdexcept>
#include <string>

#include "Board.h"
#include "Player.h"

namespace {
    int passed = 0;
    int failed = 0;

    // Kleine Hilfsfunktion: wertet eine Bedingung aus und zählt mit.
    void check(bool condition, const std::string& testName) {
        if (condition) {
            ++passed;
            std::cout << "  OK      " << testName << '\n';
        } else {
            ++failed;
            std::cout << "  FEHLER  " << testName << '\n';
        }
    }
}

int main() {
    std::cout << "Tests fuer Board und Player\n\n";

    // ---- Spielfeldgröße (Aufgabenblatt Abschnitt 3) ----
    check(Board(2).getColumns() == 7  && Board(2).getRows() == 6,  "2 Spieler -> 7 x 6");
    check(Board(3).getColumns() == 9  && Board(3).getRows() == 8,  "3 Spieler -> 9 x 8");
    check(Board(4).getColumns() == 11 && Board(4).getRows() == 10, "4 Spieler -> 11 x 10");

    // ---- Ungültige Spieleranzahl wird abgelehnt ----
    bool thrown = false;
    try { Board b(5); } catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "5 Spieler -> Fehler (invalid_argument)");

    // ---- Stein einwerfen ----
    Board board(2);
    check(board.placeToken(0, 'X'), "Stein in leere Spalte setzen");
    check(!board.placeToken(-1, 'X'), "Spalte -1 wird abgelehnt");
    check(!board.placeToken(7, 'X'), "Spalte 7 (ausserhalb) wird abgelehnt");

    // ---- Volle Spalte ----
    for (int i = 0; i < 5; ++i) {
        board.placeToken(0, 'O');   // Spalte 0 hat jetzt 6 Steine
    }
    check(board.isColumnFull(0), "Spalte nach 6 Steinen voll");
    check(!board.placeToken(0, 'X'), "Zug in volle Spalte wird abgelehnt");
    check(!board.isFull(), "Feld ist noch nicht komplett voll");

    // ---- Volles Feld (Unentschieden) ----
    Board full(2);
    for (int col = 0; col < full.getColumns(); ++col) {
        for (int row = 0; row < full.getRows(); ++row) {
            full.placeToken(col, (row % 2 == 0) ? 'X' : 'O');
        }
    }
    check(full.isFull(), "42 Steine -> Feld voll (Unentschieden)");

    // ---- Player ----
    Player p("Mo", 'X');
    check(p.getName() == "Mo" && p.getSymbol() == 'X', "Player speichert Name und Symbol");
    check(p.getWins() == 0, "Player startet mit 0 Siegen");
    p.addWin();
    check(p.getWins() == 1, "addWin erhoeht genau um 1");

    std::cout << '\n' << passed << " bestanden, " << failed << " fehlgeschlagen\n";
    return failed == 0 ? 0 : 1;   // Rückgabe 1 = mindestens ein Test fehlgeschlagen
}
