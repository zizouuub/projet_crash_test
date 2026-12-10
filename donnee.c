#include "donnee.h"
#include <stdlib.h>

int lire_entete(FILE *fichier) {
    char ligne[100]; //déclare un tableau de 100
    if (fgets(ligne, 100, fichier) == NULL) { //renvoie NULL s'il n'a rien pu lire
        printf("Erreur : fichier vide ou illisible.\n");
        return 0;
    }
    return 1;
}

int lire_entier() {
    int n = 0; //recevoir le nombre tapé 
    int c = 0; //sert à lire les caractères restants sur la ligne
    if (scanf("%d", &n) != 1) { // s il ne renvoie pas 1 -> erreur
        printf("Erreur\n");
        exit(1);
    }
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
    return n;
}

int lire_donnee(FILE *fichier, Donnee *d) {
    char ligne[256];
    char vehicule[64];
    int nb_lus = 0;
    while (fgets(ligne, 256, fichier) != NULL) {
        if (ligne[0] != '\n' && ligne[0] != '\r' && ligne[0] != '\0') {
            nb_lus = sscanf(ligne, "%d;%d;%[^;];%d;%d;%d;%d;%d;%d",
                            &d->annee,
                            &d->id_accident,
                            vehicule,
                            &d->place,
                            &d->type_usager,
                            &d->gravite,
                            &d->genre,
                            &d->annee_naissance,
                            &d->motif);

            if (nb_lus == 9) {
                d->id_vehicule = atoi(vehicule);
                return 1;
            } else {
                printf("Erreur : ligne CSV mal formatee.\n");
                return 0;
            }
        }
    }

    return 0;
}

/* 
// Fonction a rajoutee car elle est utilisee dans age_data.c
// mais elle n'etait pas definie dans donnee.c.
// Elle permet de calculer l'age de la victime a partir
// de son annee de naissance et de l'annee de l'accident.

// Age au moment de l accident, -1 si inconnu
int calculer_age(Donnee d) {
    if (d.annee_naissance <= 0 || d.annee_naissance > d.annee) return -1;
    return d.annee - d.annee_naissance;
}
*/
