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

//Met a jour les compteurs pour une ligne donnee
void miseajour(Chainonage *m, int user_type, int gender) {
    m->total++;
    if (user_type == 1) {
        m->conducteur++;
    } else if (user_type == 2) {
        m->passager++;
    } else if (user_type == 3) {
        m->pieton++;
    }
    if (gender == 1){
        m->homme++;
        if (user_type == 1){
            m->homme_conducteur++;
        }else if (user_type == 2){
            m->homme_passager++;
        }else if (user_type == 3){
            m->homme_pieton++;
        }
    } else if (gender == 2) {
        m->femme++;
        if (user_type == 1){
            m->femme_conducteur++;
        }else if (user_type == 2){
            m->femme_passager++;
        }else if (user_type == 3){
            m->femme_pieton++;
        }
    } else {
        m->autre_genre++;
    }
}

// Insere l'age dans la liste triee par age croissant 
Chainonage* inserer(Chainonage* tete, int age, int user_type, int gender) {
    if (tete == NULL || age < tete->age) {
        Chainonage *nouveau = creer_maillon_age(age);
        if (nouveau == NULL) {
            return tete;
        }
        miseajour(nouveau, user_type, gender);
        nouveau->suivant = tete;
        return nouveau;
    }
    if (age == tete->age) {
        miseajour(tete, user_type, gender);
        return tete;
    }
    Chainonage *courant = tete;
    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }
    if (courant->suivant != NULL && courant->suivant->age == age) {
        miseajour(courant->suivant, user_type, gender);
        return tete;
    }
    Chainonage *nouveau = creer_maillon_age(age);
    if (nouveau == NULL) {
        return tete;
    }
    miseajour(nouveau, user_type, gender);
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    return tete;
}


