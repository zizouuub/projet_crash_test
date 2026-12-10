#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donnee.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    FILE *fichier = fopen(argv[2], "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int annee = recupanne();
        int idx = annee - 2005;
        recupdonner(&stats[idx], annee, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        mode_age(fichier);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        mode_accident(fichier);
    } else {
        printf("Erreur : mode inconnu %s\n", argv[1]);
        fclose(fichier);
        return 1;
    }

    fclose(fichier);
    return 0;
}
