# Vier gewinnt (C++)

Konsolenspiel „Vier gewinnt“ für 2 bis 4 Spieler, objektorientiert in C++.
Projekt im Fach Programmiertechnik (Aufgabenblatt 51), Bernd-Blindow-Schulen, ITA 9/25.

**Aktueller Stand:** Meilenstein Dezember – vollständiges Regelwerk: Menü,
dynamisches Spielfeld (2–4 Spieler), Eingabeprüfung, Zugwechsel, Gewinnprüfung
(waagrecht, senkrecht, diagonal) und Unentschieden. Speichern/Laden und Highscore folgen im Januar.

## Projektziel

- Hauptmenü, das durch alle Funktionen führt
- 2 bis 4 Spieler mit Namen
- Spielfeld wächst pro zusätzlichem Spieler um 2 Spalten und 2 Reihen
- Erkennung von Gewinn, Unentschieden und ungültigen Eingaben
- Speichern/Laden eines Spielstands und dauerhafter Highscore

## Kompilieren

Mit g++ (MinGW unter Windows, Linux oder macOS) im Projektordner:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o vier_gewinnt
```

In Visual Studio 2022: „Leeres Projekt“ anlegen, alle Dateien aus `src/` und `include/`
als vorhandene Elemente hinzufügen, unter *Projekteigenschaften → C/C++ → Zusätzliche
Includeverzeichnisse* den Ordner `include` eintragen, C++17 als Sprachstandard wählen und
unter *Befehlszeile* `/utf-8` ergänzen. Starten mit Strg + F5.

Alternativ in der „Developer Command Prompt for VS 2022“:

```
cl /std:c++17 /EHsc /utf-8 /Iinclude src\*.cpp /Fe:vier_gewinnt.exe
```

## Starten

```bash
./vier_gewinnt        # Linux / macOS / Git Bash
vier_gewinnt.exe      # Windows-Eingabeaufforderung
```

## Bedienung

```
========================================
      VIER GEWINNT - HAUPTMENUE
========================================
  1  Neues Spiel starten
  2  Anzahl der Spieler festlegen
  3  Spielernamen eingeben
  4  Spiel speichern        (ab Januar)
  5  Spiel laden            (ab Januar)
  6  Highscore anzeigen     (ab Januar)
  0  Programm beenden
```

- Bei **1** werden fehlende Spieleranzahl oder Namen zuerst abgefragt.
- Im Spiel gibt der Spieler die Spaltennummer ein (ab 1). **0** bricht das Spiel ab.
- Ist eine Spalte voll, darf derselbe Spieler erneut wählen.
- Wer zuerst vier Steine in einer Reihe hat (waagrecht, senkrecht oder diagonal), gewinnt.
  Der Sieg wird gezählt und im Hauptmenü angezeigt.
- Ist das Feld voll und niemand hat gewonnen, endet das Spiel unentschieden.

## Spielfeldgrößen

| Spieler | Spalten | Reihen |
|---|---|---|
| 2 | 7 | 6 |
| 3 | 9 | 8 |
| 4 | 11 | 10 |

Berechnet zentral in `Board::columnsFor()` und `Board::rowsFor()`.

## Klassenübersicht

| Klasse / Modul | Datei | Verantwortung |
|---|---|---|
| `Player` | `include/Player.h`, `src/Player.cpp` | Name, Symbol und Siege eines Spielers |
| `Board` | `include/Board.h`, `src/Board.cpp` | Spielfeld, Größenberechnung, Stein einwerfen, Ausgabe, voll-Prüfung, Gewinnprüfung |
| `Game` | `include/Game.h`, `src/Game.cpp` | Hauptmenü, Spielerverwaltung, Spielablauf, Zugwechsel, Sieger und Unentschieden |
| `Input` | `include/Input.h`, `src/Input.cpp` | Sichere Eingabe von Zahlen und Texten |
| `main` | `src/main.cpp` | Startpunkt: erzeugt `Game` und ruft `run()` auf |

Ausführlich mit Klassendiagramm: [`docs/anforderungen.md`](docs/anforderungen.md)

## Tests

- Manuelle Testfälle mit Ergebnis: [`tests/testfaelle.md`](tests/testfaelle.md)
- Automatische Tests für `Board` und `Player`:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_board.cpp src/Board.cpp src/Player.cpp -o test_board
./test_board
```

## Ordnerstruktur

```
src/      Quellcode (.cpp)
include/  Header (.h)
data/     Beispiel-Spielstände und Highscore (ab Januar)
docs/     Anforderungen/Architektur, Backlog, KI-Prompts, Handout
tests/    Testfälle und Testprogramm
```

## Gewinnprüfung (kurz erklärt)

`Board::checkWin(symbol)` geht jedes Feld durch. Liegt dort ein Stein des Symbols, wird von
dort aus in vier Richtungen geprüft: rechts (waagrecht), unten (senkrecht), rechts unten und
links unten (beide Diagonalen). Liegen in einer Richtung vier gleiche Steine innerhalb des
Spielfelds, ist das Spiel gewonnen. Die Gegenrichtungen sind nicht nötig, weil jede Reihe
von ihrem anderen Ende aus gefunden wird. Funktioniert für alle Feldgrößen (7×6 bis 11×10).

## Bekannte Einschränkungen (Stand Dezember)

- Speichern, Laden und Highscore sind im Menü sichtbar, aber noch ohne Funktion (Meilenstein Januar).
- Siege werden nur während einer Sitzung gezählt; nach Programmende oder bei geänderter
  Spieleranzahl gehen sie verloren (dauerhafter Highscore folgt im Januar).
- Umlaute werden in der Konsole bewusst als ae/oe/ue ausgegeben, damit die Anzeige unter Windows korrekt ist.
