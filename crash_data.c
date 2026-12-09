#include "accident.h"
#include <stdlib.h>

typedef struct Victime {
    short age;
    int genre, gravite, type, motif;
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    int id;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    int annee, id, equilibre;
    Vehicule *vehicules;
    struct Accident *gauche, *droite;
} Accident;

int maximum(int a, int b) { if (a > b) return a; return b; }
int minimum(int a, int b) { if (a < b) return a; return b; }

/* Facteur d'equilibre = hauteur droite - hauteur gauche (CM AVL). */
Accident *rotation_gauche(Accident *a) {
    Accident *pivot = a->droite;
    int ea = a->equilibre, ep = pivot->equilibre;
    a->droite = pivot->gauche;
    pivot->gauche = a;
    a->equilibre = ea - maximum(ep, 0) - 1;
    pivot->equilibre = minimum(minimum(ea - 2, ea + ep - 2), ep - 1);
    return pivot;
}

Accident *rotation_droite(Accident *a) {
    Accident *pivot = a->gauche;
    int ea = a->equilibre, ep = pivot->equilibre;
    a->gauche = pivot->droite;
    pivot->droite = a;
    a->equilibre = ea - minimum(ep, 0) + 1;
    pivot->equilibre = maximum(maximum(ea + 2, ea + ep + 2), ep + 1);
    return pivot;
}

Accident *equilibrer(Accident *a) {
    if (a->equilibre >= 2) {
        if (a->droite->equilibre < 0) a->droite = rotation_droite(a->droite);
        return rotation_gauche(a);
    }
    if (a->equilibre <= -2) {
        if (a->gauche->equilibre > 0) a->gauche = rotation_gauche(a->gauche);
        return rotation_droite(a);
    }
    return a;
} 

/* Les deux champs forment ensemble la cle de recherche. */
int comparer_cle(int annee, int id, Accident *a) {
    if (annee < a->annee || (annee == a->annee && id < a->id)) return -1;
    if (annee == a->annee && id == a->id) return 0;
    return 1;
} 

void ajouter_victime(Accident *a, Donnee d) {
    Vehicule *v = a->vehicules;
    Victime *p;
    while (v != NULL && v->id != d.id_vehicule) v = v->suivant;
    if (v == NULL) {
        v = malloc(sizeof(Vehicule));
        if (v == NULL) erreur("allocation vehicule impossible");
        v->id = d.id_vehicule;
        v->victimes = NULL;
        v->suivant = a->vehicules;
        a->vehicules = v;
    }
    p = malloc(sizeof(Victime));
    if (p == NULL) erreur("allocation victime impossible");
    p->age = calculer_age(d);
    p->genre = d.genre; p->gravite = d.gravite; p->type = d.type_usager; p->motif = d.motif;
    p->suivant = v->victimes;
    v->victimes = p;
} 

Accident *inserer(Accident *a, Donnee d, int *h) {
    int comparaison;
    if (a == NULL) {
        a = calloc(1, sizeof(Accident));
        if (a == NULL) erreur("allocation accident impossible");
        a->annee = d.annee; a->id = d.id_accident;
        ajouter_victime(a, d);
        *h = 1;
        return a;
    } 
  
    comparaison = comparer_cle(d.annee, d.id_accident, a);
    if (comparaison < 0) { a->gauche = inserer(a->gauche, d, h); *h = -*h; }
    else if (comparaison > 0) a->droite = inserer(a->droite, d, h);
    else { ajouter_victime(a, d); *h = 0; return a; }
    if (*h != 0) {
        a->equilibre += *h;
        a = equilibrer(a);
        if (a->equilibre == 0) *h = 0;
        else *h = 1;
    }
    return a;
} 


Accident *chercher(Accident *a, int annee, int id) {
    int c;
    if (a == NULL) return NULL;
    c = comparer_cle(annee, id, a);
    if (c == 0) return a;
    if (c < 0) return chercher(a->gauche, annee, id);
    return chercher(a->droite, annee, id);
} 


void afficher_accident(Accident *a) {
    Vehicule *v;
    Victime *p;
    if (a == NULL) { printf("Accident introuvable.\n"); return; }
    printf("Accident %d - %08d\n", a->annee, a->id);
    for (v = a->vehicules; v != NULL; v = v->suivant) {
        printf("Vehicule %d\n", v->id);
        for (p = v->victimes; p != NULL; p = p->suivant) {
            if (p->age == -1) printf("  Age inconnu");
            else printf("  Age : %d", p->age);
            printf(" | Genre : %d | Gravite : %d | Type : %d | Motif : %d\n", p->genre, p->gravite, p->type, p->motif);
        }
    }
}

void liberer_accidents(Accident *a) {
    Vehicule *v, *suivant;
    Victime *p, *q;
    if (a == NULL) return;
    liberer_accidents(a->gauche); liberer_accidents(a->droite);
    v = a->vehicules;
    while (v != NULL) {
        p = v->victimes;
        while (p != NULL) { q = p; p = p->suivant; free(q); }
        suivant = v->suivant; free(v); v = suivant;
    }
    free(a);
}


void mode_accident(FILE *fichier) {
    Accident *racine = NULL;
    Donnee d;
    int h, annee, id;
    while (lire_donnee(fichier, &d)) racine = inserer(racine, d, &h);
    do {
        printf("\nAnnee (2005-2024), 0 pour quitter : ");
        annee = lire_entier();
        if (annee == 0) break;
        if (annee < 2005 || annee > 2024) erreur("annee incorrecte");
        printf("Identifiant de l'accident : ");
        id = lire_entier();
        if (id <= 0) erreur("identifiant incorrect");
        afficher_accident(chercher(racine, annee, id));
    } while (annee != 0);
    liberer_accidents(racine);
}
