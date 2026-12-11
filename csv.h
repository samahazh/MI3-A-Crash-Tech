#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure pour stocker les infos d'une ligne du fichier CSV
typedef struct {
    int annee;
    char id_accident[16];
    char id_vehicule[16];
    int emplacement;
    int type_usager;
    int gravite;
    int genre;
    int annee_naissance;
    int motif;
} DonneesLigne;

FILE* ouvrir_fichier_csv(char* nom_fichier);
int convertir_nombre(char* texte);
int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee);

#endif
