#include "avl.h"
#include <stdlib.h>

/* Hauteur stockee dans equilibre (0 pour un sous-arbre vide). */
int hauteur_avl(const DonneesAccident *a) {
    if (a == NULL) {
        return 0;
    }
    return a->equilibre;
}
int maximum_avl(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}
void actualiser_avl(DonneesAccident *a) {
    a->equilibre = 1 + maximum_avl(hauteur_avl(a->gauche), hauteur_avl(a->droite));
}
DonneesAccident *rotation_droite_avl(DonneesAccident *a) {
    DonneesAccident *b = a->gauche;
    a->gauche = b->droite;
    b->droite = a;
    actualiser_avl(a);
    actualiser_avl(b);
    return b;
}
DonneesAccident *rotation_gauche_avl(DonneesAccident *a) {
    DonneesAccident *b = a->droite;
    a->droite = b->gauche;
    b->gauche = a;
    actualiser_avl(a);
    actualiser_avl(b);
    return b;
}
DonneesAccident *equilibrer_avl(DonneesAccident *a) {
    actualiser_avl(a);
    int balance = hauteur_avl(a->gauche) - hauteur_avl(a->droite);
    if (balance > 1) {
        if (hauteur_avl(a->gauche->gauche) < hauteur_avl(a->gauche->droite)) {
            a->gauche = rotation_gauche_avl(a->gauche);
        }
        return rotation_droite_avl(a);
    }
    if (balance < -1) {
        if (hauteur_avl(a->droite->droite) < hauteur_avl(a->droite->gauche)) {
            a->droite = rotation_droite_avl(a->droite);
        }
        return rotation_gauche_avl(a);
    }
    return a;
}
/* Retourne l'accident existant ou nouvellement cree dans *trouve. */
DonneesAccident *inserer_accident_avl(DonneesAccident *racine, long long cle,
                                DonneesAccident **trouve) {
    if (racine == NULL) {
        DonneesAccident *a = calloc(1, sizeof *a);
        if (a == NULL) {
            return NULL;
        }
        a->cle = cle;
        a->equilibre = 1;
        *trouve = a;
        return a;
    }
     if (cle == racine->cle) {
        *trouve = racine;
        return racine;
    }
    if (cle < racine->cle) {
        DonneesAccident *enfant = inserer_accident_avl(racine->gauche, cle, trouve);
        if (!*trouve) {
            return racine;
        }
        racine->gauche = enfant;
    } else {
        DonneesAccident *enfant = inserer_accident_avl(racine->droite, cle, trouve);
        if (!*trouve) {
            return racine;
        }
        racine->droite = enfant;
    }
    return equilibrer_avl(racine);
}
DonneesAccident *rechercher_accident_avl(DonneesAccident *a, long long cle) {
    while (a != NULL && a->cle != cle) {
        if (cle < a->cle) {
            a = a->gauche;
        } else {
            a = a->droite;
        }
    }
    return a;
}
