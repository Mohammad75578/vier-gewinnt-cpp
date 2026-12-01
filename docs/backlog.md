# Product Backlog und Kanban-Board

Stand: Meilenstein Dezember 2026

## Kanban-Board

| Backlog | To Do | In Arbeit | Review/Test | Erledigt |
|---|---|---|---|---|
| Handout (Feb) | Spielstand speichern (Jan) | | | Repository und Ordnerstruktur |
| Präsentation final (Feb) | Spielstand laden mit Prüfung (Jan) | | | Klassenentwurf |
| | Highscore-Datei (Jan) | | | Hauptmenü |
| | Highscore sortiert anzeigen (Jan) | | | Klasse Player |
| | | | | Klasse Board mit dynamischer Größe |
| | | | | Eingabeprüfung (Input) |
| | | | | Zugwechsel für 2–4 Spieler |
| | | | | Unentschieden bei vollem Feld |
| | | | | Gewinnprüfung waagrecht/senkrecht/diagonal |
| | | | | Siege pro Sitzung zählen |
| | | | | Tests für das Regelwerk |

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
| 9 | Unentschieden erkennen | Funktion | Dez | erledigt |
| 10 | Gewinnprüfung horizontal/vertikal/diagonal (`Board::checkWin`) | Funktion | Dez | erledigt |
| 11 | Tests und Fehlerbehandlung Regelwerk (27 automatische Tests) | Test | Dez | erledigt |
| 12 | Sieger melden und Sieg zählen (`Player::addWin`) | Funktion | Dez | erledigt |
| 13 | Spielstand speichern und laden | Funktion | Jan | offen |
| 14 | Highscore-Datei, sortierte Anzeige | Funktion | Jan | offen |
| 15 | Feature Freeze, vollständiger Funktionstest | Test | Jan | offen |
| 16 | Präsentation (10–12 Folien) | Doku | Feb | offen |
| 17 | Handout | Doku | Feb | offen |
| 18 | KI-Prompt-Sammlung vervollständigen | Doku | laufend | in Arbeit |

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
| 17.12.2026 | Gewinnprüfung, Unentschieden, Tests | erledigt |
| 28.01.2027 | 3–4 Spieler, Speichern/Laden, Highscore, Feature Freeze | offen (3–4 Spieler schon fertig) |
| 11.02.2027 | Generalprobe | offen |
| 18.02.2027 | Abschlussvorführung | offen |

## Retrospektive November

- **Gut gelaufen:** Klare Aufteilung in Klassen; Eingabeprüfung an einer Stelle gebündelt.
- **Blockiert:** Projektstart verspätet.
- **Nächste Woche besser:** Jeden Donnerstag committen und den Stand im Kanban-Board aktualisieren.

## Retrospektive Dezember

- **Gut gelaufen:** Die Gewinnprüfung funktioniert ohne Änderung für alle Feldgrößen, weil das Board die Größe kennt.
- **Gelernt:** Das alte Testspiel für „Unentschieden“ ergab plötzlich einen Sieg – Tests müssen nach neuen Regeln angepasst werden.
- **Nächstes Mal besser:** Neue Testfälle schon vor dem Programmieren aufschreiben.
