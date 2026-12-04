#include "csv.h"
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

// Lit une case de la ligne jusqu'au prochain ';' et fait avancer 'position'
void lire_case(char* ligne, int* position, char* resultat) {
    int k = 0;

    while (ligne[*position] != '\0' && ligne[*position] != ';') {
        resultat[k] = ligne[*position];
        k++;
        (*position)++;
    }
    resultat[k] = '\0';

    // Si on s'est arrete sur un ';', on le saute pour la case suivante
    if (ligne[*position] == ';') {
        (*position)++;
    }
}

// Convertit le texte d'une case en entier (-1 si la case est vide)
int lire_nombre(char* texte) {
    if (texte[0] == '\0') {
        return -1;
    }
    return atoi(texte);
}

int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee) {
    char ligne[512];
    char case_texte[64];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';

        if (strncmp(ligne, "year", 4) == 0 || ligne[0] == '\0') {
            continue;
        }

        int position = 0;

        lire_case(ligne, &position, case_texte);
        donnee->annee = lire_nombre(case_texte);

        lire_case(ligne, &position, donnee->id_accident);
        lire_case(ligne, &position, donnee->id_vehicule);

        lire_case(ligne, &position, case_texte);
        donnee->emplacement = lire_nombre(case_texte);

        lire_case(ligne, &position, case_texte);
        donnee->type_usager = lire_nombre(case_texte);

        lire_case(ligne, &position, case_texte);
        donnee->gravite = lire_nombre(case_texte);

        lire_case(ligne, &position, case_texte);
        donnee->genre = lire_nombre(case_texte);

        lire_case(ligne, &position, case_texte);
        donnee->annee_naissance = lire_nombre(case_texte);

        lire_case(ligne, &position, case_texte);
        donnee->motif = lire_nombre(case_texte);

        if (donnee->annee > 0 && donnee->id_accident[0] != '\0') {
            return 1;
        }
    }

    return 0;
}
