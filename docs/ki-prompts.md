# KI-Prompt-Sammlung

Laut Aufgabenblatt werden alle verwendeten KI-Prompts gesammelt. Zu jedem Prompt
steht, wofür er benutzt wurde und wie das Ergebnis geprüft und angepasst wurde.

Verwendetes Werkzeug: Claude (Anthropic)
Die Prompts stehen wörtlich so da, wie ich sie geschrieben habe (mit Tippfehlern).

|Nr.|Datum|Prompt (wörtlich)|Zweck|Prüfung / Anpassung durch mich|
|-|-|-|-|-|
|1|01.12.2026|„ich muss das Projekt auf git hub hochladen erkläre mir wie“ (mit Aufgabenblatt 51 als PDF)|Anleitung für Git und GitHub|Schritte selbst ausprobiert|
|2|01.12.2026|„schreibe schritt für schritt mit Erklärung“|ausführliche Git-Anleitung||
|5|01.12.2026|„ok ich habe bis jetzt nicht mit das Projekt angefangen mache den code bis der November Meilenstein mache es mit gute Kommentare wo steht was für was zuständig ist und mache ein Präsentation dazu und erkläre mir dann wie ich es in mein GitHub repository rein mache“|Code-Grundgerüst (Player, Board, Input, Game), README, Backlog, Testfälle, Präsentation, Upload-Anleitung||
|6|01.12.2026|„prüfe wieder ob du alles wie in Arbeitsblatt gefördert ist“|Abgleich mit dem Aufgabenblatt; ergänzt: Anforderungs-/Architekturdokument, automatische Tests, Branch- und Tag-Vorgehen||
|7|01.12.2026|„ich will jetzt probieren ob alles auf git hub richtig ist wie mache ich das“|Prüfung des Repositorys; Fehler gefunden: falsche E-Mail in den Commits; Korrektur-Skript `email-korrigieren.sh`||
|8|01.12.2026|„\[meine E-Mail] das ist das mail wie mache ich es richtig schritt zu schritt“|Anleitung zum Ausführen des Korrektur-Skripts|E-Mail korrigiert (noreply-Adresse verwendet)|
|9|01.12.2026|„prüfe jetzt wieder“|erneute Prüfung des Repositorys||
|10|01.12.2026|„GITHUB Dr. Literas zum Repo Teilen: Bbs-PT-Lehrer“|Anleitung: Lehrer als Collaborator einladen|Einladung verschickt|
|11|01.12.2026|„schick mir das code ich will es testen“|Anleitung zum Kompilieren und Testen|Spiel selbst kompiliert und gestartet|
|12|01.12.2026|„ich habe vs2022 offen wie mache ich weiter“|Schritt-für-Schritt-Anleitung Projekt in Visual Studio||
|13|01.12.2026|„ich will es auf mein Laptop probieren wie kann ich das machen“|Programm auf einem zweiten Rechner starten||
|14|01.12.2026|„mache weiter bis meilstein 3“|Gewinnprüfung `Board::checkWin` (waagrecht, senkrecht, diagonal), Sieger und Siegzählung, 13 neue automatische Tests, neue Unentschieden-Zugfolge, Doku, Update-Skript||
|15|01.12.2026|Screenshot: Fehlermeldung von update.sh|Ursache: Ordner ohne `.git`; Repository neu geklont nach `Desktop\\vier-gewinnt-git`|Update danach erfolgreich ausgeführt|
|16|01.12.2026|Screenshot: GitHub nach dem Update|Prüfung des Repositorys; Prompt-Liste war nicht eingetragen → vollständige Datei||

## Wie ich die KI-Vorschläge geprüft habe

* Getestet habe ich: C++ Code habe ich selbst geprüft und auch von anderen KI Modellen testen lassen. 
* Geändert / angepasst habe ich: nichts alles hat gepasst
* Was ich bei der KI-Nutzung gelernt habe: Promts müssen verständlich sein.

