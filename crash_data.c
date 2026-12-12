#include "crash_data.h"
#include <stdlib.h>

// Affiche une erreur et arrete le programme.
void erreur_crash(const char *message) {
    printf("Erreur : %s\n", message);
    exit(1);
}

// Renvoie le plus grand des deux entiers.
int maximum(int a, int b) { if (a > b) return a; return b; }
// Renvoie le plus petit des deux entiers.
int minimum(int a, int b) { if (a < b) return a; return b; }

// Facteur d'equilibre = hauteur droite - hauteur gauche (CM AVL).
Accident *rotation_gauche(Accident *a) {
    Accident *pivot = a->droite;
    int ea = a->equilibre, ep = pivot->equilibre;
    // On deplace les branches avant de recalculer les equilibres.
    a->droite = pivot->gauche;
    pivot->gauche = a;
    a->equilibre = ea - maximum(ep, 0) - 1;
    pivot->equilibre = minimum(minimum(ea - 2, ea + ep - 2), ep - 1);
    return pivot;
}


Accident *rotation_droite(Accident *a) {
    Accident *pivot = a->gauche;
    int ea = a->equilibre, ep = pivot->equilibre;
    // Le fils gauche devient la nouvelle racine du sous-arbre.
    a->gauche = pivot->droite;
    pivot->droite = a;
    a->equilibre = ea - minimum(ep, 0) + 1;
    pivot->equilibre = maximum(maximum(ea + 2, ea + ep + 2), ep + 1);
    return pivot;
}

Accident *equilibrer(Accident *a) {
    // Le sous-arbre est trop haut a droite.
    if (a->equilibre >= 2) {
        if (a->droite->equilibre < 0) a->droite = rotation_droite(a->droite);
        return rotation_gauche(a);
    }
    // Le sous-arbre est trop haut a gauche.
    if (a->equilibre <= -2) {
        if (a->gauche->equilibre > 0) a->gauche = rotation_gauche(a->gauche);
        return rotation_droite(a);
    }
    return a;
}

// On compare les cles composees de l'annee et de l'identifiant.
int comparer_cle(int annee, int id, Accident *a) {
    char cle[14];
    int i = 0;
    sprintf(cle, "%04d%09d", annee, id);
    while (cle[i] == a->cle[i] && cle[i] != '\0') i++;
    if (cle[i] < a->cle[i]) return -1;
    if (cle[i] > a->cle[i]) return 1;
    return 0;
}

void ajouter_victime(Accident *a, Donnee d, char *id_vehicule) {
    // On cherche si le vehicule existe deja dans cet accident.
    Vehicule *v = a->vehicules;
    Victime *p;
    int i;
    while (v != NULL) {
        i = 0;
        // On compare les lettres une par une.
        while (v->id[i] == id_vehicule[i] && v->id[i] != '\0') i++;
        if (v->id[i] == id_vehicule[i]) break;
        v = v->suivant;
    }
    // Si le vehicule est absent, on le cree.
    if (v == NULL) {
        v = malloc(sizeof(Vehicule));
        if (v == NULL) erreur_crash("allocation vehicule impossible");
        // On copie aussi le caractere de fin de chaine.
        i = 0;
        while (id_vehicule[i] != '\0') {
            v->id[i] = id_vehicule[i];
            i++;
        }
        v->id[i] = '\0';
        v->motif = d.motif;
        v->victimes = NULL;
        // Insertion du vehicule en tete de liste.
        v->suivant = a->vehicules;
        a->vehicules = v;
    }
    // Chaque ligne du CSV correspond a une nouvelle victime.
    p = malloc(sizeof(Victime));
    if (p == NULL) erreur_crash("allocation victime impossible");
    // On utilise -1 lorsque l'age est inconnu ou incoherent.
    if (d.annee_naissance <= 0 || d.annee_naissance > d.annee
        || d.annee - d.annee_naissance > 120) {
        p->age = -1;
    } else {
        p->age = d.annee - d.annee_naissance;
    }

    p->genre = d.genre; p->gravite = d.gravite; p->type = d.type_usager;
    // Insertion de la victime en tete de liste.
    p->suivant = v->victimes;
    v->victimes = p;
}


