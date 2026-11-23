#include<stdio.h>
#include<stdlib.h>

typedef struct arbre{
    int elmt;
    struct arbre* fg;
    struct arbre* fd;
}Arbre;

typedef Arbre* PArbre;

typedef struct chainon{
    PArbre valeur;
    struct chainon *suivant;
} Chainon;


typedef struct {
    Chainon* debut;              // premier client (celui qui passe en caisse)
    Chainon* fin;                // dernier client arrivé
    int taille;                 // nombre total de clients
} File;

Chainon* creation_chainon(PArbre a) {
    Chainon *pt = (Chainon *)malloc(sizeof(Chainon));
    if (pt == NULL) {   // securisation
        exit(1);
    }
    pt->valeur = a;         // il contient l'entier a saisi par l'utilisateur (voir main)
    pt->suivant = NULL;    // il pointe vers NULL car il n'y a pas de suivant
    return pt;
}

File* creerFile() {
    File* f = malloc(sizeof(File));
    if (f == NULL) {
        exit(1);
    }
    f->debut = NULL;
    f->fin = NULL;
    f->taille = 0;
    return f;
}

void enfiler(File* pf, PArbre v) {
    if (pf == NULL) {
        exit(1);
    }
    Chainon* nv = creation_chainon(v);
    if (nv == NULL) {
        exit(4);
    }
    if (pf->fin == NULL) { // file vide
        pf->debut = nv;
        pf->fin = nv;
    } else {
        pf->fin->suivant = nv;
        pf->fin = nv;
    }
    pf->taille++;
}

PArbre defiler(File* pf) {
    if (pf == NULL || pf->debut == NULL) {
        exit(1);
    }
    Chainon* tmp = pf->debut;
    PArbre v = tmp->valeur;
    pf->debut = tmp->suivant;
    if (pf->debut == NULL) { // file devient vide
        pf->fin = NULL;
    }
    free(tmp);
    pf->taille--;
    return v;
}

int fileVide(File* f) {
    return (f == NULL || f->debut == NULL);
}

Arbre* creerArbre(int r) {
    Arbre* noeud = (Arbre*)malloc(sizeof(Arbre));
    if (noeud == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }
    noeud->elmt = r;
    noeud->fg = NULL; // aucun fils gauche au départ
    noeud->fd = NULL; // aucun fils droit au départ
    return noeud;
}

int element(PArbre a) {
    if (a == NULL) {
        printf("Erreur : arbre vide\n");
        exit(1);
    }
    return a->elmt;
}

int estVide(PArbre a) {
    return (a == NULL);
}

int estFeuille(PArbre a) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    }
    if (a->fg == NULL && a->fd == NULL) {
        return 1; // VRAI
    } else {     
        return 0; // FAUX
    }
}

int existeFilsDroit(PArbre a) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    } 
    else if (a->fd == NULL) {
        return 0; // FAUX → pas de fils droit
    } 
    else {
        return 1; // VRAI → il y a un fils droit
    }
}

int existeFilsGauche(PArbre a) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    } 
    else if (a->fg == NULL) {
        return 0; // FAUX → pas de fils gauche
    } 
    else {
        return 1; // VRAI → il y a un fils gauche
    }
}

PArbre filsDroit(PArbre a) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    }
    else if (existeFilsDroit(a)){
        return a->fd;
    }
    else{
        return NULL;
    }
}

PArbre filsGauche(PArbre a) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    }
    else if (existeFilsGauche(a)){
        return a->fg;
    }else{
        return NULL;
    }
}

void modifierElement(PArbre a, int r) {
    if (a == NULL) {
        printf("Erreur : pointeur NULL\n");
        exit(1);
    } else {
        a->elmt = r;
    }
}

int ajouterFilsGauche(PArbre a, int r) {
    if (a == NULL){
        exit(3);
    }else if (!existeFilsGauche(a)) {
        a->fg = creerArbre(r);
        return 1;
    } else{
        return 0;
    }
}

int ajouterFilsDroit(PArbre a, int r) {
    if (a == NULL){
        exit(6);
    }else if (!existeFilsDroit(a)) {
        a->fd = creerArbre(r);
        return 1;
    } else{
        return 0;
    }
}

