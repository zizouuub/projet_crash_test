#include fonctiion.h

int main(void) {
    int mode = choix_du_traitement();
    printf("Mode choisi : %d\n", mode);

    if( mode == 1) {
        int anne = 0;
        StatsAnnee stats[20];
        anne = recupanne()-2005;
        
        FILE *fichier = fopen("cy_crash_tech_small2_shuffled.csv", "r");
        if (fichier == NULL) {
            printf("Erreur : impossible d'ouvrir le fichier.\n");
            return 1;
        }


        fclose(cy_crash_tech_small2_shuffled.csv);
    }
    return 0;
}
