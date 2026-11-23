#include <stdio.h>
#include <stdlib.h>

typedef struct arbre{
    int elmt;
    struct arbre* fg;
    struct arbre* fd;
    int equilibre;
}Arbre;

typedef Arbre* PArbre;

PArbre creerArbre(int r) {
    PArbre noeud = (PArbre)malloc(sizeof(Arbre));
    if (noeud == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }
    noeud->elmt = r;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;
    return noeud;
}

int recherche(PArbre a, int e) {
    if (a == NULL) {
        return 0;
    }else if(a->elmt == e ){
        return 1;
    }else if (e <= a->elmt){
        return recherche(a->fg, e);
    }else{
        return recherche(a->fd, e);
    }
}

PArbre inserabr(PArbre a, int e) {
    if (a == NULL) {
        return creerArbre(e);
    } else if (e < a->elmt) {
        a->fg = inserabr(a->fg, e);
    } else if (e > a->elmt) {
        a->fd = inserabr(a->fd, e);
    }
    return a;
}


PArbre inserabriterative(PArbre a, int e) {
    if (a == NULL) {
        return creerArbre(e);
    }
    PArbre p1 = a;
    while (p1 != NULL) {
        if (e < p1->elmt) {
            if (p1->fg == NULL) {
                p1->fg = creerArbre(e);
                break;
            }
            p1 = p1->fg;
        } else if (e > p1->elmt) {
            if (p1->fd == NULL) {
                p1->fd = creerArbre(e);
                break;
            }
            p1 = p1->fd;
        } 
    }
    return a;
}

PArbre suppression(PArbre a, int e) {
    if (a == NULL)
        return a;
    if (e > a->elmt) {
        a->fd = suppression(a->fd, e);
    }
    else if (e < a->elmt) {
        a->fg = suppression(a->fg, e);
    }
    else { // trouvé
        if (a->fg == NULL) {
            PArbre tmp = a;
            a = a->fd;
            free(tmp);
        }
        else {
            a->fg = suppMax(a->fg, &a->elmt);
        }
    }
    return a;
}


PArbre suppMax(PArbre a, int *pe) {
    if (a->fd != NULL) {
        a->fd = suppMax(a->fd, pe);
    }
    else {
        *pe = a->elmt;
        PArbre tmp = a;
        a = a->fg;
        free(tmp);
    }
    return a;
}
