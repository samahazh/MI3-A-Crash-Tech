#include "csv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE* ouvrir_fichier_csv(const char* nom_fichier) {
    FILE* f = fopen(nom_fichier, "r");

    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }

    return f;
}

// Découpe la ligne au prochain ';' même si la case est vide
static char* champ_suivant(char** curseur) {
    if (*curseur == NULL) {
        return "";
    }
    char* debut = *curseur;
    char* sep = strchr(debut, ';');
    if (sep != NULL) {
        *sep = '\0';
        *curseur = sep + 1;
    } else {
        *curseur = NULL;
    }
    return debut;
}

// Convertit un champ en entier, ou retourne -1 s'il est vide ou non numérique
static int lire_entier_champ(const char* texte) {
    if (texte == NULL || texte[0] == '\0') {
        return -1;
    }
    char* fin = NULL;
    long val = strtol(texte, &fin, 10);
    if (fin == texte) {
        return -1;
    }
    return (int)val;
}

int lire_ligne_csv(FILE* fichier, DonneesLigne* donnee) {
    char ligne[512];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';

        // Ignore l'en-tête ou les lignes vides
        if (strncmp(ligne, "year", 4) == 0 || ligne[0] == '\0') {
            continue;
        }

        char* curseur = ligne;

        donnee->annee = lire_entier_champ(champ_suivant(&curseur));

        const char* id_acc = champ_suivant(&curseur);
        strncpy(donnee->id_accident, id_acc, 15);
        donnee->id_accident[15] = '\0';

        const char* id_veh = champ_suivant(&curseur);
        strncpy(donnee->id_vehicule, id_veh, 15);
        donnee->id_vehicule[15] = '\0';

        donnee->emplacement     = lire_entier_champ(champ_suivant(&curseur));
        donnee->type_usager     = lire_entier_champ(champ_suivant(&curseur));
        donnee->gravite         = lire_entier_champ(champ_suivant(&curseur));
        donnee->genre           = lire_entier_champ(champ_suivant(&curseur));
        donnee->annee_naissance = lire_entier_champ(champ_suivant(&curseur));
        donnee->motif           = lire_entier_champ(champ_suivant(&curseur));

        // La ligne est valide tant que l'année et l'ID accident sont présents
        if (donnee->annee > 0 && donnee->id_accident[0] != '\0') {
            return 1;
        }
    }

    return 0;
}


awk -F';' '$1 ~ /^[0-9]+$/ && $8 ~ /^[0-9]+$/ && ($1 - $8 == 0) { print "type=" $5 " genre=" $7 }' cy_crash_tech_big_shuffled.csv | sort | uniq -c
