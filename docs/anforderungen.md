# Anforderungen und Architektur

Meilenstein Oktober (29.10.2026): „Anforderungen und Architektur dokumentiert“.
Quelle: Aufgabenblatt 51, Programmiertechnik 2026/2027.

## 1 Fachliche Anforderungen

| Nr. | Anforderung | Umgesetzt in | Meilenstein | Status |
|---|---|---|---|---|
| A1 | Hauptmenü führt verständlich durch alle Funktionen | `Game::showMenu`, `Game::handleChoice` | Okt | erledigt |
| A2 | Spieleranzahl (2–4) und Namen werden vor Spielbeginn erfasst | `Game::choosePlayerCount`, `Game::enterPlayerNames`, `Game::startNewGame` | Nov | erledigt |
| A3 | Grundversion: zwei menschliche Spieler | `Game::playRound` | Nov | erledigt |
| A4 | Pro zusätzlichem Spieler +2 Reihen und +2 Spalten | `Board::columnsFor`, `Board::rowsFor` | Nov (vorgezogen) | erledigt |
| A5 | Ungültige Eingaben werden erkannt | `Input::readInt`, `Input::readNonEmpty`, `Board::placeToken` | Nov | erledigt |
| A6 | Unentschieden wird erkannt | `Board::isFull`, `Game::playRound` | Dez | erledigt |
| A7 | Gewinn (4 in einer Reihe: horizontal, vertikal, diagonal) wird erkannt | `Board::checkWin`, `Board::hasLineFrom` | Dez | erledigt |
| A8 | Spielstand speichern und laden (Textdatei, mit Prüfung) | geplant: Klasse `SaveGame` | Jan | offen |
| A9 | Highscore nach Siegen absteigend, bei Gleichstand alphabetisch | geplant: Klasse `Highscore` | Jan | offen |
| A10 | Versionierung in GitHub (Struktur, Commits, Branches, Tags) | Repository `vier-gewinnt-cpp` | laufend | in Arbeit |
| A11 | KI-Prompts gesammelt und dokumentiert | `docs/ki-prompts.md` | laufend | in Arbeit |

## 2 Nicht-funktionale Anforderungen

- Konsequent objektorientiert, jede Klasse mit einer klaren Verantwortung
- Kompiliert ohne Fehler und Warnungen (`-Wall -Wextra -pedantic`)
- Kein Absturz bei Fehleingaben oder Dateifehlern
- Feldgröße wird an EINER Stelle berechnet (keine doppelte Spiellogik)
- Code ist sinnvoll kommentiert

## 3 Architektur

### Klassendiagramm (vereinfacht)

```
+-------------------------+         +-----------------------------+
|          Game           |         |           Player            |
+-------------------------+  1   *  +-----------------------------+
| - playerCount : int     |-------->| - name   : string           |
| - playerCountChosen     |         | - symbol : char             |
| - players : vector      |         | - wins   : int              |
+-------------------------+         +-----------------------------+
| + run()                 |         | + getName() / getSymbol()   |
| - showMenu()            |         | + getWins() / addWin()      |
| - startNewGame()        |         +-----------------------------+
| - choosePlayerCount()   |
| - enterPlayerNames()    |  erzeugt +-----------------------------+
| - playRound()           |--------->|           Board             |
+-------------------------+          +-----------------------------+
            |                        | - rows, columns : int       |
            | benutzt                | - grid : vector<vector<char>>|
            v                        +-----------------------------+
+-------------------------+          | + columnsFor() / rowsFor()  |
|     Input (namespace)   |          | + placeToken(col, symbol)   |
+-------------------------+          | + display()                 |
| + readInt(min, max)     |          | + isColumnFull() / isFull() |
| + readNonEmpty()        |          | + checkWin(symbol)          |
+-------------------------+          +-----------------------------+
```

### Verantwortlichkeiten

| Baustein | Verantwortung | Kennt |
|---|---|---|
| `main` | Startpunkt, Sicherheitsnetz für Ausnahmen | `Game` |
| `Game` | Menü, Spielerverwaltung, Spielablauf, Zugwechsel | `Player`, `Board`, `Input` |
| `Player` | Daten eines Spielers | – |
| `Board` | Spielfeld und Spielregeln am Feld | – |
| `Input` | sichere Tastatureingabe | – |

`Player`, `Board` und `Input` kennen sich gegenseitig nicht. Dadurch kann jede
Klasse einzeln getestet werden (siehe `tests/test_board.cpp`).

### Ablauf eines Spiels

```
main() -> Game::run() -> Hauptmenü
   1 -> startNewGame()
          fehlt Anzahl?  -> choosePlayerCount()
          fehlen Namen?  -> enterPlayerNames()
          playRound():
            Board board(playerCount)
            Schleife:
              board.display()
              Spalte lesen (0 = Abbruch)
              board.placeToken() == false  -> gleicher Spieler nochmal
              board.checkWin(symbol)       -> Sieger melden, addWin(), Ende
              board.isFull()               -> Unentschieden, Ende
              current = (current + 1) % playerCount
   0 -> Programmende
```

### Gewinnprüfung (umgesetzt im Dezember)

`Board::checkWin(char symbol) const` prüft ab jedem Feld mit diesem Symbol vier Richtungen
mit der Hilfsmethode `hasLineFrom(row, col, rowStep, colStep, symbol)`:

| Richtung | rowStep | colStep | Bedeutung |
|---|---|---|---|
| rechts | 0 | +1 | waagrecht |
| unten | +1 | 0 | senkrecht |
| rechts unten | +1 | +1 | Diagonale fallend `\` |
| links unten | +1 | −1 | Diagonale steigend `/` |

`hasLineFrom` bricht ab, sobald ein Feld außerhalb des Spielfelds liegt oder ein anderes
Symbol enthält. Die Länge steht zentral in `Board::WIN_LENGTH = 4`.

In `Game::playRound` wird nach jedem gesetzten Stein ZUERST auf Gewinn und DANN auf ein
volles Feld geprüft, damit ein Sieg mit dem letzten freien Feld als Sieg zählt.

### Geplante Erweiterungen

- **Januar:** Klasse `SaveGame` (Textdatei mit Formatversion, Spieleranzahl, Namen, Symbolen,
  aktuellem Spieler, Feldgröße, Zellen; Prüfung beim Laden) und Klasse `Highscore`
  (Datei `data/highscore.txt`, Sortierung nach Siegen, dann alphabetisch).
