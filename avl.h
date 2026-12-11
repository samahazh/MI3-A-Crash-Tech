#ifndef AVL_H
#define AVL_H

#include "accident.h"

// Structure d'un noeud de l'arbre AVL pour stocker un accident
typedef struct Accident {
    long long identifiant;
    DonneesVehicule* liste_vehicules;
    struct Accident* gauche;
    struct Accident* droite;
    int equilibre;
} DonneesAccident;

DonneesAccident* creer_noeud_avl(long long identifiant);
int equilibre_avl(DonneesAccident* noeud);
int maximum_avl(int a, int b);
void maj_equilibre_avl(DonneesAccident* noeud);
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud);
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud);
DonneesAccident* double_rotation_gauche_avl(DonneesAccident* noeud);
DonneesAccident* double_rotation_droite_avl(DonneesAccident* noeud);
DonneesAccident* equilibrer_avl(DonneesAccident* noeud);
DonneesAccident* inserer_accident_avl(DonneesAccident* racine, long long identifiant);
DonneesAccident* rechercher_accident_avl(DonneesAccident* racine, long long identifiant);

#endif
