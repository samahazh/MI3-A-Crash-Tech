#include "annee.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

// Tableau pour memoriser les accidents deja comptes (20 annees, jusqu'a 200 000 accidents par annee)
int deja_vu[20][200000];

/*
- Cherche et affiche la pire et la meilleure année entre 2005 et 2024 pour chaque catégorie.
- Paramètres : le tableau contenant les statistiques des 20 années.
*/
void afficher_records_annees(DonneesAnnee tableau[20]) {
    int annee_max_acc = 0, annee_min_acc = 0;
    int annee_max_tues = 0, annee_min_tues = 0;
    int annee_max_graves = 0, annee_min_graves = 0;
    int annee_max_legers = 0, annee_min_legers = 0;
    int annee_max_indemnes = 0, annee_min_indemnes = 0;

    // On compare chaque annee avec les records actuels :
    for (int i = 1; i < 20; i++) {
        if (tableau[i].nb_accidents > tableau[annee_max_acc].nb_accidents) {
            annee_max_acc = i;
        }
        if (tableau[i].nb_accidents < tableau[annee_min_acc].nb_accidents) {
            annee_min_acc = i;
        }

        if (tableau[i].gravite[0] > tableau[annee_max_indemnes].gravite[0]) {
            annee_max_indemnes = i;
        }
        if (tableau[i].gravite[0] < tableau[annee_min_indemnes].gravite[0]) {
            annee_min_indemnes = i;
        }

        if (tableau[i].gravite[1] > tableau[annee_max_tues].gravite[1]) {
            annee_max_tues = i;
        }
        if (tableau[i].gravite[1] < tableau[annee_min_tues].gravite[1]) {
            annee_min_tues = i;
        }

        if (tableau[i].gravite[2] > tableau[annee_max_graves].gravite[2]) {
            annee_max_graves = i;
        }
        if (tableau[i].gravite[2] < tableau[annee_min_graves].gravite[2]) {
            annee_min_graves = i;
        }

        if (tableau[i].gravite[3] > tableau[annee_max_legers].gravite[3]) {
            annee_max_legers = i;
        }
        if (tableau[i].gravite[3] < tableau[annee_min_legers].gravite[3]) {
            annee_min_legers = i;
        }
    }

    printf(CYAN GRAS "\n====================================================================\n" RESET);
    printf(CYAN GRAS "             BILAN DES PIRES ET MEILLEURES ANNEES (2005-2024)       \n" RESET);
    printf(CYAN GRAS "====================================================================\n" RESET);

    printf(GRAS "Nombre d'accidents :\n" RESET);
    printf(ROUGE "  - Pire annee      : " RESET GRAS "%d" RESET " (%d accidents)\n", 2005 + annee_max_acc, tableau[annee_max_acc].nb_accidents);
    printf(VERT  "  - Meilleure annee : " RESET GRAS "%d" RESET " (%d accidents)\n", 2005 + annee_min_acc, tableau[annee_min_acc].nb_accidents);
    printf(CYAN "--------------------------------------------------------------------\n" RESET);

    printf(GRAS "Nombre de tues :\n" RESET);
    printf(ROUGE "  - Pire annee      : " RESET GRAS "%d" RESET " (%d tues)\n", 2005 + annee_max_tues, tableau[annee_max_tues].gravite[1]);
    printf(VERT  "  - Meilleure annee : " RESET GRAS "%d" RESET " (%d tues)\n", 2005 + annee_min_tues, tableau[annee_min_tues].gravite[1]);
    printf(CYAN "--------------------------------------------------------------------\n" RESET);

    printf(GRAS "Nombre de blesses graves :\n" RESET);
    printf(ROUGE "  - Pire annee      : " RESET GRAS "%d" RESET " (%d blesses graves)\n", 2005 + annee_max_graves, tableau[annee_max_graves].gravite[2]);
    printf(VERT  "  - Meilleure annee : " RESET GRAS "%d" RESET " (%d blesses graves)\n", 2005 + annee_min_graves, tableau[annee_min_graves].gravite[2]);
    printf(CYAN "--------------------------------------------------------------------\n" RESET);

    printf(GRAS "Nombre de blesses legers :\n" RESET);
    printf(ROUGE "  - Pire annee      : " RESET GRAS "%d" RESET " (%d blesses legers)\n", 2005 + annee_max_legers, tableau[annee_max_legers].gravite[3]);
    printf(VERT  "  - Meilleure annee : " RESET GRAS "%d" RESET " (%d blesses legers)\n", 2005 + annee_min_legers, tableau[annee_min_legers].gravite[3]);
    printf(CYAN "--------------------------------------------------------------------\n" RESET);

    printf(GRAS "Nombre d'indemnes :\n" RESET);
    printf(ROUGE "  - Pire annee      : " RESET GRAS "%d" RESET " (%d indemnes)\n", 2005 + annee_min_indemnes, tableau[annee_min_indemnes].gravite[0]);
    printf(VERT  "  - Meilleure annee : " RESET GRAS "%d" RESET " (%d indemnes)\n", 2005 + annee_max_indemnes, tableau[annee_max_indemnes].gravite[0]);
    printf(CYAN "--------------------------------------------------------------------\n" RESET);
}

