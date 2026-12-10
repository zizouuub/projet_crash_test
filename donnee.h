//rajouter la securisation du dossier pour que l'ouverture ne se fait pas en deux fois donc #ifndef DONNEE_H
// et #define DONNEE_H le faire dans les autres .h aussi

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
int calculer_age(Donnee d); // Rajoute pour AGE_DATA
#endif
