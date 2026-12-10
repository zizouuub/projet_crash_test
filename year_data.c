//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");
//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}//range tout c'est n'importe comment
#include "year_data.h"

int recupanne() {
    int tmp = 0;
    printf("met l'annee\n");

    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}
    if (scanf("%d", &tmp)!= 1 ||tmp < 2005 || tmp > 2024) {
        printf("Choix invalide, recommence.\n");
        return recupanne();
    }
    return tmp;
}
void recupdonner(StatsAnnee* casetr, int annee, FILE* fichier) {
    if(casetr == NULL || fichier == NULL) {
        exit(5);
    }
    casetr->annee = annee;
    casetr->nb_accidents = 0;
    char ligne[100]; 
    char champ[32];
    for (int k = 0; k < 4; k++) {
        casetr->victimes_par_severite[k] = 0;
    }
    rewind(fichier);

    /* la on skip la ligne 1*/
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return;
    }

    /* La ca commence */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        /* on verif l'annee*/
        int i = 0;
        int j = 0;
        while (ligne[i] != '\0' && ligne[i] != ';' && j < 31) {
            champ[j++] = ligne[i++];
        }
        champ[j] = '\0';

        if (atoi(champ) == annee) {
            /* on va a la severite  */
            int col = 0;
            while (ligne[i] != '\0' && col < 5) {
                if (ligne[i] == ';') {
                    col++;
                }
                i++;
            }

            j = 0;
            while (ligne[i] != '\0' && ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r' && j < 31) {
                champ[j++] = ligne[i++];
            }
            champ[j] = '\0';

            int sev = atoi(champ);
            if (sev >= 1 && sev <= 4) {
                casetr->nb_accidents++;
                casetr->victimes_par_severite[sev - 1]++;
            }
        }
    }
}
int main(int argc, char *argv[]) {
    //  verife qu'on lance avec 3 truc en parametre
    if (argc != 3) {
        printf("Utilisation : %s YEAR_DATA <nom_du_fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatsAnnee stats[20];
        int anne = recupanne();
        if (anne == -1) {
            printf("Erreur de saisie.\n");
            return 1;
        }

        // la on commmence avec le fichier
        FILE *fichier = fopen(argv[2], "r");
        if (fichier == NULL) {
            printf("peut pas ouvrir fichier : %s\n", argv[2]);
            return 1;
        }

        int idx = anne - 2005;
        recupdonner(&stats[idx], anne, fichier);
        printf("Annee %d : %d accidents\n", stats[idx].annee, stats[idx].nb_accidents);
        for (int k = 0; k < 4; k++) {
            printf("  Severite %d : %d\n", k + 1, stats[idx].victimes_par_severite[k]);
        }

        fclose(fichier);
    } else {
        printf("Traitement inconnu : %s\n", argv[1]);
        return 1;
    }

    return 0;
}
