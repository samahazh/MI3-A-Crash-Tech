#include "avl.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

/*
- Donne la hauteur d'un noeud de l'arbre.
- Paramètres : le noeud dont on veut la hauteur.
- Renvoie : la hauteur du noeud, ou 0 s'il n'existe pas.
*/
int hauteur_avl(DonneesAccident* noeud) {
    if (noeud == NULL) {
        return 0;
    }
    return noeud->hauteur;
}

/*
- Compare deux nombres entiers pour trouver le plus grand.
- Paramètres : les deux nombres a et b.
- Renvoie : le plus grand des deux.
*/
int maximum_avl(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

/*
- Met à jour la hauteur d'un noeud en regardant ses deux fils.
- Paramètres : le noeud à mettre à jour.
*/
void maj_hauteur_avl(DonneesAccident* noeud) {
    int gauche = hauteur_avl(noeud->gauche);
    int droite = hauteur_avl(noeud->droite);
    noeud->hauteur = 1 + maximum_avl(gauche, droite);
}

/*
- Effectue une rotation droite sur un noeud de l'arbre AVL.
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->gauche;
    noeud->gauche = pivot->droite;
    pivot->droite = noeud;
    // On met a jour les hauteurs dans le bon ordre :
    maj_hauteur_avl(noeud);
    maj_hauteur_avl(pivot);
    return pivot;
}

/*
- Effectue une rotation gauche sur un noeud de l'arbre AVL.
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->droite;
    noeud->droite = pivot->gauche;
    pivot->gauche = noeud;
    // On met a jour les hauteurs dans le bon ordre :
    maj_hauteur_avl(noeud);
    maj_hauteur_avl(pivot);
    return pivot;
}

/*
- Vérifie l'équilibre d'un noeud et applique les rotations nécessaires.
- Paramètres : le noeud à vérifier.
- Renvoie : le noeud équilibré.
*/
DonneesAccident* equilibrer_avl(DonneesAccident* noeud) {
    maj_hauteur_avl(noeud);
    int equilibre = hauteur_avl(noeud->gauche) - hauteur_avl(noeud->droite);

    // Cas desequilibre a gauche :
    if (equilibre > 1) {
        if (hauteur_avl(noeud->gauche->gauche) < hauteur_avl(noeud->gauche->droite)) {
            noeud->gauche = rotation_gauche_avl(noeud->gauche);
        }
        return rotation_droite_avl(noeud);
    }

    // Cas desequilibre a droite :
    if (equilibre < -1) {
        if (hauteur_avl(noeud->droite->droite) < hauteur_avl(noeud->droite->gauche)) {
            noeud->droite = rotation_droite_avl(noeud->droite);
        }
        return rotation_gauche_avl(noeud);
    }

    return noeud;
}

/*
- Ajoute un nouvel accident dans l'arbre AVL à la bonne place.
- Rééquilibre l'arbre après l'ajout.
- Paramètres : la racine de l'arbre, la clé de l'accident.
- Renvoie : la nouvelle racine de l'arbre.
 */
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

    // Si l'accident existe deja, on ne le rajoute pas :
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

/*
- Cherche un accident dans l'arbre grâce à sa clé.
- Paramètres : la racine de l'arbre, la clé recherchée.
- Renvoie : l'adresse de l'accident trouvé, ou NULL s'il n'existe pas.
 */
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
