// ============================================================================
// Datei:    Player.cpp
// Zweck:    Implementierung der Klasse Player (siehe Player.h).
// ============================================================================

#include "Player.h"

// Konstruktor mit Initialisierungsliste:
// Die Attribute name und symbol werden direkt mit den übergebenen Werten
// belegt. wins startet automatisch bei 0 (siehe Player.h).
Player::Player(const std::string& name, char symbol)
    : name(name), symbol(symbol) {
}

// Gibt den Namen zurück (als const-Referenz, damit nichts kopiert wird).
const std::string& Player::getName() const {
    return name;
}

// Gibt das Spielsymbol zurück.
char Player::getSymbol() const {
    return symbol;
}

// Gibt die Anzahl der Siege zurück.
int Player::getWins() const {
    return wins;
}

// Zählt einen Sieg dazu.
void Player::addWin() {
    ++wins;
}
