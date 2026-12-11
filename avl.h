#ifndef AVL_H
#define AVL_H

#include "accident.h"

// Structure d'un noeud de l'arbre AVL pour stocker un accident
typedef struct Accident {
    long long cle;
    DonneesVehicule* liste_vehicules;
    struct Accident* gauche;
    struct Accident* droite;
    int hauteur;
} DonneesAccident;

int hauteur_avl(DonneesAccident* noeud);
int maximum_avl(int a, int b);
void maj_hauteur_avl(DonneesAccident* noeud);
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud);
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud);
DonneesAccident* equilibrer_avl(DonneesAccident* noeud);
DonneesAccident* inserer_accident_avl(DonneesAccident* racine, long long cle);
DonneesAccident* rechercher_accident_avl(DonneesAccident* racine, long long cle);

#endif
