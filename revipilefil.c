#include<stdio.h>
#include<stdlib.h>

typedef struct chainon {
    int nb;
    struct chainon *suiv;
} Chainon;

typedef struct {
    Chainon* pliste;
    int taille;
}Pile;

typedef struct {
    Chainon* debut;              // premier client (celui qui passe en caisse)
    Chainon* fin;                // dernier client arrivé
    int taille;                 // nombre total de clients
} File;

Pile* createpile(){
    Pile* p = malloc(sizeof(Pile));
    if(p==NULL){
        exit(1);
    }
    p->pliste = NULL;
    p->taille = 0;
    return p;
}

File* creerFile() {
    File* f = malloc(sizeof(File));
    if (f == NULL) exit(1);
    f->debut = NULL;
    f->fin = NULL;
    f->taille = 0;
    return f;
}

void destructpile(Pile* p){
    if(p==NULL){
        exit (1);
    }
    destroyfulllist(p->pliste);
    p->pliste= NULL;
    p->taille =-1;
    free(p);
}

void affichepile (Pile *p){
    if(p!=NULL){
        affichelist(p->pliste);
    }
}

// DEUX VERSION POUR SUPP PILE
void supppile (Pile *p){ //supp l elemts au sommet de la pile
    int v;
    if (p==NULL){
        exit(1);
    }
    if(p->pliste == NULL){
        exit(2);
    }
    p->pliste = supprimerfirst(p->pliste, &v);
}

void supppile(Pile *p) {
    if (p == NULL || p->pliste == NULL) {
        return; // Ne fait rien si la pile est invalide ou vide
    }
    Chainon* tmp = p->pliste;
    p->pliste = p->pliste->suiv;
    free(tmp);
    p->taille--;
}



void ajtPile(Pile* p, int v){ //ajt une pile au sommet de la pile
    if(p==NULL){
        exit(1);
    }
    p->pliste = insertDebut(p->pliste, v);
}

void empiler( int nb , Pile* ppile){
    if(ppile == NULL){
        exit(1);
    }
    Chainon* nv= creation_chainon(nb);
    nv->suiv= ppile->pliste; // l ancien sommet devient le suivant de nv
    ppile->pliste= nv; //nv devient le nouveau sommet
    ppile->taille++;
}

void affichePile(Pile* p) {
    if (p == NULL || p->pliste == NULL) {
        printf("Pile vide\n");
        exit(1);
    }
    affichelist(p->pliste);
}

void depile(Pile * ppile, int *pv){
    if(ppile == NULL || ppile->pliste==NULL){
        exit(3);
    }
    Chainon* tmp = ppile->pliste;
    *pv = tmp->nb;
    ppile->pliste = tmp->suiv;
    free(tmp);
    ppile->taille--;
}

void enfiler(File* pf, int v){
    if(pf == NULL){
        exit(1);
    }
    Chainon* nv = creation_chainon(v);
    if(nv == NULL){
        exit(4);
    }
    if(pf->fin == NULL){ // file vide
        pf->debut = nv;
        pf->fin = nv;
    } else {
        pf->fin->suiv = nv;
        pf->fin = nv;
    }
    pf->taille++;
}

int defiler(File* pf){
    if(pf == NULL || pf->debut == NULL){
        exit(1);
    }
    Chainon* tmp = pf->debut;
    int v = tmp->nb;
    pf->debut = tmp->suiv;
    if(pf->debut == NULL){ // file devient vide
        pf->fin = NULL;
    }
    free(tmp);
    pf->taille--;
    return v;
}

int fileVide(File* f){
    return (f == NULL || f->debut == NULL);
}