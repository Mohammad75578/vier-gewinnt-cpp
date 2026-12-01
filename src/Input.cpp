// ============================================================================
// Datei:    Input.cpp
// Zweck:    Implementierung der sicheren Eingabefunktionen (siehe Input.h).
// ============================================================================

#include "Input.h"

#include <cctype>     // std::isdigit, std::isspace
#include <cstdlib>    // std::exit
#include <iostream>

namespace {
    // -----------------------------------------------------------------------
    // Interne Hilfsfunktionen (nur in dieser Datei sichtbar).
    // -----------------------------------------------------------------------

    // Liest eine Zeile. Wird die Eingabe beendet (z. B. Strg+Z / Strg+D),
    // beendet sich das Programm sauber statt endlos weiterzufragen.
    std::string readLine() {
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cout << "\nEingabe beendet. Programm wird geschlossen.\n";
            std::exit(0);
        }
        return line;
    }

    // Entfernt Leerzeichen/Tabs am Anfang und am Ende eines Textes.
    std::string trim(const std::string& text) {
        std::size_t start = 0;
        while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
            ++start;
        }
        std::size_t end = text.size();
        while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
            --end;
        }
        return text.substr(start, end - start);
    }

    // Prüft, ob ein Text nur aus Ziffern besteht (z. B. "12" ja, "1a" nein).
    bool isNumber(const std::string& text) {
        if (text.empty() || text.size() > 6) {   // > 6 Ziffern: sicher ungültig
            return false;
        }
        for (char c : text) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }
}

namespace Input {

    int readInt(const std::string& prompt, int min, int max) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());

            // 1) Ist es überhaupt eine Zahl?
            if (!isNumber(text)) {
                std::cout << "Ungueltige Eingabe. Bitte eine Zahl von "
                          << min << " bis " << max << " eingeben.\n";
                continue;   // erneute Abfrage
            }

            // 2) Liegt die Zahl im erlaubten Bereich?
            int value = std::stoi(text);
            if (value < min || value > max) {
                std::cout << "Die Zahl muss zwischen " << min << " und "
                          << max << " liegen.\n";
                continue;   // erneute Abfrage
            }

            return value;   // gültige Eingabe
        }
    }

    std::string readNonEmpty(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string text = trim(readLine());
            if (!text.empty()) {
                return text;
            }
            std::cout << "Die Eingabe darf nicht leer sein.\n";
        }
    }

}
