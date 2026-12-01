// ============================================================================
// Datei:    Game.cpp
// Zweck:    Implementierung der Klasse Game (siehe Game.h).
// ============================================================================

#include "Game.h"

#include <iostream>

#include "Board.h"
#include "Input.h"

// Konstruktor: Standard ist die Grundversion mit 2 Spielern.
// playerCountChosen ist false, damit beim ersten Spielstart nachgefragt wird.
Game::Game()
    : playerCount(Board::MIN_PLAYERS), playerCountChosen(false) {
}

// ---------------------------------------------------------------------------
// Hauptschleife des Programms:
// Menü anzeigen -> Auswahl lesen -> Funktion ausführen -> wieder Menü.
// Bei Auswahl 0 endet die Schleife und damit das Programm.
// ---------------------------------------------------------------------------
void Game::run() {
    while (true) {
        showMenu();
        int choice = Input::readInt("Bitte Auswahl eingeben: ", 0, 6);
        if (choice == 0) {
            std::cout << "\nAuf Wiedersehen!\n";
            return;
        }
        handleChoice(choice);
    }
}

// Gibt das Hauptmenü aus (Aufbau wie im Aufgabenblatt, Abschnitt 2).
void Game::showMenu() const {
    std::cout << "\n========================================\n"
              << "      VIER GEWINNT - HAUPTMENUE\n"
              << "========================================\n"
              << "  1  Neues Spiel starten\n"
              << "  2  Anzahl der Spieler festlegen\n"
              << "  3  Spielernamen eingeben\n"
              << "  4  Spiel speichern\n"
              << "  5  Spiel laden\n"
              << "  6  Highscore anzeigen\n"
              << "  0  Programm beenden\n"
              << "----------------------------------------\n";

    // Kleine Statuszeile, damit man sieht, was schon eingestellt ist.
    // Seit Dezember auch mit den Siegen dieser Sitzung (dauerhafter
    // Highscore in einer Datei folgt im Januar).
    std::cout << "  Spieler: " << playerCount;
    if (players.empty()) {
        std::cout << " (noch keine Namen)\n";
    } else {
        std::cout << '\n';
        for (const Player& p : players) {
            std::cout << "    " << p.getName() << " (" << p.getSymbol() << "): "
                      << p.getWins() << (p.getWins() == 1 ? " Sieg" : " Siege") << '\n';
        }
    }
    std::cout << "----------------------------------------\n";
}

// Verteilt die Menüauswahl auf die passende Methode.
// (Die Eingabe ist schon geprüft: nur 1 bis 6 kommen hier an.)
void Game::handleChoice(int choice) {
    switch (choice) {
        case 1: startNewGame();                    break;
        case 2: choosePlayerCount();               break;
        case 3: enterPlayerNames();                break;
        case 4: notYetAvailable("Spiel speichern");   break;
        case 5: notYetAvailable("Spiel laden");       break;
        case 6: notYetAvailable("Highscore");         break;
        default: break;   // kann wegen readInt nicht vorkommen
    }
}

// ---------------------------------------------------------------------------
// Menüpunkt 1: Neues Spiel.
// Laut Aufgabenblatt: Fehlen Spieleranzahl oder Namen, werden sie ZUERST
// abgefragt. Danach beginnt die Partie.
// ---------------------------------------------------------------------------
void Game::startNewGame() {
    if (!playerCountChosen) {
        choosePlayerCount();
    }
    if (players.size() != static_cast<std::size_t>(playerCount)) {
        enterPlayerNames();
    }
    playRound();
}

// ---------------------------------------------------------------------------
// Menüpunkt 2: Spieleranzahl festlegen (2 bis 4).
// Ändert sich die Anzahl, passen die alten Namen nicht mehr -> Liste leeren.
// ---------------------------------------------------------------------------
void Game::choosePlayerCount() {
    std::cout << "\nSpielfeldgroessen:\n";
    for (int n = Board::MIN_PLAYERS; n <= Board::MAX_PLAYERS; ++n) {
        std::cout << "  " << n << " Spieler: " << Board::columnsFor(n)
                  << " Spalten x " << Board::rowsFor(n) << " Reihen\n";
    }

    int newCount = Input::readInt("Anzahl der Spieler (2-4): ",
                                  Board::MIN_PLAYERS, Board::MAX_PLAYERS);

    if (newCount != playerCount) {
        players.clear();   // Namen müssen neu eingegeben werden
    }
    playerCount = newCount;
    playerCountChosen = true;
    std::cout << "Spieleranzahl ist jetzt " << playerCount << ".\n";
}

