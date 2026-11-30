#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "config.h"

int main(int argc, char *argv[]) {
    char *gameID = NULL;
    int playerNumber = 0;

    // Standarddatei, falls kein -c angegeben
    char *configFile = "client.conf";

    printf("Anzahl Argumente: %d\n", argc);

    for (int i = 0; i < argc; i++) {
        printf("Argument %d: %s\n", i, argv[i]);

        if (strcmp(argv[i], "-g") == 0 && i + 1 < argc) {
            gameID = argv[i + 1];
        }

        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            playerNumber = atoi(argv[i + 1]);
        }

        if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            configFile = argv[i + 1];
        }

    }

    if (gameID == NULL || strlen(gameID) != 13) {
        fprintf(stderr, "Fehler: Ungueltige Game-ID\n");
        return 1;
    }

    if (playerNumber != 1 && playerNumber != 2) {
        fprintf(stderr, "Fehler: Ungueltige Spielernummer\n");
        return 1;
    }

    for (int i = 0; i < 13; i++) {
        if (!isdigit(gameID[i])) {
            fprintf(stderr, "Fehler: Ungueltige Game-ID\n");
            return 1;
        }
    }

    // Speicher für Konfiguration
    struct Config config = {0};

    // Konfigurationsdatei einlesen
    if (readConfig(configFile, &config) != 0) {
        return 1;
    }

    return 0;

}