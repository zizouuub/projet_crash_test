#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donnee.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc, char *argv[]) {
    // Cas 1 : Lancement en ligne de commande (ex: ./prog CRASH_DATA data.csv)
    if (argc == 3) {
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("Erreur : impossible d'ouvrir le fichier '%s'\n", argv[2]);
            return 1;
        }

        if (strcmp(argv[1], "YEAR_DATA") == 0) {
            executer_year_data(fichier);
        } else if (strcmp(argv[1], "AGE_DATA") == 0) {
            mode_age(fichier);
        } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
            mode_accident(fichier);
        } else {
            printf("Erreur : mode inconnu '%s'\n", argv[1]);
            printf("Modes valides : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
            fclose(fichier);
            return 1;
        }

        fclose(fichier);
        return 0;
    }
    // pas bon nombre d'arguments
    printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
    return 1;
}
