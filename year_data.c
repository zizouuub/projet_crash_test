#include "year_data.h"

/* Vide le reste de la ligne pour eviter qu'un caractere gene la lecture suivante */
void vide_inutile(void) {
    int c;
    /* Lit et ignore chaque caractere jusqu'au retour a la ligne ou la fin du flux (EOF) */
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int recupanne(void) {
    int tmp = 0;
    int valide = 1; /* Vaut 1 tant que la saisie n'est pas valide, 0 une fois acceptee */

    while (valide != 0) {
        printf("\nEntrez une annee (2005 - 2024) ou 0 pour quitter : ");

        if (scanf("%d", &tmp) != 1) {
            printf("Saisie invalide : entrez un nombre entier.\n");
            vide_inutile();
        } else {
            vide_inutile(); /* Nettoie ce qui pourrait rester apres le nombre (ex: espaces ou lettres) */


            if (tmp == 0 || (tmp >= 2005 && tmp <= 2024)) {
                valide = 0;
            } else {
                printf("Annee invalide (2005 - 2024). Recommencez.\n");
            }
        }
    }

    return tmp;
}

/* Fonction de comparaison utilisee par qsort pour trier deux entiers (int) par ordre croissant */
int comparer_ids(const void *a, const void *b) {
    /* transforme les pointeurs en pointeurs vers int, puis lit les valeurs */
    int va = *(const int *)a;
    int vb = *(const int *)b;

    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

/* Trie un tableau d'identifiants et retourne le nombre de valeurs distinctes */
int compter_uniques(int *ids, int n) {

    if (n <= 0) {
        return 0;
    }

    /* Trie le tableau sur place afin que les identifiants identiques soient cote a cote */
    qsort(ids, n, sizeof(int), comparer_ids);

    /* Le premier element compte deja pour 1 valeur unique */
    int uniques = 1;

    /* Compare chaque element au precedent : s'il differe, c'est un nouvel identifiant */
    for (int i = 1; i < n; i++) {
        if (ids[i] != ids[i - 1]) {
            uniques++;
        }
    }

    return uniques;
}

void recupdonner(StatsAnnee *casetr, int annee, FILE *fichier) {
    if (casetr == NULL || fichier == NULL) {
        printf("Erreur : pointeur nul passe a recupdonner.\n");
        exit(5);
    }

    casetr->annee = annee;
    casetr->nb_accidents = 0;
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }

    char ligne[2000];
    char champ[2000];

    /* Tableau dynamique pour stocker tous les collision_id rencontres sur l'annee */
    int capacite_ids = 2000;
    int nb_ids = 0;
    int *ids_collisions = malloc(capacite_ids * sizeof(int));
    if (ids_collisions == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        exit(1);
    }

    rewind(fichier);

    /* Lit et ignore la premiere ligne qui contient les noms des colonnes */
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        free(ids_collisions);
        printf(" Fichier vide ou illisible.\n");
        exit(2);
    }

    /* Lit le fichier ligne par ligne jusqu'a la fin */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int i = 0; /* Position de la ligne */
        int j = 0; /* Position du champ */

        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0'; /* Termine la chaine de caracteres */

        if (atoi(champ) == annee) {
            /* Consomme le point-virgule qui suit l'annee */
            if (ligne[i] == ';') {
                i++;
            }

            /* Colonne 1 : collision_id */
            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';
            int collision_id = atoi(champ);

            /*Avance jusqu'a la colonne 5 : severité*/
            int col = 1;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            /*Colonne 5 : severity et s'arrete sur ';', fin de chaine, ou fin de ligne (\n ou \r) */
            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->victimes_par_severite[sev - 1]++;
            }

            /* Ajoute collision_id meme si la severite vaut 0 :
             * chaque ligne represente un usager implique dans un accident */
            if (nb_ids == capacite_ids) {
                capacite_ids *= 2; /* Double la capacite quand le tableau est plein */
                int *nouveau = realloc(ids_collisions, capacite_ids * sizeof(int));
                if (nouveau == NULL) {
                    free(ids_collisions);
                    fprintf(stderr, "Erreur : re-allocation memoire impossible.\n");
                    exit(1);
                }
                ids_collisions = nouveau;
            }
            ids_collisions[nb_ids++] = collision_id;
        }
    }

    /* Calcule le nombre d'accidents distincts a partir de tous les collision_id collectes */
    casetr->nb_accidents = compter_uniques(ids_collisions, nb_ids);

    free(ids_collisions);
}

void afficher_stats_annee(const StatsAnnee *s) {
    printf("\n=== Statistiques de %d ===\n", s->annee);
    printf("Nombres d'accidents distincts : %d\n", s->nb_accidents);
    printf("  1 - Indemnes       : %d\n", s->victimes_par_severite[0]);
    printf("  2 - Tues           : %d\n", s->victimes_par_severite[1]);
    printf("  3 - Blesses graves : %d\n", s->victimes_par_severite[2]);
    printf("  4 - Blesses legers : %d\n", s->victimes_par_severite[3]);
}

/* Boucle principale du mode YEAR_DATA : demande une annee, charge les stats si besoin, et les affiche */
void executer_year_data(FILE *fichier) {
    if (fichier == NULL) {
        fprintf(stderr, "Erreur : fichier invalide dans executer_year_data.\n");
        return;
    }

    StatsAnnee stats[20];
    int deja_chargee[20] = {0}; /* Evite de relire tout le CSV si l'utilisateur redemande la meme annee */

    for (int k = 0; k < 20; k++) {
        stats[k].annee = 2005 + k;
        stats[k].nb_accidents = 0;
        for (int s = 0; s < 4; s++) {
            stats[k].victimes_par_severite[s] = 0;
        }
    }

    int fin = 1;
    while (fin != 0) {
        int annee = recupanne();
        if (annee == 0) {
            printf("Fin du mode YEAR_DATA.\n");
            fin = 0;
        } else {
            int idx = annee - 2005;

            if (deja_chargee[idx] == 0) {
                recupdonner(&stats[idx], annee, fichier);
                deja_chargee[idx] = 1;
            }

            afficher_stats_annee(&stats[idx]);
        }
    }
}
