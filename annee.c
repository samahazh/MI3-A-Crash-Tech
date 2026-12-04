#include "annee.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

// 20 annees (2005 a 2024), et jusqu'a 200 000 accidents par annee
int deja_vu[20][200000];

void lancer_mode_annee(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAnnee tableau[20];
    for (int i = 0; i < 20; i++) {
        tableau[i].nb_accidents = 0;
        for (int j = 0; j < 4; j++) {
            tableau[i].gravite[j] = 0;
        }
    }

    DonneesLigne ligne;
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024) {
            int indice = ligne.annee - 2005;
            int id = atoi(ligne.id_accident);

            if (id > 0 && id < 200000 && deja_vu[indice][id] == 0) {
                deja_vu[indice][id] = 1;
                tableau[indice].nb_accidents++;
            }

            if (ligne.gravite >= 1 && ligne.gravite <= 4) {
                tableau[indice].gravite[ligne.gravite - 1]++;
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    char reste;
    int choix = -1;

    while (choix != 0) {
        printf(BLEU GRAS "\nEntrez une annee entre 2005 et 2024 (0 pour quitter)" RESET BLEU GRAS " : " RESET);
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        if (sscanf(saisie, "%d %c", &choix, &reste) != 1) {
            printf(ROUGE GRAS "[ERREUR] Saisie invalide. Veuillez entrer un nombre.\n" RESET);
            choix = -1;
            continue;
        }

        if (choix >= 2005 && choix <= 2024) {
            int indice = choix - 2005;
            printf(CYAN GRAS "\n====================================================\n" RESET);
            printf(CYAN GRAS "          STATISTIQUES POUR L'ANNEE %d            \n" RESET, choix);
            printf(CYAN GRAS "====================================================\n" RESET);
            printf(GRAS "Nombre total d'accidents : " RESET VERT "%d\n" RESET, tableau[indice].nb_accidents);
            printf(CYAN "----------------------------------------------------\n" RESET);
            printf(ROUGE GRAS "  - Indemnes       : " RESET "%d\n" RESET, tableau[indice].gravite[0]);
            printf(ROUGE GRAS "  - Tues           : " RESET "%d\n" RESET, tableau[indice].gravite[1]);
            printf(ROUGE GRAS "  - Blesses graves : " RESET "%d\n" RESET, tableau[indice].gravite[2]);
            printf(ROUGE GRAS "  - Blesses legers : " RESET "%d\n" RESET, tableau[indice].gravite[3]);
            printf(CYAN "----------------------------------------------------\n" RESET);
        } else if (choix != 0) {
            printf(ROUGE GRAS "[ERREUR] Annee invalide (doit etre entre 2005 et 2024).\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode YEAR_DATA Au revoir !\n" RESET);
}
