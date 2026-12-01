// ============================================================================
// Datei:    main.cpp
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Einstiegspunkt des Programms.
//
// main() macht absichtlich fast nichts: Es erzeugt ein Game-Objekt und
// startet es. Die gesamte Logik steckt in den Klassen (objektorientiert).
// ============================================================================

#include <exception>
#include <iostream>

#include "Game.h"

int main() {
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        // Sicherheitsnetz: unerwartete Fehler werden gemeldet statt abzustürzen.
        std::cerr << "Unerwarteter Fehler: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
