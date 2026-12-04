#ifndef ACCIDENT_H
#define ACCIDENT_H

#include "avl.h"

typedef struct Victime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct Victime* suivant;
} DonneesVictime;

typedef struct Vehicule {
    char id_vehicule[16];
    int motif;
    DonneesVictime* liste_victimes;
    struct Vehicule* suivant;
} DonneesVehicule;

DonneesAccident* inserer_accident_avl(DonneesAccident* racine, long long cle,
                                     DonneesAccident** trouve);
DonneesAccident* rechercher_accident_avl(DonneesAccident* racine, long long cle);

void lancer_mode_accident(const char* chemin_fichier);

#endif
