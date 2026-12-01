# Testfälle

Stand: Meilenstein November 2026. Getestet mit g++ 13, `-std=c++17 -Wall -Wextra -pedantic` (0 Warnungen).

| Nr. | Testfall | Eingabe | Erwartetes Ergebnis | Ergebnis |
|---|---|---|---|---|
| T1 | Menüauswahl außerhalb 0–6 | `9` | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T2 | Buchstaben statt Zahl | `abc` | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T3 | Leere Eingabe im Menü | Enter | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T4 | Leerer Spielername | Enter | Name wird erneut angefordert | ✅ bestanden |
| T5 | Doppelter Spielername | `Mo`, `Mo` | „Name schon vergeben“, erneute Abfrage | ✅ bestanden |
| T6 | Zug in volle Spalte | 7× Spalte `1` | Keine Änderung am Feld, derselbe Spieler wählt erneut | ✅ bestanden |
| T7 | Spalte außerhalb des Feldes | `8` bei 7 Spalten | Eingabe abgelehnt, erneute Abfrage | ✅ bestanden |
| T8 | 2 Spieler – Feldgröße | Spieleranzahl `2` | 7 Spalten × 6 Reihen | ✅ bestanden |
| T9 | 3 Spieler – Feldgröße | Spieleranzahl `3` | 9 Spalten × 8 Reihen | ✅ bestanden |
| T10 | 4 Spieler – Feldgröße | Spieleranzahl `4` | 11 Spalten × 10 Reihen | ✅ bestanden |
| T11 | Zugwechsel 4 Spieler | 6 Züge | Reihenfolge A, B, C, D, A, B | ✅ bestanden |
| T12 | Volles Feld ohne Gewinn | 42 Züge (7×6) | „Unentschieden“, zurück zum Menü | ✅ bestanden |
| T13 | Spielstart ohne Einstellungen | Menü `1` | Erst Spieleranzahl, dann Namen abfragen | ✅ bestanden |
| T14 | Spiel abbrechen | Spalte `0` | Zurück zum Hauptmenü | ✅ bestanden |
| T15 | Eingabe beendet (Strg+Z/Strg+D) | EOF | Programm endet sauber, kein Absturz | ✅ bestanden |

## Automatische Tests (`tests/test_board.cpp`)

Eigenes Testprogramm ohne Tastatureingabe für die Klassen `Board` und `Player`:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_board.cpp src/Board.cpp src/Player.cpp -o test_board
./test_board
```

Ergebnis am 01.12.2026: **14 bestanden, 0 fehlgeschlagen** (Feldgrößen 2/3/4 Spieler,
ungültige Spieleranzahl, ungültige Spalten, volle Spalte, volles Feld, Player-Daten, addWin).

## Noch offen (spätere Meilensteine)

| Testfall | Meilenstein |
|---|---|
| Vier horizontal/vertikal/diagonal → Gewinn erkannt | Dezember |
| Speichern und Laden → gleicher Zustand | Januar |
| Fehlende oder beschädigte Datei → Fehlermeldung, kein Absturz | Januar |
| Sieg → Highscore +1 | Januar |
| Gleiche Siegzahl → stabile Sortierung | Januar |