/*
- Fonction principale du mode YEAR_DATA.
- Lit le fichier CSV, remplit les statistiques par année et gère le menu utilisateur.
- Paramètres : le chemin du fichier CSV.
*/
void lancer_mode_annee(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    // Initialisation du tableau des 20 annees :
    DonneesAnnee tableau[20];
    for (int i = 0; i < 20; i++) {
        tableau[i].nb_accidents = 0;
        for (int j = 0; j < 4; j++) {
            tableau[i].gravite[j] = 0;
        }
    }

    // Lecture du fichier CSV ligne par ligne :
    DonneesLigne ligne;
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int indice = ligne.annee - 2005;
            int id = atoi(ligne.id_accident);

            // On compte chaque accident une seule fois :
            if (id > 0 && id < 200000 && deja_vu[indice][id] == 0) {
                deja_vu[indice][id] = 1;
                tableau[indice].nb_accidents++;
            }

            // On compte les victimes selon leur niveau de gravite :
            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                tableau[indice].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    int choix_menu = -1;

    // Menu du mode YEAR_DATA :
    while (choix_menu != 0) {
        printf(CYAN GRAS "\n====================================================\n" RESET);
        printf(CYAN GRAS "                  MENU YEAR_DATA                    \n" RESET);
        printf(CYAN GRAS "====================================================\n" RESET);
        printf(ROUGE "  1. Consulter les statistiques d'une " RESET ROUGE GRAS "ANNEE\n" RESET);
        printf(ROUGE "  2. Afficher la " RESET ROUGE GRAS "PIRE et MEILLEURE ANNEE\n" RESET);
        printf(ROUGE "  0. Quitter\n" RESET);
        printf(CYAN "----------------------------------------------------\n" RESET);
        printf(BLEU GRAS "Votre choix : " RESET);

        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        if (sscanf(saisie, "%d", &choix_menu) != 1) {
            printf(ROUGE GRAS "[ERREUR] Saisie invalide. Veuillez entrer 0, 1 ou 2.\n" RESET);
            choix_menu = -1;
            continue;
        }

        if (choix_menu == 1) {
            int annee = 0;
            printf(BLEU GRAS "\nEntrez une annee entre 2005 et 2024 : " RESET);
            if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
                break;
            }

            if (sscanf(saisie, "%d", &annee) != 1 || annee < 2005 || annee > 2024) {
                printf(ROUGE GRAS "[ERREUR] Annee invalide (doit etre entre 2005 et 2024).\n" RESET);
                continue;
            }

            int indice = annee - 2005;
            printf(CYAN GRAS "\n====================================================\n" RESET);
            printf(CYAN GRAS "          STATISTIQUES POUR L'ANNEE %d            \n" RESET, annee);
            printf(CYAN GRAS "====================================================\n" RESET);
            printf(GRAS "Nombre total d'accidents : " RESET VERT "%d\n" RESET, tableau[indice].nb_accidents);
            printf(CYAN "----------------------------------------------------\n" RESET);
            printf(ROUGE GRAS "  - Indemnes (1)       : " RESET "%d\n", tableau[indice].gravite[0]);
            printf(ROUGE GRAS "  - Tues (2)           : " RESET "%d\n", tableau[indice].gravite[1]);
            printf(ROUGE GRAS "  - Blesses graves (3) : " RESET "%d\n", tableau[indice].gravite[2]);
            printf(ROUGE GRAS "  - Blesses legers (4) : " RESET "%d\n", tableau[indice].gravite[3]);
            printf(CYAN "----------------------------------------------------\n" RESET);
        } else if (choix_menu == 2) {
            afficher_records_annees(tableau);
        } else if (choix_menu != 0) {
            printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1 ou 2).\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode YEAR_DATA. Au revoir !\n" RESET);
}
