#include <stdio.h>
#include "config.h"
#include <string.h>
#include <ctype.h>      // für isspace() (Leerzeichen erkennen)
#include <stdlib.h>

// Diese Funktion soll die Konfigurationsdatei einlesen.
// filename ist der Dateiname, z.B. "client.conf".
//
// Rückgabewerte:
// 0 = Datei konnte erfolgreich geöffnet und gelesen werden
// 1 = Datei konnte nicht geöffnet werden
//
// Später sollen hier auch die Einstellungen in struct Config gespeichert werden.
int readConfig(const char *filename, struct Config *config) {
    
    // Versucht, die angegebene Datei zu öffnen.
    // "r" bedeutet read (Lesen).
    //
    // FILE *file ist ein Zeiger, über den wir auf die geöffnete Datei zugreifen.
    FILE *file = fopen(filename, "r");

    // Wenn fopen() die Datei nicht öffnen konnte, gibt es NULL zurück.
    if (file == NULL) {
        perror("Fehler beim Oeffnen der Konfigurationsdatei");
        return 1;
    }

    char zeile[256];

    // fgets() liest jeweils eine Zeile aus der Datei.

    // zeile: Speicherort für den eingelesenen Text
    // sizeof(zeile): Größe unseres Puffers in Bytes
    // file: die Datei, aus der gelesen werden soll
    // fgets() liefert NULL zurück, wenn keine weitere Zeile gelesen werden kann
    // oder ein Lesefehler auftritt.
    // Die Schleife läuft deshalb, solange fgets() nicht NULL zurückgibt.
    while (fgets(zeile, sizeof(zeile), file) != NULL) {

        // Suche innerhalb der aktuellen Zeile nach dem Gleichheitszeichen '='.
        // strchr() liefert einen Zeiger auf die Position des '=' zurück.
        char *gleich = strchr(zeile, '=');

        if (gleich == NULL) {
            continue;
        }

        // Ersetze das Gleichheitszeichen durch das String-Ende '\0'.
        // Vorher:
        // "PortNumber = 1357"
        // Nachher befinden sich im selben Array zwei getrennte Textbereiche:
        // "PortNumber " und " 1357"
        // Das '\0' markiert das Ende des ersten Strings.
        *gleich = '\0';

        // name zeigt auf den Anfang der eingelesenen Zeile.
        // Dort steht jetzt der Parametername, z.B. "PortNumber ".
        char *name = zeile;
        char *wert = gleich + 1;

        // Leerzeichen am Anfang des Parameternamens überspringen
        while (isspace((unsigned char)*name)) {
            name++;     // Zeigerposition verschieben (bis kein Leerzeichen mehr davor)
        }

        // Leerzeichen am Anfang des Wertes überspringen
        while (isspace((unsigned char)*wert)) {
            wert++;
        }

        int lenName = strlen(name);
        int lenWert = strlen(wert);

        // Leerzeichen am Ende des Namens entfernen
        while (lenName > 0 && isspace((unsigned char)name[lenName-1])) {
            name[lenName - 1] = '\0';
            lenName--;
        }

        while (lenWert > 0 && isspace((unsigned char)wert[lenWert-1])) {
            wert[lenWert - 1] = '\0';
            lenWert--;
        }

        if (strcmp(name, "Hostname") == 0) {
            snprintf(config->hostname, sizeof(config->hostname), "%s", wert);
        }

        if (strcmp(name, "PortNumber") == 0) {
            config->portNumber = atoi(wert);
        }

         if (strcmp(name, "GameKindName") == 0) {
            snprintf(config->gameKindName, sizeof(config->gameKindName), "%s", wert);
        }
    }

    fclose(file);
    if (strlen(config->hostname) == 0 ||
        config->portNumber <= 0 ||
        config->portNumber > 65535 ||
        strlen(config->gameKindName) == 0) {

        fprintf(stderr, "Fehler: Ungueltige oder fehlende Konfigurationswerte\n");
        return 1;
        }


    return 0;
}