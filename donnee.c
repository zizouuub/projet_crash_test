#include "donnee.h"
#include <stdlib.h>

//fgets lit une ligne à la fois et cette fonction ignore l'en-tête du CSV
int lire_entete(FILE *fichier) {
    char ligne[250]; //déclare un tableau de 250 contenant temporairement l'en-tête lue
    if (fgets(ligne, 250, fichier) == NULL) { //renvoie NULL s'il aucun caractère n'a pu être lu
        printf("Erreur : fichier vide ou illisible.\n");
        exit(1);
    }
    return 1; // 1 indique que l'en-tête a été lue avec succès
}

// Lit un entier saisi au clavier et récupère les caractères restants de la ligne
int lire_entier() {
    int n = 0; //recevoir le nombre tapé 
    int c = 0; //sert à lire les caractères restants sur la ligne
    if (scanf("%d", &n) != 1) { //scanf renvoie 1 uniquement si un entier a été lu
        printf("Erreur\n");
        exit(1);
    }
    c = getchar(); // lit le premier caractère suivant l'entier
    while (c != '\n' && c != EOF) { // tant que la fin de la ligne n'est pas atteinte
        c = getchar(); 
    }
    return n; 
}

// Lit une ligne du fichier CSV, décompose ses neuf champs et retourne 1 si la ligne est valide.
int lire_donnee(FILE *fichier, Donnee *d) {
    char ligne[250];
    char vehicule[60]; 
    int nb_lus = 0; 
    while (fgets(ligne, 250, fichier) != NULL) { // lit une ligne tant que le fichier n'est pas fini
        if (ligne[0] != '\n' && ligne[0] != '\r' && ligne[0] != '\0') { // ignore les lignes vides
            // sscanf découpe les neuf champs séparés par des points-virgules
            nb_lus = sscanf(ligne, "%d;%d;%59[^;];%d;%d;%d;%d;%d;%d", &d->annee, &d->id_accident,
                            vehicule, &d->place, &d->type_usager, &d->gravite, &d->genre, &d->annee_naissance,  &d->motif); //59 caractères max + '\0'
            if (nb_lus == 9) {
                d->id_vehicule = atoi(vehicule); // convertit la chaîne de caractères en entier
                return 1; 
            } else {
                // une ligne avec moins de neuf champs est considérée comme une erreur et le programme s'arrête
                printf("Erreur : ligne CSV\n");
                exit(1);
            }
        }
    }
    return 0;
}

// Calcule l'âge à partir de l'année de l'accident et de l'année de naissance
int calculer_age(Donnee d) {
    if (d.annee_naissance <= 0 || d.annee_naissance > d.annee) {
        return -1; // Age invalide
    }
    return d.annee - d.annee_naissance;
}
