//range tout c'est n'importe comment
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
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
void recupdonner(StatsAnnee* case, int annee, FILE* fichier) {
    if(case == NULL) {
        exit("5");
    }
    case->annee = annee;

}

