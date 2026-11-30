#ifndef CONFIG_H
#define CONFIG_H

#define HOSTNAME "sysprak.priv.lab.nm.ifi.lmu.de"
#define PORTNUMBER 1357
#define GAMEKINDNAME "Reversi"

struct Config {
    char hostname[256];
    int portNumber;
    char gameKindName[50];
};

int readConfig(const char *filename, struct Config *config);

#endif