Accident *inserer_accident(Accident *a, Donnee d, char *id_vehicule, int *h) {
    int comparaison;
    if (a == NULL) {
        // On cree un noeud si l'accident n'existe pas encore.
        a = malloc(sizeof(Accident));
        if (a == NULL) erreur_crash("allocation accident impossible");
        a->annee = d.annee;
        a->id = d.id_accident;
        // Quatre chiffres pour l'annee et neuf pour l'identifiant.
        sprintf(a->cle, "%04d%09d", d.annee, d.id_accident);
        a->equilibre = 0;
        a->gauche = NULL;
        a->droite = NULL;
        a->vehicules = NULL;
        ajouter_victime(a, d, id_vehicule);
        *h = 1;
        return a;
    }


// On descend a gauche ou a droite selon la cle.
    comparaison = comparer_cle(d.annee, d.id_accident, a);
    if (comparaison < 0) { a->gauche = inserer_accident(a->gauche, d, id_vehicule, h); *h = -*h; }
    else if (comparaison > 0) a->droite = inserer_accident(a->droite, d, id_vehicule, h);
    // Si la cle existe deja, on ajoute seulement la victime.
    else { ajouter_victime(a, d, id_vehicule); *h = 0; return a; }
    // h indique si la hauteur du sous-arbre a change.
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
    // La comparaison permet de choisir la branche a parcourir.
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
    // On parcourt les vehicules de l'accident.
    for (v = a->vehicules; v != NULL; v = v->suivant) {
        printf("Vehicule %s | Motif : %d\n", v->id, v->motif);
        // On affiche toutes les victimes du vehicule.
        for (p = v->victimes; p != NULL; p = p->suivant) {
            if (p->age == -1) printf("  Age inconnu");
            else printf("  Age : %d", p->age);
            printf(" | Genre : %d | Gravite : %d | Type : %d\n", p->genre, p->gravite, p->type);
        }
    }
}


void liberer_accidents(Accident *a) {
    Vehicule *v, *suivant;
    Victime *p, *q;
    if (a == NULL) return;
    // On libere les fils avant le noeud, puis ses deux listes.
    liberer_accidents(a->gauche); liberer_accidents(a->droite);
    v = a->vehicules;
    while (v != NULL) {
        p = v->victimes;
        // On libere les victimes avant leur vehicule.
        while (p != NULL) { q = p; p = p->suivant; free(q); }
        suivant = v->suivant; free(v); v = suivant;
    }
    // Les listes sont liberees, on peut supprimer le noeud.
    free(a);
}

// Lit un entier dans la ligne, jusqu'au separateur demande.
// On verifie les chiffres pour ne pas accepter une valeur incorrecte.
int entier_crash(char ligne[], int *i, char fin) {
    int n = 0, signe = 1;
    if (ligne[*i] == '-') { signe = -1; (*i)++; }
    if (ligne[*i] < '0' || ligne[*i] > '9') erreur_crash("entier attendu");
    while (ligne[*i] >= '0' && ligne[*i] <= '9') {
        int chiffre = ligne[*i] - '0';
        // On limite les nombres a 9 chiffres utiles pour eviter un depassement.
        if (n > 99999999) erreur_crash("entier trop grand");
        n = n * 10 + chiffre;
        (*i)++;
    }
    // On verifie le separateur ou la fin de ligne.
    if (fin == ';') {
        if (ligne[*i] != ';') erreur_crash("separateur manquant");
        (*i)++;
    } else {
        if (ligne[*i] == '\r') (*i)++;
        if (ligne[*i] == '\n') (*i)++;
        if (ligne[*i] != '\0') erreur_crash("fin de ligne incorrecte");
    }
    return signe * n;
}

