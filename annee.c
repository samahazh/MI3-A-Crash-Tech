#include "annee.h"
#include "csv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char (*ids)[16];
    int nb_ids;
    int capacite;
} HistoriqueIds;

// Recherche dichotomique : retourne 1 si l'ID existe déjà, 0 sinon,
// et place dans *pos_insertion l'indice où l'insérer pour garder le tableau trié
static int chercher_ou_position(const HistoriqueIds* hist, const char* id, int* pos_insertion) {
    int gauche = 0;
    int droite = hist->nb_ids - 1;

    while (gauche <= droite) {
        int milieu = gauche + (droite - gauche) / 2;
        int cmp = strcmp(hist->ids[milieu], id);

        if (cmp == 0) {
            return 1; // Déjà présent
        } else if (cmp < 0) {
            gauche = milieu + 1;
        } else {
            droite = milieu - 1;
        }
    }

    *pos_insertion = gauche;
    return 0;
}

// Insère l'ID à la bonne position pour maintenir le tableau trié
static void inserer_id_trie(HistoriqueIds* hist, const char* id, int pos) {
    if (hist->nb_ids >= hist->capacite) {
        int nouvelle_capacite = (hist->capacite == 0) ? 1024 : hist->capacite * 2;
        char (*nouveau_tableau)[16] = realloc(hist->ids, (size_t)nouvelle_capacite * sizeof(*nouveau_tableau));
        if (nouveau_tableau == NULL) {
            perror("Erreur d'allocation memoire");
            exit(EXIT_FAILURE);
        }
        hist->ids = nouveau_tableau;
        hist->capacite = nouvelle_capacite;
    }

    // Décale les éléments suivants d'une case vers la droite
    if (pos < hist->nb_ids) {
        memmove(&hist->ids[pos + 1], &hist->ids[pos], (size_t)(hist->nb_ids - pos) * sizeof(*hist->ids));
    }

    strncpy(hist->ids[pos], id, 15);
    hist->ids[pos][15] = '\0';
    hist->nb_ids++;
}

static void liberer_historique(HistoriqueIds* hist) {
    free(hist->ids);
    hist->ids = NULL;
    hist->nb_ids = 0;
    hist->capacite = 0;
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

    DonneesAnnee annees[20];
    initialiser_tableau(annees);

    HistoriqueIds historiques[20];
    for (int i = 0; i < 20; i++) {
        historiques[i].ids = NULL;
        historiques[i].nb_ids = 0;
        historiques[i].capacite = 0;
    }

    DonneesLigne ligne;

    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int index = ligne.annee - 2005;
            int pos = 0;

            if (!chercher_ou_position(&historiques[index], ligne.id_accident, &pos)) {
                inserer_id_trie(&historiques[index], ligne.id_accident, pos);
                annees[index].nb_accidents++;
            }

            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                annees[index].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    for (int i = 0; i < 20; i++) {
        liberer_historique(&historiques[i]);
    }

    char saisie[64];
    int choix = -1;

    while (choix != 0) {
        printf("\nEntrez une annee entre 2005 et 2024 (0 pour quitter) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Erreur : saisie invalide.\n");
            choix = -1;
            continue;
        }

        if (choix >= 2005 && choix <= 2024) {
            afficher_stats_annee(annees, choix);
        } else if (choix != 0) {
            printf("Erreur : annee hors intervalle [2005, 2024].\n");
        }
    }
}

void afficher_stats_annee(DonneesAnnee* tab, int annee) {
    int index = annee - 2005;

    printf("\n=== Statistiques pour l'annee %d ===\n", annee);

    printf("Nombre total d'accidents : %d\n", tab[index].nb_accidents);
    printf("  - Indemnes (1)       : %d\n", tab[index].gravite[0]);
    printf("  - Tues (2)           : %d\n", tab[index].gravite[1]);
    printf("  - Blesses graves (3) : %d\n", tab[index].gravite[2]);
    printf("  - Blesses legers (4) : %d\n", tab[index].gravite[3]);
}
