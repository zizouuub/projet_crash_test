#include "age_data.h"

ChainonAge *creer_maillon_age(int age) {
    ChainonAge *new = malloc(sizeof(ChainonAge));
    if (new == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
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
    new->autre_conducteur = 0;
    new->autre_passager = 0;
    new->autre_pieton = 0;
    new->suiv = NULL;
    return new;
}

// Met à jour les compteurs totaux ainsi que les compteurs par type d'usager et par genre
void mise_a_jour(ChainonAge *m, int user_type, int gender) {
    m->total++; // une nouvelle victime est ajoutée pour cet âge
    if (user_type == 1) { // correspondant au conducteur
        m->conducteur++;
    } else if (user_type == 2) { // correspondant au passager
        m->passager++;
    } else if (user_type == 3) { // correspondant au piéton
        m->pieton++;
    }
    if (gender == 1){
        m->homme++;
        // mise à jour globale puis mise à jour du type d'usager
        if (user_type == 1){
            m->homme_conducteur++;
        }else if (user_type == 2){
            m->homme_passager++;
        }else if (user_type == 3){
            m->homme_pieton++;
        }
    } else if (gender == 2) {
        m->femme++;
        //mise à jour des compteurs propres à chaque genre
        if (user_type == 1){
            m->femme_conducteur++;
        }else if (user_type == 2){
            m->femme_passager++;
        }else if (user_type == 3){
            m->femme_pieton++;
        }
    } else {
        m->autre_genre++;
        if (user_type == 1) {
            m->autre_conducteur++;
        } else if (user_type == 2) {
            m->autre_passager++;
        } else if (user_type == 3) {
            m->autre_pieton++;
        }
    }
}

// Insere l'age dans la liste triee par age croissant 
ChainonAge *inserer(ChainonAge *tete, int age, int user_type, int gender) {
    if (tete == NULL || age < tete->age) { 
        ChainonAge *nouveau = creer_maillon_age(age); 
        if (nouveau == NULL) { 
            return tete;
        }
        mise_a_jour(nouveau, user_type, gender); // initialise ses compteurs
        nouveau->suiv = tete; // fait pointer le nouveau maillon vers l'ancien premier
        return nouveau; // le nouveau maillon devient la tête
    }
    if (age == tete->age) { // l'âge existe déjà sur le premier maillon
        mise_a_jour(tete, user_type, gender); // met seulement ses compteurs à jour
        return tete;
    }
    ChainonAge *courant = tete; // pointeur utilisé pour parcourir la liste
    while (courant->suiv != NULL && courant->suiv->age < age) { // cherche la position d'insertion
        courant = courant->suiv;
    }
    if (courant->suiv != NULL && courant->suiv->age == age) { // l'âge existe déjà dans la suite
        mise_a_jour(courant->suiv, user_type, gender); // met à jour le maillon trouvé
        return tete;
    }
    ChainonAge *nouveau = creer_maillon_age(age); // crée un maillon pour un nouvel âge
    if (nouveau == NULL) { 
        return tete;
    }
    mise_a_jour(nouveau, user_type, gender); 
    nouveau->suiv = courant->suiv; 
    courant->suiv = nouveau; 
    return tete;
}

// Retourne la valeur correspondant aux filtres de type d'usager et de genre demandés
int valeur_filtre(ChainonAge *m, int filtre_type, int filtre_genre) {
    if (filtre_type == 0 && filtre_genre == 0) { // aucun filtre demandé
        return m->total;
    }
    if (filtre_genre == 1) { // filtre homme
        if (filtre_type == 1) {
            return m->homme_conducteur;
        }if (filtre_type == 2) {
            return m->homme_passager;
        }if (filtre_type == 3) {
            return m->homme_pieton;
        }return m->homme; // homme avec tous les types d'usager
    }
    if (filtre_genre == 2) { // filtre femme
        if (filtre_type == 1) {
            return m->femme_conducteur;
        }if (filtre_type == 2){
            return m->femme_passager;
        }if (filtre_type == 3){
            return m->femme_pieton;
        }return m->femme;
    }
    if (filtre_genre == 3) {
        if (filtre_type == 1) {
            return m->autre_conducteur;
        } else if (filtre_type == 2) {
            return m->autre_passager;
        } else if (filtre_type == 3) {
            return m->autre_pieton;
        }return m->autre_genre;
    }
    if (filtre_type == 1) { // tous les genres conducteurs
        return m->conducteur;
    }
    if (filtre_type == 2) { // tous les genres passagers
        return m->passager;
    }
    if (filtre_type == 3) { // tous les genres piétons
        return m->pieton;
    }return m->total;
}

// Affiche la pyramide des âges avec le pourcentage et le nombre de victimes pour chaque âge.
void afficher_pyramide(ChainonAge *tete, int mode_affichage, int filtre_type, int filtre_genre) {
    ChainonAge *courant = tete;
    int grand_total = 0;
    int val = 0;
    float pourcentage = 0.0;
    //on calcule d'abord le total selon les filtres pour obtenir les pourcentages
    while (courant != NULL) {
        grand_total += valeur_filtre(courant, filtre_type, filtre_genre);
        courant = courant->suiv;
    }
    if (grand_total == 0) { // aucune donnée ne correspond aux filtres
        printf("\nAucune donnee ne correspond aux filtres choisis.\n");
        return;
    }
    printf("\n PYRAMIDE DES AGES (Total : %d) \n", grand_total);
    printf("La valeur entre parentheses indique le nombre de victimes.\n");
    courant = tete; // réinitialise le pointeur pour parcourir la liste à nouveau
    //chaque ligne affiche un âge, son pourcentage et son nombre de victimes
    while (courant != NULL) {
        val = valeur_filtre(courant, filtre_type, filtre_genre); 
        if (val > 0) { // n'affiche que les âges ayant au moins une victime
            pourcentage = (100.0 * val) / grand_total; 
            if (courant->age < 0) { 
                printf("Age inconnu : %.2f%% (%d)", pourcentage, val);
            } else {
                printf("Age %d ans : %0.2f%% (%d)", courant->age, pourcentage, val);
            }
            if (mode_affichage == 1) {
                int c_val = valeur_filtre(courant, 1, filtre_genre);
                int p_val = valeur_filtre(courant, 2, filtre_genre);
                int pi_val = valeur_filtre(courant, 3, filtre_genre);
                printf(" [Conducteur:%d Passager:%d Pieton:%d]", c_val, p_val, pi_val);
            } else {
                int h_val = valeur_filtre(courant, filtre_type, 1);
                int f_val = valeur_filtre(courant, filtre_type, 2);
                int a_val = valeur_filtre(courant, filtre_type, 3);
                printf(" [Homme:%d Femme:%d Autre:%d]", h_val, f_val, a_val);
            }
            printf("\n");
        }
        courant = courant->suiv;
    }
}

// Libère toute la mémoire utilisée par la liste chaînée des âges.
void liberer_liste_age(ChainonAge *tete) {
    ChainonAge *courant = tete;
    ChainonAge *suivant = NULL;
    // parcours la liste avec la libération de chaque maillon
    while (courant != NULL) {
        suivant = courant->suiv;
        free(courant);
        courant = suivant;
    }
}

// Charge les données du fichier puis affiche le menu interactif du mode âge.
void mode_age(FILE *fichier) {
    ChainonAge *liste = NULL;
    Donnee d;
    int choix = -1;
    int filtre_type = 0;
    int filtre_genre = 0;
    int mode_affichage = 1;
    int age = 0;
    lire_entete(fichier);
    while (lire_donnee(fichier, &d)) {
        age = calculer_age(d);
        //seuls les âges compris entre 0 et 120 ans sont conservés
        if (age >= 0 && age <= 120) {
            liste = inserer(liste, age, d.type_usager, d.genre); // ajoute la victime à son âge
        }
    }
    do {
        printf("\n   MODE AGE_DATA   \n");
        printf("1 : Pyramide par type d'usager\n");
        printf("2 : Pyramide par genre\n");
        printf("3 : Pyramide avec filtres (type et genre)\n");
        printf("0 : Quitter\n");
        printf("Votre choix : ");
        choix = lire_entier(); // lit le choix du menu
        if (choix == 0) { // demande de quitter
            break;
        } else if (choix == 1) { // affiche la pyramide globale par âge
            afficher_pyramide(liste, 1, 0, 0);
        } else if (choix == 2) {
            afficher_pyramide(liste, 2, 0, 0);
        } else if (choix == 3) {
            printf("Type (0=tous, 1=conducteur, 2=passager, 3=pieton) : ");
            filtre_type = lire_entier();
            printf("Genre (0=tous, 1=masculin, 2=feminin, 3=autre) : ");
            filtre_genre = lire_entier();
            printf("Detail affiche (1=type d'usager, 2=genre) : ");
            mode_affichage = lire_entier();
            // validation des filtres avant l'appel de la fonction d'affichage
            if (filtre_type < 0 || filtre_type > 3 || filtre_genre < 0 || filtre_genre > 3) {
                printf("Filtre invalide.\n");
            } else if (mode_affichage != 1 && mode_affichage != 2) {
                printf("Mode d'affichage invalide.\n");
            } else {
                afficher_pyramide(liste, mode_affichage, filtre_type, filtre_genre);
            }
        } else {
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
    liberer_liste_age(liste); //liberation de la mémoire 
} 

