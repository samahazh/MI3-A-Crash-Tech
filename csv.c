#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
- Ouvre le fichier CSV pour le lire.
- Arrête le programme si le fichier n'existe pas.
- Paramètres : le nom du fichier.
- Renvoie : le fichier ouvert.
 */
FILE* ouvrir_fichier_csv(char* nom_fichier) {
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf(ROUGE GRAS "[ERREUR] Impossible d'ouvrir le fichier %s\n" RESET, nom_fichier);
        exit(1);
    }
    return fichier;
}

/*
- Transforme un texte en nombre entier.
- Paramètres : le texte à transformer.
- Renvoie : le nombre, ou -1 si la case était vide.
 */
int convertir_nombre(char* texte) {
    if (texte[0] == '\0') {
        return -1;
    }
    return atoi(texte);
}

/*
- Lit une ligne du fichier CSV et sépare les 9 colonnes.
- Saute les lignes vides et la première ligne avec les titres.
- Paramètres : le fichier ouvert, la structure où on range les infos.
- Renvoie : 1 si une ligne a été lue, 0 si on est à la fin du fichier.
 */
int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee) {
    char ligne[512];
    char colonnes[9][64];

    while (fgets(ligne, 512, fichier) != NULL) {
        // On enleve les sauts de ligne '\n' et '\r' :
        int i = 0;
        while (ligne[i] != '\0') {
            if (ligne[i] == '\n' || ligne[i] == '\r') {
                ligne[i] = '\0';
            }
            i++;
        }

        // On saute si la ligne est vide ou si c'est l'en-tete :
        if (ligne[0] == '\0' || (ligne[0] == 'y' && ligne[1] == 'e' && ligne[2] == 'a' && ligne[3] == 'r')) {
            continue;
        }

        // On decoupe la ligne a chaque ';' :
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

        // On range tout dans la structure :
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
