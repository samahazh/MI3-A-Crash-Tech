#ifndef ANNEE_H
#define ANNEE_H

// Structure pour stocker les stats d'une annee
typedef struct {
    int nb_accidents;
    int gravite[4];
} DonneesAnnee;

void afficher_records_annees(DonneesAnnee tableau[20]);
void lancer_mode_annee(char* chemin_fichier);

#endif
