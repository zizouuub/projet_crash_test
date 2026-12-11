#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donnee.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

void executer_year_data(FILE *fichier) {
    StatsAnnee stats[20];
    int annee = recupanne();
    int idx = annee - 2005;

    recupdonner(&stats[idx], annee, fichier);
    printf("\nAnnee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
    for (int k = 0; k < 4; k++) {
        printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
    }
}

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

    // Cas 2 : Lancement sans argument -> Menu interactif sur data.csv
    if (argc == 1) {
        int choix = 0;
        const char *nom_fichier = "data.csv";

        do {
            printf("\n==============================\n");
            printf("   MENU PRINCIPAL (%s)\n", nom_fichier);
            printf("==============================\n");
            printf("1 : YEAR_DATA  (Stats par annee)\n");
            printf("2 : AGE_DATA   (Pyramide des ages)\n");
            printf("3 : CRASH_DATA (Recherche d'accident)\n");
            printf("0 : Quitter\n");
            printf("Votre choix : ");
            choix = lire_entier();

            if (choix == 0) break;

            FILE *fichier = fopen(nom_fichier, "r");
            if (fichier == NULL) {
                printf("Erreur : placez '%s' dans le dossier ou lancez avec :\n", nom_fichier);
                printf("  %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
                return 1;
            }

            if (choix == 1) {
                executer_year_data(fichier);
            } else if (choix == 2) {
                mode_age(fichier);
            } else if (choix == 3) {
                mode_accident(fichier);
            } else {
                printf("Choix invalide.\n");
            }

            fclose(fichier);
        } while (choix != 0);

        return 0;
    }

    // Cas 3 : Mauvais nombre d'arguments
    printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
    printf("Ou sans argument pour ouvrir le menu interactif sur data.csv.\n");
    return 1;
}
