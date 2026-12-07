//securisation à faire 

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct Chainonage {
    int age;                  //pour le calculer on va faire ca age - anniverssaire
    int total;                
    int conducteur;           
    int passager;            
    int pieton;              
    int homme;               
    int femme;                
    int autre_genre;       
    int homme_conducteur;
    int homme_passager;
    int homme_pieton;
    int femme_conducteur;
    int femme_passager;
    int femme_pieton;
    struct Chainonage *suiv;
} Chainonage;

ChainonAge *creer_maillon_age(int age);
void mise_a_jour(ChainonAge *m, int user_type, int gender);
ChainonAge *inserer(ChainonAge *tete, int age, int user_type, int gender);
int valeur_filtre(ChainonAge *m, int filtre_type, int filtre_genre);
void afficher_barre(int valeur, int grand_total);
void afficher_pyramide(ChainonAge *tete, int mode_affichage, int filtre_type, int filtre_genre);
void liberer_liste_age(ChainonAge *tete);
void mode_age(FILE *fichier);
