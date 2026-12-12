#include "avl.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

/*
- Alloue et initialise un nouveau noeud pour l'arbre AVL.
- Paramètres : l'identifiant unique de l'accident.
- Renvoie : l'adresse du nouveau noeud créé.
*/
DonneesAccident* creer_noeud_avl(long long numero_accident) {
    DonneesAccident* nouveau = malloc(sizeof(DonneesAccident));
    if (nouveau == NULL) {
        printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
        exit(1);
    }
    nouveau->identifiant = numero_accident;
    nouveau->liste_vehicules = NULL;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    nouveau->equilibre = 1;
    return nouveau;
}

/*
- Donne la valeur du champ equilibre d'un noeud de l'arbre.
- Paramètres : le noeud dont on veut la valeur.
- Renvoie : la valeur du champ equilibre, ou 0 s'il n'existe pas.
*/
int equilibre_avl(DonneesAccident* noeud) {
    if (noeud == NULL) {
        return 0;
    }
    return noeud->equilibre;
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
- Met à jour le champ equilibre d'un noeud en regardant ses deux fils.
- Paramètres : le noeud à mettre à jour.
*/
void maj_equilibre_avl(DonneesAccident* noeud) {
    int gauche = equilibre_avl(noeud->gauche);
    int droite = equilibre_avl(noeud->droite);
    noeud->equilibre = 1 + maximum_avl(gauche, droite);
}

/*
- Effectue une rotation simple à droite sur un noeud de l'arbre AVL.
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* rotation_droite_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->gauche;
    noeud->gauche = pivot->droite;
    pivot->droite = noeud;
    // On met a jour les equilibres dans le bon ordre :
    maj_equilibre_avl(noeud);
    maj_equilibre_avl(pivot);
    return pivot;
}

/*
- Effectue une rotation simple à gauche sur un noeud de l'arbre AVL.
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* rotation_gauche_avl(DonneesAccident* noeud) {
    DonneesAccident* pivot = noeud->droite;
    noeud->droite = pivot->gauche;
    pivot->gauche = noeud;
    // On met a jour les equilibres dans le bon ordre :
    maj_equilibre_avl(noeud);
    maj_equilibre_avl(pivot);
    return pivot;
}

/*
- Effectue une double rotation à gauche (rotation droite sur le fils droit puis rotation gauche).
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* double_rotation_gauche_avl(DonneesAccident* noeud) {
    noeud->droite = rotation_droite_avl(noeud->droite);
    return rotation_gauche_avl(noeud);
}

/*
- Effectue une double rotation à droite (rotation gauche sur le fils gauche puis rotation droite).
- Paramètres : le noeud déséquilibré.
- Renvoie : la nouvelle racine du sous-arbre.
*/
DonneesAccident* double_rotation_droite_avl(DonneesAccident* noeud) {
    noeud->gauche = rotation_gauche_avl(noeud->gauche);
    return rotation_droite_avl(noeud);
}

/*
- Vérifie l'équilibre d'un noeud et applique les rotations nécessaires.
- Paramètres : le noeud à vérifier.
- Renvoie : le noeud équilibré.
*/
DonneesAccident* equilibrer_avl(DonneesAccident* noeud) {
    maj_equilibre_avl(noeud);
    int difference = equilibre_avl(noeud->gauche) - equilibre_avl(noeud->droite);

    // Cas desequilibre a gauche :
    if (difference > 1) {
        if (equilibre_avl(noeud->gauche->gauche) < equilibre_avl(noeud->gauche->droite)) {
            return double_rotation_droite_avl(noeud);
        }
        return rotation_droite_avl(noeud);
    }

    // Cas desequilibre a droite :
    if (difference < -1) {
        if (equilibre_avl(noeud->droite->droite) < equilibre_avl(noeud->droite->gauche)) {
            return double_rotation_gauche_avl(noeud);
        }
        return rotation_gauche_avl(noeud);
    }

    return noeud;
}

/*
- Ajoute un nouvel accident dans l'arbre AVL à la bonne place et rééquilibre l'arbre.
- Paramètres : le noeud de l'arbre, l'identifiant de l'accident.
- Renvoie : le noeud mis à jour.
*/
DonneesAccident* inserer_accident_avl(DonneesAccident* noeud, long long numero_accident) {
    if (noeud == NULL) {
        return creer_noeud_avl(numero_accident);
    }

    // Si l'accident existe deja, on ne le rajoute pas :
    if (numero_accident == noeud->identifiant) {
        return noeud;
    }

    if (numero_accident < noeud->identifiant) {
        noeud->gauche = inserer_accident_avl(noeud->gauche, numero_accident);
    } else {
        noeud->droite = inserer_accident_avl(noeud->droite, numero_accident);
    }

    return equilibrer_avl(noeud);
}

/*
- Cherche un accident dans l'arbre grâce à son identifiant.
- Paramètres : le noeud de l'arbre, l'identifiant recherché.
- Renvoie : l'adresse de l'accident trouvé, ou NULL s'il n'existe pas.
*/
DonneesAccident* rechercher_accident_avl(DonneesAccident* noeud, long long numero_accident) {
    if (noeud == NULL) {
        return NULL;
    }
    if (numero_accident == noeud->identifiant) {
        return noeud;
    }
    if (numero_accident < noeud->identifiant) {
        return rechercher_accident_avl(noeud->gauche, numero_accident);
    }
    return rechercher_accident_avl(noeud->droite, numero_accident);
}
