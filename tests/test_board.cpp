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

    // ---- Gewinnprüfung (Meilenstein Dezember) ----
    // Spalten werden hier 0-basiert angegeben (0 = Spalte 1 im Spiel).
    {
        Board b(2);
        check(!b.checkWin('X'), "Leeres Feld -> kein Gewinn");
    }
    {
        Board b(2);
        b.placeToken(0, 'X'); b.placeToken(1, 'X'); b.placeToken(2, 'X');
        check(!b.checkWin('X'), "3 waagrecht -> noch kein Gewinn");
        b.placeToken(3, 'X');
        check(b.checkWin('X'), "4 waagrecht -> Gewinn");
        check(!b.checkWin('O'), "Gewinn zaehlt nur fuer das richtige Symbol");
    }
    {
        Board b(2);
        for (int i = 0; i < 4; ++i) b.placeToken(6, 'O');
        check(b.checkWin('O'), "4 senkrecht (rechter Rand) -> Gewinn");
    }
    {
        // Diagonal steigend /  : Spalte 0 hat 1 Stein, Spalte 1 hat 2, ...
        Board b(2);
        b.placeToken(0, 'X');
        b.placeToken(1, 'O'); b.placeToken(1, 'X');
        b.placeToken(2, 'O'); b.placeToken(2, 'O'); b.placeToken(2, 'X');
        b.placeToken(3, 'O'); b.placeToken(3, 'O'); b.placeToken(3, 'O');
        check(!b.checkWin('X'), "3 diagonal steigend -> noch kein Gewinn");
        b.placeToken(3, 'X');
        check(b.checkWin('X'), "4 diagonal steigend (/) -> Gewinn");
    }
    {
        // Diagonal fallend \  : Spiegelbild, Spalte 6 hat 1 Stein, Spalte 5 hat 2, ...
        Board b(2);
        b.placeToken(6, 'O');
        b.placeToken(5, 'X'); b.placeToken(5, 'O');
        b.placeToken(4, 'X'); b.placeToken(4, 'X'); b.placeToken(4, 'O');
        b.placeToken(3, 'X'); b.placeToken(3, 'X'); b.placeToken(3, 'X'); b.placeToken(3, 'O');
        check(b.checkWin('O'), "4 diagonal fallend (\\) -> Gewinn");
    }
    {
        Board b(2);
        b.placeToken(0, 'X'); b.placeToken(1, 'X'); b.placeToken(2, 'O');
        b.placeToken(3, 'X'); b.placeToken(4, 'X');
        check(!b.checkWin('X'), "Unterbrochene Reihe X X O X X -> kein Gewinn");
    }
    {
        Board b(4);   // 11 x 10
        for (int col = 7; col <= 10; ++col) b.placeToken(col, '@');
        check(b.checkWin('@'), "4 Spieler: waagrecht am rechten Rand -> Gewinn");
    }
    {
        Board b(4);   // 11 x 10: Spalte 0 bis ganz oben fuellen, oben 4x '#'
        for (int i = 0; i < 6; ++i) b.placeToken(0, (i % 2 == 0) ? 'X' : 'O');
        for (int i = 0; i < 4; ++i) b.placeToken(0, '#');
        check(b.checkWin('#'), "4 Spieler: senkrecht in der obersten Reihe -> Gewinn");
        check(b.isColumnFull(0), "Spalte 0 auf dem 11x10-Feld ist nach 10 Steinen voll");
    }

    {
        // Volles Feld OHNE Viererreihe: diese 42 Züge (Spalten 1-7, X und O
        // abwechselnd) ergeben ein echtes Unentschieden.
        const int moves[42] = {7,5,7,3,4,1,1,3,2,7,7,3,5,7,5,6,4,7,2,6,2,
                               4,1,6,3,2,3,1,3,4,6,5,2,2,5,4,6,5,4,6,1,1};
        Board b(2);
        for (int i = 0; i < 42; ++i) {
            b.placeToken(moves[i] - 1, (i % 2 == 0) ? 'X' : 'O');
        }
        check(b.isFull() && !b.checkWin('X') && !b.checkWin('O'),
              "Volles Feld ohne Viererreihe -> Unentschieden, kein Gewinner");
    }

    // ---- Player ----
    Player p("Mo", 'X');
    check(p.getName() == "Mo" && p.getSymbol() == 'X', "Player speichert Name und Symbol");
    check(p.getWins() == 0, "Player startet mit 0 Siegen");
    p.addWin();
    check(p.getWins() == 1, "addWin erhoeht genau um 1");

    std::cout << '\n' << passed << " bestanden, " << failed << " fehlgeschlagen\n";
    return failed == 0 ? 0 : 1;   // Rückgabe 1 = mindestens ein Test fehlgeschlagen
}
