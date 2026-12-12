#include "year_data.h"

/* Vide le reste de la ligne sur stdin apres un scanf ou une mauvaise saisie */
static void vide_inutile(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Lit une annee entre 2005 et 2024, ou 0 pour quitter (sans recursivite) */
int recupanne(void) {
    int tmp = 0;
    int valide = 1;

    while (valide != 0) {
        printf("\nEntrez une annee (2005 - 2024) ou 0 pour quitter : ");
        if (scanf("%d", &tmp) != 1) {
            printf("Saisie invalide : entrez un nombre entier.\n");
            vide_inutile();
        } else {
            vide_inutile();
            if (tmp == 0 || (tmp >= 2005 && tmp <= 2024)) {
                valide = 0;
            } else {
                printf("Annee invalide (2005 - 2024). Recommencez.\n");
            }
        }
    }

    return tmp;
}

/* Fonction de comparaison pour qsort */
static int comparer_ids(const void *a, const void *b) {
    long long va = *(const long long *)a;
    long long vb = *(const long long *)b;
    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

/* Compte le nombre de valeurs distinctes dans un tableau trie */
static int compter_uniques(long long *ids, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(ids, (size_t)n, sizeof(long long), comparer_ids);

    int uniques = 1;
    for (int i = 1; i < n; i++) {
        if (ids[i] != ids[i - 1]) {
            uniques++;
        }
    }
    return uniques;
}

void recupdonner(StatsAnnee *casetr, int annee, FILE *fichier) {
    if (casetr == NULL || fichier == NULL) {
        fprintf(stderr, "Erreur : pointeur nul passe a recupdonner.\n");
        exit(5);
    }

    casetr->annee = annee;
    casetr->nb_accidents = 0;
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }

    char ligne[256];
    char champ[32];

    size_t capacite_ids = 1024;
    size_t nb_ids = 0;
    long long *ids_collisions = malloc(capacite_ids * sizeof(long long));
    if (ids_collisions == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible.\n");
        exit(1);
    }

    rewind(fichier);

    /* On saute la premiere ligne (en-tetes) */
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        free(ids_collisions);
        return;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int i = 0;
        int j = 0;

        /* Colonne 0 : year */
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* Avance jusqu'au ';' qui suit la colonne 0 */
            if (ligne[i] == ';') {
                i++;
            }

            /* Colonne 1 : collision_id */
            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';
            long long collision_id = atoll(champ);

            /* On avance jusqu'a la colonne 5 : severity (5 points-virgules depuis apres collision_id) */
            int col = 1;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->victimes_par_severite[sev - 1]++;

                if (nb_ids == capacite_ids) {
                    capacite_ids *= 2;
                    long long *nouveau = realloc(ids_collisions, capacite_ids * sizeof(long long));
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
    }

    casetr->nb_accidents = compter_uniques(ids_collisions, (int)nb_ids);
    free(ids_collisions);
}

static void afficher_stats_annee(const StatsAnnee *s) {
    printf("\n=== Statistiques de %d ===\n", s->annee);
    printf("Nombres d'accidents distincts : %d\n", s->nb_accidents);
    printf("  1 - Indemnes       : %d\n", s->victimes_par_severite[0]);
    printf("  2 - Tues           : %d\n", s->victimes_par_severite[1]);
    printf("  3 - Blesses graves : %d\n", s->victimes_par_severite[2]);
    printf("  4 - Blesses legers : %d\n", s->victimes_par_severite[3]);
}

void executer_year_data(FILE *fichier) {
    if (fichier == NULL) {
        fprintf(stderr, "Erreur : fichier invalide dans executer_year_data.\n");
        return;
    }

    StatsAnnee stats[20];
    int deja_chargee[20] = {0};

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
