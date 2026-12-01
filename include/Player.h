// ============================================================================
// Datei:    Player.h
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Deklaration der Klasse Player.
//
// Verantwortung der Klasse Player:
//   Ein Player-Objekt steht für EINEN Spieler. Es speichert
//     - den Namen des Spielers,
//     - das Symbol (Spielstein), mit dem er spielt (z. B. 'X' oder 'O'),
//     - die Anzahl seiner gewonnenen Spiele (wird später für den Highscore
//       gebraucht, Meilenstein Januar).
//
//   Die Attribute sind private (Kapselung). Von außen kann man sie nur über
//   die öffentlichen Methoden lesen bzw. ändern.
// ============================================================================

#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
private:
    std::string name;   // Name des Spielers, z. B. "Mo"
    char symbol;        // Spielstein des Spielers, z. B. 'X'
    int wins = 0;       // Anzahl gewonnener Spiele (für den späteren Highscore)

public:
    // Konstruktor: legt einen Spieler mit Namen und Symbol an.
    Player(const std::string& name, char symbol);

    // Getter: geben die Werte zurück, ändern aber nichts (daher "const").
    const std::string& getName() const;
    char getSymbol() const;
    int getWins() const;

    // Erhöht die Anzahl der Siege um genau 1.
    void addWin();
};

#endif // PLAYER_H
