//range tout c'est n'importe comment
#include "year_data.h"

int choix_du_traitement() {
    char choix[10];
    int val = -1;

    printf("\n=== CHOIX DU TRAITEMENT ===\n");
    printf("1. YEAR_DATA\n");
    printf("2. AGE_DATA\n");
    printf("3. CRASH_DATA\n");
    printf("0. Quitter\n");
    printf("Votre choix : ");

    if (fgets(choix, sizeof(choix), stdin) == NULL) {
        return 0;
    }

    choix[strcspn(choix, "\n")] = '\0'; // pour enlever retour a la ligne et fin de mot l'ordi il est con un peu

    if (strcmp(choix, "0") == 0) {
        return 0;
    }

    val = atoi(choix);
    if (val >= 1 && val <= 3) {
        return val;
    }

    printf("Choix invalide, recommence.\n");
    return choix_du_traitement();
}

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");
    scanf("%d", &tmp);
    if (tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; // <-- MODIFIE (avant : 4096)
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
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
int main(void) {
    int mode = choix_du_traitement();
    printf("Mode choisi : %d\n", mode);

    if( mode == 1) {
        int anne = 0;
        StatsAnnee stats[20];
        anne = recupanne();

        FILE *fichier = fopen("cy_crash_tech_small2_shuffled.csv", "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier.\n");
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    }
    return 0;
}
