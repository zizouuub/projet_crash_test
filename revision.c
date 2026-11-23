#include<stdlib.h>
#include<stdio.h>

typedef struct chainon {
    int nb;
    struct chainon *suiv;
} Chainon;

Chainon* creation_chainon (int a){
    Chainon *pt = (Chainon *) malloc (sizeof(Chainon));
    if (pt == NULL) {   // securisation
        exit(1);
    }
    pt->nb = a;         // il contient l'entier a saisi par l'utilisateur (voir main)
    pt->suiv = NULL;    // il pointe vers NULL car il n'y a pas de suivant
    return pt;
}

void affichelist(Chainon* pliste){
    while(pliste != NULL){
        printf("%d ", pliste->nb);
        pliste = pliste->suiv; 
    }
    printf("\n");
}


void destruction(Chainon* pliste) {
    if(pliste == NULL) {
        exit(1);
    }
    pliste->nb = 0x5A5A5A5A;
    pliste->suiv = NULL;
    free(pliste);
}


// Insertion en tête 
Chainon* insertDebut(Chainon* pliste, int a) {
    if (pliste == NULL) {
        return creation_chainon(a);
    }else {
        Chainon* nv = creation_chainon(a);
            if(nv == NULL) {
            exit(4);
        }
        nv->suiv = pliste;
        return nv;
    }
}

Chainon* insertFin(Chainon* pliste, int v) {
    if (pliste == NULL) {
        return creation_chainon(v);
    }
    else{
        Chainon* nv = creation_chainon(v);
        Chainon* pt = pliste;
        while (pt->suiv != NULL) {
            pt = pt->suiv;
        }
        pt->suiv = nv;
        return pliste;
    }
}

//Elle supprime la tete de la liste et retourne la nouvelle tete 
Chainon* supprimerfirst(Chainon* pliste, int* pv){ // supprimer le premier elmts
    if(pliste == NULL) {
        exit(1);
    }
    Chainon *tmp = pliste;
    pliste = pliste->suiv; 
    *pv = tmp->nb; 
    destruction(tmp);
    return pliste;
}

void destroyfulllist( Chainon* pliste){
    int v; 
    while (pliste != NULL){
        pliste= supprimerfirst (pliste, &v);
    }
}

//elle supprime le dernier element et retourne la tete
Chainon* supprimerend (Chainon* pliste, int *pv){
    int v = 0; // faut lui donner une valeur initiale
    if(pliste == NULL || pv == NULL){
        exit(2);
    }
    if(pliste->suiv == NULL){
        v = pliste->nb;
        destruction(pliste);
        *pv = v;
        return NULL; // si on supprime le seul noeud on retourne NULL car liste vide
    }
    if (pliste->suiv != NULL){
        Chainon* pt = pliste;
        while (pt->suiv->suiv != NULL){
            pt = pt->suiv;
        }
        Chainon* tmp = pt->suiv;
        v = tmp->nb;
        pt->suiv = NULL;
        destruction (tmp);
        *pv = v;
    }
    return pliste;
}

//supprime la premiere occurence de la valeur v 
Chainon *supprimerfirstoccu(Chainon* pliste, int v){ //supprimer pour tous les chainons 
    int a; //valeur temporaire pour recevoir la valeur supprimée
    if(pliste == NULL) {
        exit(1);
    }
    if (pliste->nb == v){
        pliste = supprimerfirst(pliste, &a); //il faut passer l adresse de a car on veut modifier a dans supprimerfirst
    } else{
        Chainon* pt = pliste;
        while (pt->suiv != NULL && pt->suiv->nb != v){
            pt = pt->suiv;
        }
        if (pt->suiv != NULL){
            Chainon* tmp = pt->suiv;
            pt->suiv = tmp->suiv;
            destruction(tmp);
        }
    }
    // return list 
    return pliste;
}

//supprime tous les noeuds dont la valeur est == v 
Chainon* supprimerall(Chainon* pliste, int v){ //supprimer pour tous les chainons 
    //locals
    int a;
    if(pliste == NULL) {
        exit(1);
    }
    // if premier valeur ok
    while(pliste!=NULL && pliste->nb == v){
        pliste = supprimerfirst(pliste, &a);
    }
    if( pliste != NULL){
        Chainon* pt = pliste;
        do{
            while(pt->suiv != NULL && pt->suiv->nb != v){
                pt = pt->suiv;
            }
            if(pt->suiv != NULL){
                Chainon* tmp = pt->suiv;
                pt->suiv = tmp->suiv;
                destruction(tmp);
            }
        }while (pt->suiv != NULL);
    }
    // return list
    return pliste;
}

Chainon* reverse_new(Chainon* pliste) {
    Chainon* nouv = NULL;
    Chainon* pt = pliste;
    while (pt) {
        nouv = insertDebut(nouv, pt->nb);
        pt = pt->suiv;
    }
    return nouv;
}

Chainon *trie (Chainon *pliste, int a){
    Chainon *nv = creation_chainon(a);
    if(nv == NULL){
       exit(5);
    }
    Chainon *pt = pliste;
    if (pliste == NULL || a < pliste->nb) {
        nv->suiv = pliste;
        return nv;
    }
    while (pt->suiv != NULL && pt->suiv->nb < a) {
        pt = pt->suiv;
    }
    nv->suiv = pt->suiv;
    pt->suiv = nv;
    return pliste;
}

Chainon* freelist(Chainon* pliste, int* pv) {
    Chainon* tmp = pliste;
    *pv = tmp->nb;
    pliste = pliste->suiv;
    free(tmp);
    return pliste;
}
