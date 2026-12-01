#include fonctiion.h

int main(void) {
    int mode = choix_du_traitement();
    printf("Mode choisi : %d\n", mode);

    if( mode == 1) {
        int anne = 0;
        StatsAnnee stats[20];
        anne = recupanne();

        FILE *fichier = fopen("C:\\Users\\ibrah\\Downloads\\cy_crash_tech_small2_shuffled.csv", "r");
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
