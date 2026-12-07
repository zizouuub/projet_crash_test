#include "age_data.h"
ChainonAge *creer_maillon_age(int age) {
    ChainonAge *new = malloc(sizeof(ChainonAge));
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
void mise_a_jour(ChainonAge *m, int user_type, int gender) {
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
ChainonAge *inserer(ChainonAge *tete, int age, int user_type, int gender) {
    if (tete == NULL || age < tete->age) {
        ChainonAge *nouveau = creer_maillon_age(age);
        if (nouveau == NULL) {
            return tete;
        }
        mise_a_jour(nouveau, user_type, gender);
        nouveau->suiv = tete;
        return nouveau;
    }
    if (age == tete->age) {
        mise_a_jour(tete, user_type, gender);
        return tete;
    }
    ChainonAge *courant = tete;
    while (courant->suiv != NULL && courant->suiv->age < age) {
        courant = courant->suiv;
    }
    if (courant->suiv != NULL && courant->suiv->age == age) {
        mise_a_jour(courant->suiv, user_type, gender);
        return tete;
    }
    ChainonAge *nouveau = creer_maillon_age(age);
    if (nouveau == NULL) {
        return tete;
    }
    mise_a_jour(nouveau, user_type, gender);
    nouveau->suiv = courant->suiv;
    courant->suiv = nouveau;
    return tete;
}

int valeur_filtre(ChainonAge *m, int filtre_type, int filtre_genre) {
    if (filtre_type == 0 && filtre_genre == 0) {
        return m->total;
    }
    if (filtre_genre == 1) {
        if (filtre_type == 1){
            return m->homme_conducteur;
        }if (filtre_type == 2){
            return m->homme_passager;
        }if (filtre_type == 3){
            return m->homme_pieton;
        }return m->homme;
    }
    if (filtre_genre == 2) {
        if (filtre_type == 1){
            return m->femme_conducteur;
        }if (filtre_type == 2){
            return m->femme_passager;
        }if (filtre_type == 3){
            return m->femme_pieton;
        }return m->femme;
    }
    if (filtre_genre == 3) {
        return m->autre_genre;
    }
    if (filtre_type == 1){
        return m->conducteur;
    }if (filtre_type == 2){
        return m->passager;
    }if (filtre_type == 3){
        return m->pieton;
    }return m->total;
}

void afficher_barre(int valeur, int grand_total) {
    float pourcentage = 0.0;
    int nb_dieses = 0;
    int i = 0;
    if (grand_total > 0) {
        pourcentage = (100.0 * valeur) / grand_total;
    }
    nb_dieses = (int)(pourcentage / 2.0 + 0.5);
    if (nb_dieses > 40) {
        nb_dieses = 40;
    }
    printf(" %0.2f%% ", pourcentage);
    for (i = 0; i < nb_dieses; i++) {
        printf("#");
    }
    printf("(%d)", valeur);
}

void afficher_pyramide(ChainonAge *tete, int mode_affichage, int filtre_type, int filtre_genre) {
    ChainonAge *courant = tete;
    int grand_total = 0;
    int val = 0;
    while (courant != NULL) {
        grand_total += valeur_filtre(courant, filtre_type, filtre_genre);
        courant = courant->suiv;
    }
    if (grand_total == 0) {
        printf("\nAucune donnee ne correspond aux filtres choisis.\n");
        return;
    }
    printf("\n PYRAMIDE DES AGES (Total : %d) \n", grand_total);
    courant = tete;
    while (courant != NULL) {
        val = valeur_filtre(courant, filtre_type, filtre_genre);
        if (val > 0) {
            if (courant->age < 0) {
                printf("Age inconnu :");
            } else {
                printf("Age %d ans :", courant->age);
            }
            afficher_barre(val, grand_total);
            if (mode_affichage == 1) {
                printf(" [Conducteur:%d Passager:%d Pieton:%d]",
                       courant->conducteur, courant->passager, courant->pieton);
            } else {
                printf(" [H:%d F:%d Autre:%d]",
                       courant->homme, courant->femme, courant->autre_genre);
            }
            printf("\n");
        }
        courant = courant->suiv;
    }
}

void liberer_liste_age(ChainonAge *tete) {
    ChainonAge *courant = tete;
    ChainonAge *suivant = NULL;
    while (courant != NULL) {
        suivant = courant->suiv;
        free(courant);
        courant = suivant;
    }
}

void mode_age(FILE *fichier) {
    ChainonAge *liste = NULL;
    Donnee d;
    int choix = -1;
    int filtre_type = 0;
    int filtre_genre = 0;
    int mode_affichage = 1;
    int age = 0;
   
