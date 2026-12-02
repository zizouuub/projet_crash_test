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