// ---------------------------------------------------------------------------
// Menüpunkt 3: Spielernamen eingeben.
// Für jeden Spieler wird ein nicht-leerer, eindeutiger Name abgefragt.
// Eindeutig, weil der Highscore (Januar) die Siege pro Name speichert.
// ---------------------------------------------------------------------------
void Game::enterPlayerNames() {
    players.clear();
    std::cout << '\n';
    for (int i = 0; i < playerCount; ++i) {
        std::string prompt = "Name von Spieler " + std::to_string(i + 1)
                           + " (Symbol " + SYMBOLS[i] + "): ";
        std::string name;
        while (true) {
            name = Input::readNonEmpty(prompt);
            if (!isNameTaken(name)) {
                break;
            }
            std::cout << "Dieser Name ist schon vergeben.\n";
        }
        players.emplace_back(name, SYMBOLS[i]);   // neuen Player anlegen
    }
    playerCountChosen = true;
}

// Platzhalter für Funktionen aus späteren Meilensteinen.
void Game::notYetAvailable(const std::string& feature) const {
    std::cout << "\n" << feature
              << " folgt im Januar-Meilenstein (28.01.2027).\n";
}

// ---------------------------------------------------------------------------
// Eine Partie spielen.
//
// Ablauf:
//   1. Board in passender Größe für die Spieleranzahl erzeugen.
//   2. Schleife:
//        - Spielfeld anzeigen
//        - aktuellen Spieler nach einer Spalte fragen (0 = Abbruch)
//        - Stein setzen; ist die Spalte voll, darf DERSELBE Spieler neu wählen
//        - Vier in einer Reihe? -> Sieger melden, Sieg zählen, Ende
//        - Feld voll?           -> Unentschieden, Ende
//        - sonst Zugwechsel zum nächsten Spieler (reihum, auch bei 3-4 Spielern)
//
// Wichtig: Erst auf Gewinn prüfen, DANN auf volles Feld. Wer mit dem
// allerletzten freien Feld vier in eine Reihe bringt, hat gewonnen.
// ---------------------------------------------------------------------------
void Game::playRound() {
    Board board(playerCount);
    int current = 0;   // Index des Spielers, der gerade am Zug ist

    std::cout << "\nNeues Spiel: " << board.getColumns() << " Spalten x "
              << board.getRows() << " Reihen.\n";

    while (true) {
        board.display();

        // Nicht-const Referenz, weil bei einem Sieg addWin() aufgerufen wird.
        Player& player = players[current];
        std::string prompt = player.getName() + " (" + player.getSymbol()
                           + "), Spalte waehlen (1-" + std::to_string(board.getColumns())
                           + ", 0 = Abbruch): ";
        int column = Input::readInt(prompt, 0, board.getColumns());

        // 0 = Spiel abbrechen und zurück ins Hauptmenü
        if (column == 0) {
            std::cout << "Spiel abgebrochen. Zurueck zum Hauptmenue.\n";
            return;
        }

        // Benutzer zählt ab 1, das Board intern ab 0 -> column - 1
        if (!board.placeToken(column - 1, player.getSymbol())) {
            std::cout << "Spalte " << column
                      << " ist voll. Bitte eine andere Spalte waehlen.\n";
            continue;   // kein Zugwechsel, derselbe Spieler ist noch dran
        }

        // Gewinn: hat der Spieler mit diesem Stein vier in einer Reihe?
        if (board.checkWin(player.getSymbol())) {
            board.display();
            player.addWin();
            std::cout << "*** " << player.getName() << " (" << player.getSymbol()
                      << ") hat gewonnen! ***\n"
                      << "Siege von " << player.getName() << " in dieser Sitzung: "
                      << player.getWins() << '\n';
            return;   // zurück ins Hauptmenü
        }

        // Unentschieden: Feld komplett voll
        if (board.isFull()) {
            board.display();
            std::cout << "Das Spielfeld ist voll - Unentschieden!\n";
            return;
        }

        // Zugwechsel: nächster Spieler, nach dem letzten wieder Spieler 1
        current = (current + 1) % playerCount;
    }
}

// Prüft, ob ein Name bereits in der Spielerliste steht.
bool Game::isNameTaken(const std::string& name) const {
    for (const Player& p : players) {
        if (p.getName() == name) {
            return true;
        }
    }
    return false;
}
