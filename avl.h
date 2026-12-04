
#ifndef AVL_H
#define AVL_H

#include "csv.h"

typedef struct Accident {
    long long cle;
    struct Vehicule* liste_vehicules;
    struct Accident* gauche;
    struct Accident* droite;
    int equilibre;
} DonneesAccident;

int hauteur_avl(const DonneesAccident* a);
int maximum_avl(int a, int b);
void actualiser_avl(DonneesAccident* a);

DonneesAccident* rotation_droite_avl(DonneesAccident* a);
DonneesAccident* rotation_gauche_avl(DonneesAccident* a);
DonneesAccident* equilibrer_avl(DonneesAccident* a);

DonneesAccident* inserer_accident_avl(
    DonneesAccident* racine,
    long long cle,
    DonneesAccident** trouve
);

DonneesAccident* rechercher_accident_avl(
    DonneesAccident* racine,
    long long cle
);

#endif
