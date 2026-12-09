#include "donnee.h"
#include <stdlib.h>

int lire_entete(FILE *fichier) {
    char ligne[512]; //déclare un tableau de 512
    if (fgets(ligne, 512, fichier) == NULL) { //renvoie NULL s'il n'a rien pu lire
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
    while ((c != '\n' && c != EOF) {
        c = getchar();
    }
    return n;
}

int lire_donnee(FILE *fichier, Donnee *d) {
    char ligne[512];
    char vehicule[64];
    int nb_lus = 0;
//finir la fonction
