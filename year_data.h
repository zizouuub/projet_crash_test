#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int annee;
    int nb_accidents;
    int victimes_par_severite[4];
} StatsAnnee;

void vide_inutile(void);
int recupanne(void);
int comparer_ids(const void *a, const void *b);
int compter_uniques(int *ids, int n);
void recupdonner(StatsAnnee *casetr, int annee, FILE *fichier);
void afficher_stats_annee(const StatsAnnee *s);
void executer_year_data(FILE *fichier);

#endif
