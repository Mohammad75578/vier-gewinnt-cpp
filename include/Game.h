// ============================================================================
// Datei:    Game.h
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Deklaration der Klasse Game (Spielsteuerung).
//
// Verantwortung der Klasse Game:
//   Game ist die "Steuerzentrale" des Programms. Sie
//     - zeigt das Hauptmenü an und reagiert auf die Auswahl,
//     - verwaltet die Spieleranzahl (2 bis 4) und die Spieler (Player),
//     - startet ein Spiel und steuert den Ablauf der Züge (Zugwechsel),
//     - erzeugt dafür ein Board in passender Größe.
//
//   Zusammenspiel der Klassen:
//     main()  ->  Game::run()  ->  Menü
//                                  ├─ Spieleranzahl / Namen -> Player-Objekte
//                                  └─ Neues Spiel -> Board + Zugschleife
//
// Stand: Meilenstein Dezember (vollständiges Regelwerk: Gewinn und
//   Unentschieden werden erkannt, Siege werden pro Sitzung gezählt).
//   Menüpunkte 4 (Speichern), 5 (Laden) und 6 (Highscore) sind schon im Menü
//   sichtbar, werden aber erst im Januar-Meilenstein umgesetzt.
// ============================================================================

#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>

#include "Player.h"

class Game {
public:
    Game();

    // Startet das Programm: Hauptmenü in einer Schleife bis "0 Beenden".
    void run();

private:
    // Symbole der Spieler in fester Reihenfolge (Spieler 1 = 'X' usw.)
    static constexpr char SYMBOLS[4] = {'X', 'O', '#', '@'};

    int playerCount;              // aktuell gewählte Spieleranzahl (2-4)
    bool playerCountChosen;       // wurde die Anzahl schon festgelegt?
    std::vector<Player> players;  // die Spieler; leer = noch keine Namen

    // ---- Menü ----
    void showMenu() const;
    void handleChoice(int choice);

    // ---- Menüfunktionen ----
    void startNewGame();          // Menüpunkt 1
    void choosePlayerCount();     // Menüpunkt 2
    void enterPlayerNames();      // Menüpunkt 3
    void notYetAvailable(const std::string& feature) const;  // 4, 5, 6

    // ---- Spielablauf ----
    void playRound();             // eine komplette Partie mit Zugwechsel

    // true, wenn der Name schon von einem anderen Spieler benutzt wird.
    bool isNameTaken(const std::string& name) const;
};

#endif // GAME_H
