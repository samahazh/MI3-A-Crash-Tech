#include "annee.h"
#include "csv.h"
#include <stdio.h>
#include <string.h>

void initialiser_tableau(DonneesAnnee* tab) {
    // Initialise les compteurs d'accidents et de gravités à 0 pour les 20 années
    for (int i = 0; i < 20; i++) {
        tab[i].nb_accidents = 0;
        for (int j = 0; j < 4; j++) {
            tab[i].gravite[j] = 0;
        }
    }
}

void lancer_mode_annee(const char* chemin_fichier) {
    // Ouvre le fichier CSV et prépare le tableau de statistiques
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAnnee annees[20];
    initialiser_tableau(annees);

    DonneesLigne ligne;
    char dernier_id[16] = "";
    int derniere_annee = -1;

    // Parcourt le fichier ligne par ligne jusqu'à la fin
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        // Filtre les années pour ne garder que celles entre 2005 et 2024
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int index = ligne.annee - 2005;

            // Incrémente le nombre d'accidents lorsque l'ID ou l'année change
            if (strcmp(ligne.id_accident, dernier_id) != 0 || ligne.annee != derniere_annee) {
                annees[index].nb_accidents++;
                strcpy(dernier_id, ligne.id_accident);
                derniere_annee = ligne.annee;
            }

            // Incrémente le compteur de gravité correspondant si la gravité est valide
            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                annees[index].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    int choix = -1;

    while (choix != 0) {
        printf("\nEntrez une annee entre 2005 et 2024 (0 pour quitter) : ");
        // Lit la ligne entière pour éviter qu'une saisie invalide reste bloquée dans stdin
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        // Vérifie qu'un entier a bien été saisi ; sinon redemande sans quitter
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
    // Convertit l'année en indice
    int index = annee - 2005;

    printf("\n=== Statistiques pour l'annee %d ===\n", annee);

    // Affiche le total d'accidents puis le détail des gravités
    printf("Nombre total d'accidents : %d\n", tab[index].nb_accidents);
    printf("  - Indemnes (1)       : %d\n", tab[index].gravite[0]);
    printf("  - Tues (2)           : %d\n", tab[index].gravite[1]);
    printf("  - Blesses graves (3) : %d\n", tab[index].gravite[2]);
    printf("  - Blesses legers (4) : %d\n", tab[index].gravite[3]);
}
