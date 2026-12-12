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

DonneesAccident* creer_noeud_avl(long long numero_accident);
int equilibre_avl(DonneesAccident* noeud);
int maximum_avl(int a, int b);
void maj_equilibre_avl(DonneesAccident* noeud);
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud);
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud);
DonneesAccident* double_rotation_gauche_avl(DonneesAccident* noeud);
DonneesAccident* double_rotation_droite_avl(DonneesAccident* noeud);
DonneesAccident* equilibrer_avl(DonneesAccident* noeud);
DonneesAccident* inserer_accident_avl(DonneesAccident* noeud, long long numero_accident);
DonneesAccident* rechercher_accident_avl(DonneesAccident* noeud, long long numero_accident);

#endif
