# Vier gewinnt (C++)

Konsolenspiel „Vier gewinnt“ für 2 bis 4 Spieler, objektorientiert in C++.
Projekt im Fach Programmiertechnik (Aufgabenblatt 51), Bernd-Blindow-Schulen, ITA 9/25.

**Aktueller Stand:** Meilenstein November – spielbare Grundversion mit Menü,
dynamischem Spielfeld (2–4 Spieler), Eingabeprüfung und Zugwechsel.
Gewinnprüfung folgt im Dezember, Speichern/Laden und Highscore im Januar.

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

In Visual Studio: alle Dateien aus `src/` und `include/` zum Projekt hinzufügen,
unter *Projekteigenschaften → C/C++ → Zusätzliche Includeverzeichnisse* den Ordner
`include` eintragen und C++17 als Sprachstandard wählen.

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
| `Board` | `include/Board.h`, `src/Board.cpp` | Spielfeld, Größenberechnung, Stein einwerfen, Ausgabe, voll-Prüfung |
| `Game` | `include/Game.h`, `src/Game.cpp` | Hauptmenü, Spielerverwaltung, Spielablauf und Zugwechsel |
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

## Bekannte Einschränkungen (Stand November)

- Gewinnprüfung noch nicht umgesetzt – eine Partie endet durch Unentschieden oder Abbruch (Meilenstein Dezember).
- Speichern, Laden und Highscore sind im Menü sichtbar, aber noch ohne Funktion (Meilenstein Januar).
- Umlaute werden in der Konsole bewusst als ae/oe/ue ausgegeben, damit die Anzeige unter Windows korrekt ist.
