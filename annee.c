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

// Vérifie si un identifiant d'accident a déjà été comptabilisé pour cette année
static int id_deja_vu(const HistoriqueIds* hist, const char* id) {
    for (int i = 0; i < hist->nb_ids; i++) {
        if (strcmp(hist->ids[i], id) == 0) {
            return 1;
        }
    }
    return 0;
}

// Ajoute un nouvel identifiant d'accident dans l'historique (agrandit le tableau si besoin)
static void ajouter_id_vu(HistoriqueIds* hist, const char* id) {
    if (hist->nb_ids >= hist->capacite) {
        int nouvelle_capacite = (hist->capacite == 0) ? 1024 : hist->capacite * 2;
        char (*nouveau_tableau)[16] = realloc(hist->ids, (size_t)nouvelle_capacite * sizeof(*nouveau_tableau));
        if (nouveau_tableau == NULL) {
            perror("Erreur d'allocation memoire pour l'historique des IDs");
            exit(EXIT_FAILURE);
        }
        hist->ids = nouveau_tableau;
        hist->capacite = nouvelle_capacite;
    }

    strncpy(hist->ids[hist->nb_ids], id, 15);
    hist->ids[hist->nb_ids][15] = '\0';
    hist->nb_ids++;
}

// Libère la mémoire allouée pour l'historique d'une année
static void liberer_historique(HistoriqueIds* hist) {
    free(hist->ids);
    hist->ids = NULL;
    hist->nb_ids = 0;
    hist->capacite = 0;
}

void initialiser_tableau(DonneesAnnee* tab) {
    // Initialise les compteurs d'accidents et de gravités à 0 pour les 20 années (2005-2024)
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

    // Un historique d'IDs par année (2005 -> index 0, ..., 2024 -> index 19)
    HistoriqueIds historiques[20];
    for (int i = 0; i < 20; i++) {
        historiques[i].ids = NULL;
        historiques[i].nb_ids = 0;
        historiques[i].capacite = 0;
    }

    DonneesLigne ligne;

    // Parcourt toutes les lignes même si elles ne sont pas triées par accident ou par année
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int index = ligne.annee - 2005;

            // Ne compte l'accident qu'une seule fois, même si d'autres lignes de cet accident apparaissent plus loin
            if (!id_deja_vu(&historiques[index], ligne.id_accident)) {
                ajouter_id_vu(&historiques[index], ligne.id_accident);
                annees[index].nb_accidents++;
            }

            // Chaque ligne représente un usager : on cumule sa gravité (1..4 -> index 0..3)
            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                annees[index].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    // Libère la mémoire des IDs une fois le fichier entièrement lu
    for (int i = 0; i < 20; i++) {
        liberer_historique(&historiques[i]);
    }

    char saisie[64];
    int choix = -1;

    // Boucle interactive sécurisée : redemande en cas de saisie invalide sans quitter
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