void mode_accident(FILE *fichier) {
    Accident *racine = NULL;
    Donnee d;
    int h, annee = -1, id, i, j, c;
    char reste;
    char ligne[256], id_vehicule[64];
    // La premiere ligne contient les noms des colonnes.
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) erreur_crash("fichier vide");
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (ligne[0] != '\n' && ligne[0] != '\r') {
            i = 0;
            d.annee = entier_crash(ligne, &i, ';');
            d.id_accident = entier_crash(ligne, &i, ';');
            // Le vehicule est une chaine (A01 par exemple), pas un entier.
            j = 0;
            while (ligne[i] != ';' && ligne[i] != '\0' && ligne[i] != '\n') {
                if (j == 63) erreur_crash("identifiant vehicule trop long");
                id_vehicule[j] = ligne[i];
                j++; i++;
            }
            if (ligne[i] != ';' || j == 0) erreur_crash("vehicule incorrect");
            id_vehicule[j] = '\0';
            i++;
            // L'identifiant du vehicule est conserve dans id_vehicule.
            d.id_vehicule = 0;
            d.place = entier_crash(ligne, &i, ';');
            d.type_usager = entier_crash(ligne, &i, ';');
            d.gravite = entier_crash(ligne, &i, ';');
            d.genre = entier_crash(ligne, &i, ';');
            d.annee_naissance = entier_crash(ligne, &i, ';');
            d.motif = entier_crash(ligne, &i, '\0');
            if (d.annee < 2005 || d.annee > 2024 || d.id_accident <= 0)
                erreur_crash("annee ou accident incorrect");
            // Le code 0 est present dans le CSV pour les valeurs inconnues.
            if (d.type_usager < 0 || d.type_usager > 3)
                erreur_crash("type usager incorrect");
            if (d.gravite < 0 || d.gravite > 4)
                erreur_crash("gravite incorrecte");
            // On ajoute les donnees de la ligne dans l'AVL.
            racine = inserer_accident(racine, d, id_vehicule, &h);
        }
    }

// On peut rechercher plusieurs accidents sans relire le fichier.
    do {
        printf("\nAnnee (2005-2024), 0 pour quitter : ");
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) break;
        // On refuse une saisie trop longue et on vide le reste de la ligne.
        i = 0;
        while (ligne[i] != '\0' && ligne[i] != '\n') i++;
        if (i == 255) {
            while ((c = getchar()) != '\n' && c != EOF) { }
            printf("Erreur : saisie trop longue\n");
        } else {
            // On accepte uniquement un entier de neuf chiffres au maximum.
            i = 0;
            if (ligne[i] == '-') i++;
            j = i;
            while (ligne[i] >= '0' && ligne[i] <= '9') i++;
            if (i == j || i - j > 9 || sscanf(ligne, "%d %c", &annee, &reste) != 1) {
                printf("Erreur : entier attendu\n");
            } else {
                if (annee == 0) break;
                // On redemande une annee si elle est incorrecte.
                if (annee < 2005 || annee > 2024) {
                    printf("Erreur : annee incorrecte\n");
                } else {
                    printf("Identifiant de l'accident : ");
                    if (fgets(ligne, sizeof(ligne), stdin) == NULL) break;
                    // On refuse une saisie trop longue et on vide le reste de la ligne.
                    i = 0;
                    while (ligne[i] != '\0' && ligne[i] != '\n') i++;
                    if (i == 255) {
                        while ((c = getchar()) != '\n' && c != EOF) { }
                        printf("Erreur : saisie trop longue\n");
                    } else {
                        // On accepte uniquement un entier de neuf chiffres au maximum.
                        i = 0;
                        if (ligne[i] == '-') i++;
                        j = i;
                        while (ligne[i] >= '0' && ligne[i] <= '9') i++;
                        if (i == j || i - j > 9 || sscanf(ligne, "%d %c", &id, &reste) != 1) {
                            printf("Erreur : entier attendu\n");
                        } else {
                            // On recommence la recherche si l'identifiant est incorrect.
                            if (id <= 0) {
                                printf("Erreur : identifiant incorrect\n");
                            } else {
                                afficher_accident(chercher(racine, annee, id));
                            }
                        }
                    }
                }
            }
        }
    } while (annee != 0);
    // On libere tout l'arbre avant de quitter.
    liberer_accidents(racine);
}
