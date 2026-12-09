#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Représente une ligne parsée du CSV (un usager impliqué dans un accident)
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
// Retourne 1 si une ligne valide est lue, 0 à la fin du fichier
int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee);
int convertir_nombre(char* texte);

#endif
