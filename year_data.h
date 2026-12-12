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

int recupanne(void);
void recupdonner(StatsAnnee *casetr, int annee, FILE *fichier);
void executer_year_data(FILE *fichier);

#endif
