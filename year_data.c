#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee *casetr, int annee, FILE *fichier) {
    if (casetr == NULL || fichier == NULL) {
        exit(5);
    }

    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[256];
    char champ[32];

    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }

    rewind(fichier);

    // On saute la premiere ligne (en-tetes)
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int i = 0;
        int j = 0;

        // Lecture de l'annee (colonne 0)
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            // On avance jusqu'a la colonne gravite (5 points-virgules)
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
