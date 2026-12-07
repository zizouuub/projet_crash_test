#include "donnee.h"
#include <stdlib.h>

int lire_entete(FILE *fichier) {
    char ligne[512];
    if (fgets(ligne, 512, fichier) == NULL) {
        printf("Erreur : fichier vide ou illisible.\n");
        return 0;
    }
    return 1;
}

int lire_entier() {
    int n = 0;
    int c = 0;
    if (scanf("%d", &n) != 1) {
        printf("Erreur : vous devez entrer un nombre entier.\n");
        exit(1);
    }
    while ((c = getchar()) != '\n' && c != EOF) {
    }
    return n;
}

int lire_donnee(FILE *fichier, Donnee *d) {
    char ligne[512];
    char vehicule[64];
    int nb_lus = 0;
//finir la fonction
