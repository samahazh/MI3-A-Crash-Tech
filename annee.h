#ifndef ANNEE_H
#define ANNEE_H

typedef struct {
    int nb_accidents;
    int gravite[4];
} DonneesAnnee;

typedef struct IdVue {
    char id[16];
    struct IdVue* suivant;
} IdVue;

int deja_vu(IdVue* liste, char* id);
IdVue* ajouter_id(IdVue* liste, char* id);
void liberer_ids(IdVue* liste);

void initialiser_tableau(DonneesAnnee* tableau);
void afficher_stats_annee(DonneesAnnee* tableau, int annee);
void lancer_mode_annee(char* chemin_fichier);

#endif
