#include <stdio.h>

typedef struct donee{
  int annee;
  int id_accident;
  int id_vehicule;
  int place;
  int type_usager;
  int gravite;
  int genre;
  int annee_naissance;
  int motif;
}Donnee;

int lire_entete(FILE *fichier);
int lire_entier(void);
int lire_donnee(FILE *fichier, Donnee *d);
int calculer_age(Donnee d);
#endif
