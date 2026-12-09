#ifndef ANNEE_H
#define ANNEE_H

// Structure qui stocke les statistiques d'une annee.
typedef struct {
    int nb_accidents; // Nombre total d'accidents.
    int gravite[4];   // Nombre de victimes pour chaque niveau de gravite.
} DonneesAnnee;

// Lance le mode YEAR_DATA a partir du fichier CSV.
void lancer_mode_annee(char* chemin_fichier);

#endif
