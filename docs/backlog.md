# Product Backlog und Kanban-Board

Stand: Meilenstein November 2026

## Kanban-Board

| Backlog | To Do | In Arbeit | Review/Test | Erledigt |
|---|---|---|---|---|
| Speichern/Laden (Jan) | Gewinnprüfung horizontal (Dez) | | | Repository und Ordnerstruktur |
| Highscore (Jan) | Gewinnprüfung vertikal (Dez) | | | Klassenentwurf |
| Handout (Feb) | Gewinnprüfung diagonal (Dez) | | | Hauptmenü |
| Präsentation (Feb) | Testfälle Gewinn (Dez) | | | Klasse Player |
| | | | | Klasse Board mit dynamischer Größe |
| | | | | Eingabeprüfung (Input) |
| | | | | Zugwechsel für 2–4 Spieler |
| | | | | Unentschieden bei vollem Feld |

## Product Backlog

| Nr. | Eintrag | Typ | Meilenstein | Status |
|---|---|---|---|---|
| 1 | GitHub-Repository mit Ordnerstruktur | Organisation | Okt | erledigt |
| 2 | Anforderungen und Klassenentwurf dokumentieren (`docs/anforderungen.md`) | Doku | Okt | erledigt |
| 3 | Hauptmenü mit Auswahl 0–6 | Funktion | Okt | erledigt |
| 4 | Klasse Player (Name, Symbol, Siege) | Funktion | Nov | erledigt |
| 5 | Klasse Board mit Größe nach Spieleranzahl | Funktion | Nov | erledigt |
| 6 | Stein einwerfen, volle Spalte erkennen | Funktion | Nov | erledigt |
| 7 | Eingabeprüfung für Zahlen und Namen | Funktion | Nov | erledigt |
| 8 | Zugwechsel reihum | Funktion | Nov | erledigt |
| 9 | Unentschieden erkennen | Funktion | Dez | erledigt (vorgezogen) |
| 10 | Gewinnprüfung horizontal/vertikal/diagonal | Funktion | Dez | offen |
| 11 | Tests und Fehlerbehandlung Regelwerk | Test | Dez | offen |
| 12 | Spielstand speichern und laden | Funktion | Jan | offen |
| 13 | Highscore-Datei, sortierte Anzeige | Funktion | Jan | offen |
| 14 | Feature Freeze, vollständiger Funktionstest | Test | Jan | offen |
| 15 | Präsentation (10–12 Folien) | Doku | Feb | offen |
| 16 | Handout | Doku | Feb | offen |
| 17 | KI-Prompt-Sammlung vervollständigen | Doku | laufend | in Arbeit |

## Definition of Done

- kompiliert ohne Fehler und Warnungen (`-Wall -Wextra`)
- Funktion getestet (siehe `tests/testfaelle.md`)
- sinnvoll kommentiert
- in GitHub eingecheckt
- kurz dokumentiert

## Meilensteine

| Termin | Ziel | Status |
|---|---|---|
| 29.10.2026 | Repository, Anforderungen, Architektur, Menü-Prototyp | erledigt |
| 26.11.2026 | Spielbare Zwei-Spieler-Grundversion ohne Speichern | erledigt |
| 17.12.2026 | Gewinnprüfung, Unentschieden, Tests | offen |
| 28.01.2027 | 3–4 Spieler, Speichern/Laden, Highscore, Feature Freeze | offen |
| 11.02.2027 | Generalprobe | offen |
| 18.02.2027 | Abschlussvorführung | offen |

## Retrospektive November

- **Gut gelaufen:** Klare Aufteilung in Klassen; Eingabeprüfung an einer Stelle gebündelt.
- **Blockiert:** Projektstart verspätet.
- **Nächste Woche besser:** Jeden Donnerstag committen und den Stand im Kanban-Board aktualisieren.
