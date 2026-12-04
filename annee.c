#include "annee.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int deja_vu(IdVue* liste, char* id) {
    IdVue* courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->id, id) == 0) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

IdVue* ajouter_id(IdVue* liste, char* id) {
    IdVue* nouveau = malloc(sizeof(IdVue));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire\n");
        exit(1);
    }
    strcpy(nouveau->id, id);
    nouveau->suivant = liste;
    return nouveau;
}

void liberer_ids(IdVue* liste) {
    IdVue* temporaire;
    while (liste != NULL) {
        temporaire = liste;
        liste = liste->suivant;
        free(temporaire);
    }
}

void initialiser_tableau(DonneesAnnee* tableau) {
    for (int i = 0; i < 20; i++) {
        tableau[i].nb_accidents = 0;
        for (int j = 0; j < 4; j++) {
            tableau[i].gravite[j] = 0;
        }
    }
}

void lancer_mode_annee(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAnnee tableau[20];
    initialiser_tableau(tableau);

    IdVue* liste_ids[20];
    for (int i = 0; i < 20; i++) {
        liste_ids[i] = NULL;
    }

    DonneesLigne ligne;
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int indice = ligne.annee - 2005;

            if (deja_vu(liste_ids[indice], ligne.id_accident) == 0) {
                liste_ids[indice] = ajouter_id(liste_ids[indice], ligne.id_accident);
                tableau[indice].nb_accidents++;
            }

            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                tableau[indice].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    for (int i = 0; i < 20; i++) {
        liberer_ids(liste_ids[i]);
    }

    char saisie[64];
    int choix = -1;

    while (choix != 0) {
        printf("\nEntrez une annee entre 2005 et 2024 (0 pour quitter) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Saisie invalide.\n");
            choix = -1;
            continue;
        }
        if (choix >= 2005 && choix <= 2024) {
            afficher_stats_annee(tableau, choix);
        } else if (choix != 0) {
            printf("Annee hors intervalle [2005, 2024].\n");
        }
    }
}

void afficher_stats_annee(DonneesAnnee* tableau, int annee) {
    int indice = annee - 2005;
    printf("\n=== Statistiques pour l'annee %d ===\n", annee);
    printf("Nombre total d'accidents : %d\n", tableau[indice].nb_accidents);
    printf("  - Indemnes (1)       : %d\n", tableau[indice].gravite[0]);
    printf("  - Tues (2)           : %d\n", tableau[indice].gravite[1]);
    printf("  - Blesses graves (3) : %d\n", tableau[indice].gravite[2]);
    printf("  - Blesses legers (4) : %d\n", tableau[indice].gravite[3]);
}
