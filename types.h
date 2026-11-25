#ifndef TYPES_H
#define TYPES_H

#include <stdlib.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)

typedef struct ligneaccident{
    int annee;
    long collision_id;
    char id_vehicule[32];
    int emplacement;     
    int type_usager;      
    int gravite;          
    int genre;            
    int annee_naissance;
    int trajet;           
} Laccident;



#endif
