#include "avl.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

// Retourne 0 si le pointeur est NULL
int hauteur_avl(DonneesAccident* noeud) {
    if (noeud == NULL) {
        return 0;
    }
    return noeud->hauteur;
}

int maximum_avl(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

// Recalcule la hauteur à partir du plus haut sous-arbre enfant
void maj_hauteur_avl(DonneesAccident* noeud) {
    int gauche = hauteur_avl(noeud->gauche);
    int droite = hauteur_avl(noeud->droite);
    noeud->hauteur = 1 + maximum_avl(gauche, droite);
}

// Rotation droite pour corriger un déséquilibre à gauche
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->gauche;
    noeud->gauche = pivot->droite;
    pivot->droite = noeud;
    // Mettre à jour 'noeud' avant 'pivot' car 'noeud' devient son enfant
    maj_hauteur_avl(noeud);
    maj_hauteur_avl(pivot);
    return pivot;
}

// Rotation gauche pour corriger un déséquilibre à droite
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->droite;
    noeud->droite = pivot->gauche;
    pivot->gauche = noeud;
    maj_hauteur_avl(noeud);
    maj_hauteur_avl(pivot);
    return pivot;
}

// Rééquilibre le nœud si |hauteur_gauche - hauteur_droite| > 1
DonneesAccident* equilibrer_avl(DonneesAccident* noeud) {
    maj_hauteur_avl(noeud);
    int equilibre = hauteur_avl(noeud->gauche) - hauteur_avl(noeud->droite);

    if (equilibre > 1) {
        // Double rotation si le sous-arbre gauche penche à droite
        if (hauteur_avl(noeud->gauche->gauche) < hauteur_avl(noeud->gauche->droite)) {
            noeud->gauche = rotation_gauche_avl(noeud->gauche);
        }
        return rotation_droite_avl(noeud);
    }

    if (equilibre < -1) {
        // Double rotation si le sous-arbre droit penche à gauche
        if (hauteur_avl(noeud->droite->droite) < hauteur_avl(noeud->droite->gauche)) {
            noeud->droite = rotation_droite_avl(noeud->droite);
        }
        return rotation_gauche_avl(noeud);
    }

    return noeud;
}

// Insère une clé unique dans l'arbre AVL puis rééquilibre au retour de la récursion
DonneesAccident* inserer_accident_avl(DonneesAccident* racine, long long cle) {
    if (racine == NULL) {
        DonneesAccident* nouveau = malloc(sizeof(DonneesAccident));
        if (nouveau == NULL) {
            printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
            exit(1);
        }
        nouveau->cle = cle;
        nouveau->liste_vehicules = NULL;
        nouveau->gauche = NULL;
        nouveau->droite = NULL;
        nouveau->hauteur = 1;
        return nouveau;
    }

    if (cle == racine->cle) {
        return racine;
    }

    if (cle < racine->cle) {
        racine->gauche = inserer_accident_avl(racine->gauche, cle);
    } else {
        racine->droite = inserer_accident_avl(racine->droite, cle);
    }

    return equilibrer_avl(racine);
}

// Recherche itérative d'un nœud par clé (retourne NULL si absent)
DonneesAccident* rechercher_accident_avl(DonneesAccident* racine, long long cle) {
    DonneesAccident* courant = racine;
    while (courant != NULL) {
        if (cle == courant->cle) {
            return courant;
        }
        if (cle < courant->cle) {
            courant = courant->gauche;
        } else {
            courant = courant->droite;
        }
    }
    return NULL;
}
