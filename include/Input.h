// ============================================================================
// Datei:    Input.h
// Projekt:  Vier gewinnt (C++), Aufgabenblatt 51, Programmiertechnik
// Zweck:    Hilfsfunktionen für SICHERE Benutzereingaben.
//
// Verantwortung:
//   Alle Eingaben von der Tastatur laufen über diese Funktionen. So wird die
//   Eingabeprüfung nur EINMAL programmiert und überall wiederverwendet.
//     - readInt:      liest eine ganze Zahl in einem erlaubten Bereich.
//                     Buchstaben, leere Eingaben oder Zahlen außerhalb des
//                     Bereichs werden abgelehnt -> erneute Abfrage.
//     - readNonEmpty: liest einen Text, der nicht leer sein darf
//                     (z. B. Spielernamen).
//
//   Es wird bewusst eine ganze Zeile mit std::getline gelesen und danach
//   geprüft. Dadurch kann das Programm bei Falscheingaben (z. B. "abc")
//   nicht in eine Endlosschleife oder einen Fehlerzustand von std::cin geraten.
// ============================================================================

#ifndef INPUT_H
#define INPUT_H

#include <string>

namespace Input {

    // Fragt so lange nach, bis eine Zahl zwischen min und max eingegeben wurde.
    int readInt(const std::string& prompt, int min, int max);

    // Fragt so lange nach, bis ein nicht-leerer Text eingegeben wurde.
    // Leerzeichen am Anfang/Ende werden entfernt.
    std::string readNonEmpty(const std::string& prompt);

}

#endif // INPUT_H
