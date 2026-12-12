#include "year_data.h"

/* Vide le reste de la ligne sur stdin apres un scanf ou une mauvaise saisie */
void vide_inutile(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}/* Enleve les caracteres restants jusqu'a la fin de ligne ou EOF */

/* Lit une annee entre 2005 et 2024, ou 0 pour quitter */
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
int comparer_ids(const void *a, const void *b) {
    int va = *(const int *)a;
    int vb = *(const int *)b;
    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

/* Compte le nombre de valeurs distinctes dans un tableau trie */
int compter_uniques(int *ids, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(ids, n, sizeof(int), comparer_ids);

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

    int capacite_ids = 1024;
    int nb_ids = 0;
    int *ids_collisions = malloc(capacite_ids * sizeof(int));
    if (ids_collisions == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        exit(1);
    }

    rewind(fichier);

    /* On saute la premiere ligne (en-tetes) */
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        free(ids_collisions);
        printf(" Fichier vide ou illisible.\n");
        exit(2);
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
            int collision_id = atoi(champ);


            /* Passe les colonnes 2, 3, 4 pour arriver au debut de la colonne 5 (severity) */
            int col = 1;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            /* Colonne 5 : severity */
            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            /*printf(" annee=%d id=%d sev=%d\n", annee, collision_id, sev);*/
            if (sev >= 1 && sev <= 4) {
                casetr->victimes_par_severite[sev - 1]++;
            }

            /* Enregistre l'accident quelle que soit la gravite (y compris 0) */
            if (nb_ids == capacite_ids) {
                capacite_ids *= 2;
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
