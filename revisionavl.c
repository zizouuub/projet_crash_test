#include <stdio.h>
#include <stdlib.h>

typedef struct arbre {
    int elmt;
    struct arbre* fg;
    struct arbre* fd;
    int equilibre;
} Arbre;

typedef Arbre* PArbre;

PArbre insertionAVL(PArbre a, int e, int* h) {
    if (a == NULL) {
        *h = 1;
        return creationArbre(e);
    } else if (e < a->elmt) {
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;
    } else if (e > a->elmt) {
        a->fd = insertionAVL(a->fd, e, h);
    } else {
        *h = 0;
        return a;
    }
    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}


PArbre suppMinAVL(PArbre a, int* h, int* pe) {
    PArbre tmp;
    if (a->fg == NULL) {
        *pe = a->elmt;
        *h = -1;
        tmp = a;
        a = a->fd;
        free(tmp);
        return a;
    } else {
        a->fg = suppMinAVL(a->fg, h, pe);
        *h = -*h;
    }
    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        if (a->equilibre == 0) {
            *h = -1;
        } else {
            *h = 0;
        }
    }
    a = equilibrerAVL(a);
    return a;
}


PArbre suppressionAVL(PArbre a, int e, int* h) {
    if (a == NULL) {
        *h = 0;
        return a;
    } else if (e > a->elmt) {
        a->fd = suppressionAVL(a->fd, e, h);
    } else if (e < a->elmt) {
        a->fg = suppressionAVL(a->fg, e, h);
        *h = -*h;
    } else if (a->fd != NULL) {
        a->fd = suppMinAVL(a->fd, h, &a->elmt);
    } else {
        PArbre tmp = a;
        a = a->fg;
        free(tmp);
        *h = -1;
        return a;
    }
    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        if (a->equilibre == 0) {
            *h = -1;
        } else {
            *h = 0;
        }
    }
    a = equilibrerAVL(a);
    return a;
}
    
int max2(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

int max3(int a, int b, int c) {
    int m = a;
    if (b > m) {
        m = b;
    }
    if (c > m) {
        m = c;
    }
    return m;
}

int min2(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

int min3(int a, int b, int c) {
    int m = a;
    if (b < m) {
        m = b;
    }
    if (c < m) {
        m = c;
    }
    return m;
}

PArbre rotationGauche(PArbre a) {
    PArbre pivot;
    int eq_a, eq_p;
    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - max(eq_p, 0) - 1;
    pivot->equilibre = min(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    a = pivot;
    return a;
}

PArbre rotationDroite(PArbre a) {
    PArbre pivot;
    int eq_a, eq_p;
    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - min2(eq_p, 0) + 1;
    pivot->equilibre = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
    a = pivot;
    return a;
}

PArbre doubleRotationGauche(PArbre a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

PArbre doubleRotationDroite(PArbre a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

PArbre equilibrerAVL(PArbre a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0)
            return rotationGauche(a);
        else{
            return doubleRotationGauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0)
            return rotationDroite(a);
        else
            return doubleRotationDroite(a);
    }
    return a;
}