void supprimerFilsGauche(PArbre a);

void supprimerFilsDroit(PArbre a) {
    if (a == NULL) {
        exit(1);
    } else if (existeFilsDroit(a)) {
        if (existeFilsGauche(a->fd)){
            supprimerFilsGauche(a->fd);
        }
        if (existeFilsDroit(a->fd)){
            supprimerFilsDroit(a->fd);
        }
        free(a->fd);
        a->fd = NULL; 
    }
}

void supprimerFilsGauche(PArbre a) {
    if (a == NULL) {
        exit(1);
    } else if (existeFilsGauche(a)) {
        if (existeFilsGauche(a->fg)){
            supprimerFilsGauche(a->fg);
        }
        if (existeFilsDroit(a->fg)){
            supprimerFilsDroit(a->fg);
        }
        free(a->fg);
        a->fg = NULL;
    }
}

void traiter(PArbre a) {
    printf("%d ", a->elmt);
}

void parcoursPrefixe(PArbre a) {
    if (a != NULL) {
        traiter(a);
        parcoursPrefixe(a->fg);
        parcoursPrefixe(a->fd);
    }
}

void parcoursInfixe(PArbre a) {
    if (a != NULL) {
        parcoursInfixe(a->fg);
        traiter(a);
        parcoursInfixe(a->fd);
    }
}

void parcoursSufixe(PArbre a) {
    if (a != NULL) {
        parcoursSufixe(a->fg);
        parcoursSufixe(a->fd);
        traiter(a);
    }
}

void parcoursLargeur(PArbre a) {
    if (!estVide(a)) {
        File* f = creerFile(); 
        enfiler(f, a);
        while (!fileVide(f)) {
            PArbre noeud = defiler(f);
            traiter(noeud);
            if (existeFilsGauche(noeud)){
                enfiler(f, noeud->fg);
            }
            if (existeFilsDroit(noeud)){
                enfiler(f, noeud->fd);
            }
        }
        free(f);
    }
}

PArbre modifierRacine(PArbre a, int e){
    if(a == NULL){
        exit(1);
    }
    a->elmt = e;
    return a;
}

int nbfeuille(PArbre a){
    if(a == NULL){
        return 0;
    }
    if(estFeuille(a)){
        return 1;
    }
    return nbfeuille(a->fg) + nbfeuille(a->fd);
}


int taillearbre (PArbre a){
    if(a == NULL){
        exit(1);
    }
    if( a->fg == NULL && a->fd == NULL){
        return 0;
    }
    return 1 + taillearbre(a->fg) + taillearbre(a->fd); //verif si y a dans le cm si on met pas return 0 et pas 1 
}

int hauteur(PArbre a) {
    if (a == NULL) {
        return -1;
    }
    int hg = hauteur(a->fg);
    int hd = hauteur(a->fd);
    if (hg > hd){
        return hg + 1;
    }else{
        return hd + 1;
    }
}




int estFiliforme(PArbre a) {
    if (a == NULL){
        return 1;    // arbre vide = filiforme
    }
    int fg = existeFilsGauche(a);
    int fd = existeFilsDroit(a);
    // Si le noeud a deux fils → PAS filiforme
    if (fg && fd){
        return 0;
    }
    // Vérifier le(s) fils existant(s)
    return estFiliforme(a->fg) && estFiliforme(a->fd);
}

int estPeigneGauche(PArbre a) {
    if (a == NULL){
        return 1;  // arbre vide = peigne gauche
    }
    if (existeFilsDroit(a)){
        return 0;  // fils droit impossible
    }
    return estPeigneGauche(a->fg);
}

PArbre constrPeigneGauche(int h) {
    if (h < 0){
        return NULL;
    }
    // valeur aléatoire entre 0 et 10
    PArbre racine = creerArbre(rand() % 11);
    PArbre courant = racine;
    for (int i = 1; i <= h; i++) {
        courant->fg = creerArbre(rand() % 11);
        courant = courant->fg;
    }
    return racine;
}