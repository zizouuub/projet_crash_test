#ifndef CRASH_DATA_H
#define CRASH_DATA_H
#include "donnee.h"

// Une victime appartient a un vehicule.
typedef struct Victime {
    short age;
    int genre, gravite, type;
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    char id[64];
    int motif;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    int annee, id, equilibre;
    char cle[14]; // 13 chiffres et le caractere de fin de chaine.
    Vehicule *vehicules;
    struct Accident *gauche, *droite;
} Accident;

void erreur_crash(const char *message);
int maximum(int a, int b);
int minimum(int a, int b);
Accident *rotation_gauche(Accident *a);
Accident *rotation_droite(Accident *a);
Accident *equilibrer(Accident *a);
int comparer_cle(int annee, int id, Accident *a);
void ajouter_victime(Accident *a, Donnee d, char *id_vehicule);
Accident *inserer_accident(Accident *a, Donnee d, char *id_vehicule, int *h);
Accident *chercher(Accident *a, int annee, int id);
void afficher_accident(Accident *a);
void liberer_accidents(Accident *a);
int entier_crash(char ligne[], int *i, char fin);
void mode_accident(FILE *fichier);
#endif
