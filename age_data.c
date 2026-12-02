#include "age_data.h"

Chainonage* creer_maillon_age(int age) {
    Chainonage *new = malloc(sizeof(Chainonage));
    if (new == NULL) {
        exit(1);
    }
    new->age = age;
    new->total = 0;
    new->conducteur = 0;
    new->passager = 0;
    new->pieton = 0;
    new->homme = 0;
    new->femme = 0;
    new->autre_genre = 0;
    new->homme_conducteur = 0;
    new->homme_passager = 0;
    new->homme_pieton = 0;
    new->femme_conducteur = 0;
    new->femme_passager = 0;
    new->femme_pieton = 0;
    new->suiv = NULL;
    return new;
}

