#include "annee.h"
#include "csv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct IdVue {
    char id[16];
    struct IdVue* suivant;
} IdVue;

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
    IdVue* temp;
    while (liste != NULL) {
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}

void initialiser_tableau(DonneesAnnee* tab) {
    for (int i = 0; i < 20; i++) {
        tab[i].nb_accidents = 0;
        for (int j = 0; j < 4; j++) {
            tab[i].gravite[j] = 0;
        }
    }
}

void lancer_mode_annee(const char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAnnee tab[20];
    initialiser_tableau(tab);

    IdVue* liste_ids[20];
    for (int i = 0; i < 20; i++) {
        liste_ids[i] = NULL;
    }

    DonneesLigne ligne;
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int i = ligne.annee - 2005;

            if (deja_vu(liste_ids[i], ligne.id_accident) == 0) {
                liste_ids[i] = ajouter_id(liste_ids[i], ligne.id_accident);
                tab[i].nb_accidents++;
            }

            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                tab[i].gravite[ligne.gravite - 1]++;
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
            afficher_stats_annee(tab, choix);
        } else if (choix != 0) {
            printf("Annee hors intervalle [2005, 2024].\n");
        }
    }
}

void afficher_stats_annee(DonneesAnnee* tab, int annee) {
    int i = annee - 2005;
    printf("\n=== Statistiques pour l'annee %d ===\n", annee);
    printf("Nombre total d'accidents : %d\n", tab[i].nb_accidents);
    printf("  - Indemnes (1)       : %d\n", tab[i].gravite[0]);
    printf("  - Tues (2)           : %d\n", tab[i].gravite[1]);
    printf("  - Blesses graves (3) : %d\n", tab[i].gravite[2]);
    printf("  - Blesses legers (4) : %d\n", tab[i].gravite[3]);
}
