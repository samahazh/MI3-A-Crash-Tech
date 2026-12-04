#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE* ouvrir_fichier_csv(char* nom_fichier) {
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }
    return fichier;
}

int convertir_nombre(char* texte) {
    if (texte[0] == '\0') {
        return -1;
    }
    return atoi(texte);
}

int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee) {
    char ligne[512];
    char colonnes[9][64];

    while (fgets(ligne, 512, fichier) != NULL) {
        // 1. On enleve le retour a la ligne (\n ou \r) a la fin
        int i = 0;
        while (ligne[i] != '\0') {
            if (ligne[i] == '\n' || ligne[i] == '\r') {
                ligne[i] = '\0';
            }
            i++;
        }

        // 2. On ignore la ligne vide ou la premiere ligne "year;..."
        if (ligne[0] == '\0' || (ligne[0] == 'y' && ligne[1] == 'e' && ligne[2] == 'a' && ligne[3] == 'r')) {
            continue;
        }

        // 3. On decoupe la ligne en 9 cases a chaque ';'
        int col = 0;
        int lettre = 0;
        for (int j = 0; ligne[j] != '\0' && col < 9; j++) {
            if (ligne[j] == ';') {
                colonnes[col][lettre] = '\0';
                col++;
                lettre = 0;
            } else {
                colonnes[col][lettre] = ligne[j];
                lettre++;
            }
        }
        colonnes[col][lettre] = '\0';

        // 4. On range chaque case dans la structure
        donnee->annee           = convertir_nombre(colonnes[0]);
        strcpy(donnee->id_accident, colonnes[1]);
        strcpy(donnee->id_vehicule, colonnes[2]);
        donnee->emplacement     = convertir_nombre(colonnes[3]);
        donnee->type_usager     = convertir_nombre(colonnes[4]);
        donnee->gravite         = convertir_nombre(colonnes[5]);
        donnee->genre           = convertir_nombre(colonnes[6]);
        donnee->annee_naissance = convertir_nombre(colonnes[7]);
        donnee->motif           = convertir_nombre(colonnes[8]);

        if (donnee->annee > 0 && donnee->id_accident[0] != '\0') {
            return 1;
        }
    }

    return 0;
}
