# Testfälle

Stand: Meilenstein Dezember 2026. Getestet mit g++ 13, `-std=c++17 -Wall -Wextra -pedantic` (0 Warnungen)
und Visual Studio 2022.

## Manuelle Testfälle (im Spiel)

| Nr. | Testfall | Eingabe | Erwartetes Ergebnis | Ergebnis |
|---|---|---|---|---|
| T1 | Menüauswahl außerhalb 0–6 | `9` | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T2 | Buchstaben statt Zahl | `abc` | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T3 | Leere Eingabe im Menü | Enter | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T4 | Leerer Spielername | Enter | Name wird erneut angefordert | ✅ bestanden |
| T5 | Doppelter Spielername | `Mo`, `Mo` | „Name schon vergeben“, erneute Abfrage | ✅ bestanden |
| T6 | Zug in volle Spalte | Spalte `1` füllen, dann nochmal `1` | Keine Änderung am Feld, derselbe Spieler wählt erneut | ✅ bestanden |
| T7 | Spalte außerhalb des Feldes | `8` bei 7 Spalten | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T8 | 2 Spieler – Feldgröße | Spieleranzahl `2` | 7 Spalten × 6 Reihen | ✅ bestanden |
| T9 | 3 Spieler – Feldgröße | Spieleranzahl `3` | 9 Spalten × 8 Reihen | ✅ bestanden |
| T10 | 4 Spieler – Feldgröße | Spieleranzahl `4` | 11 Spalten × 10 Reihen | ✅ bestanden |
| T11 | Zugwechsel 4 Spieler | 6 Züge | Reihenfolge A, B, C, D, A, B | ✅ bestanden |
| T12 | Volles Feld ohne Gewinn | 42 Züge, siehe unten | „Unentschieden“, zurück zum Menü | ✅ bestanden |
| T13 | Spielstart ohne Einstellungen | Menü `1` | Erst Spieleranzahl, dann Namen abfragen | ✅ bestanden |
| T14 | Spiel abbrechen | Spalte `0` | Zurück zum Hauptmenü | ✅ bestanden |
| T15 | Eingabe beendet (Strg+Z/Strg+D) | EOF | Programm endet sauber, kein Absturz | ✅ bestanden |
| T16 | Vier waagrecht | `1 1 2 2 3 3 4` | „Mo (X) hat gewonnen!“, zurück zum Menü | ✅ bestanden |
| T17 | Vier senkrecht | `1 2 1 2 1 2 1` | X gewinnt in Spalte 1 | ✅ bestanden |
| T18 | Vier diagonal steigend `/` | `1 2 2 3 3 4 3 4 4 7 4` | X gewinnt diagonal | ✅ bestanden |
| T19 | Sieg mit 4 Spielern (11 × 10) | Spalten `1 2 3 4` viermal, dann `1` | Spieler A gewinnt senkrecht | ✅ bestanden |
| T20 | Sieg wird gezählt | nach T16 ins Menü | Statuszeile „Mo (X): 1 Sieg“ | ✅ bestanden |
| T21 | Drei in einer Reihe | `1 1 2 2 3` | Kein Gewinn, Spiel läuft weiter | ✅ bestanden |

**Zugfolge für T12 (Unentschieden, 2 Spieler):**
`7 5 7 3 4 1 1 3 2 7 7 3 5 7 5 6 4 7 2 6 2 4 1 6 3 2 3 1 3 4 6 5 2 2 5 4 6 5 4 6 1 1`

Hinweis: Das frühere Testspiel (Spalte für Spalte auffüllen) endet seit der Gewinnprüfung
mit einem Sieg in der untersten Reihe und war deshalb kein gültiges Unentschieden mehr.

## Automatische Tests (`tests/test_board.cpp`)

Eigenes Testprogramm ohne Tastatureingabe für die Klassen `Board` und `Player`:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_board.cpp src/Board.cpp src/Player.cpp -o test_board
./test_board
```

Visual Studio (Developer Command Prompt):

```
cl /std:c++17 /EHsc /utf-8 /Iinclude tests\test_board.cpp src\Board.cpp src\Player.cpp /Fe:test_board.exe
test_board.exe
```

Ergebnis am 01.12.2026: **27 bestanden, 0 fehlgeschlagen**

| Bereich | Getestet |
|---|---|
| Feldgröße | 2/3/4 Spieler, ungültige Spieleranzahl (5) |
| Stein einwerfen | leere Spalte, Spalte −1 und 7, volle Spalte |
| Unentschieden | 42 Steine → Feld voll; echtes Unentschieden ohne Viererreihe |
| Gewinn | leeres Feld, 3 vs. 4 waagrecht, senkrecht am Rand, beide Diagonalen, unterbrochene Reihe, falsches Symbol, 11 × 10 am rechten Rand und in der obersten Reihe |
| Player | Name/Symbol, Start mit 0 Siegen, addWin |

## Noch offen (Meilenstein Januar)

| Testfall | Meilenstein |
|---|---|
| Speichern und Laden → gleicher Zustand | Januar |
| Fehlende oder beschädigte Datei → Fehlermeldung, kein Absturz | Januar |
| Sieg → Highscore-Datei +1 | Januar |
| Gleiche Siegzahl → stabile Sortierung | Januar |
