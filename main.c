#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "annee.h"
#include "age.h"
#include "accident.h"
#include "couleurs.h"

/*
- Fonction principale du programme.
- Vérifie ce qu'on a tapé dans le terminal et lance le mode choisi.
- Paramètres : argc (nombre de mots tapés), argv (les mots tapés).
- Renvoie : 0 si ça marche, 1 s'il y a une erreur.
*/

// Vérification : attend exactement 2 arguments (mode et fichier CSV)
int main(int argc, char* argv[]) {
    printf(CYAN GRAS "\n====================================================\n" RESET);
    printf(CYAN GRAS "       CRASH TECH - ANALYSE SECURITE ROUTIERE       \n" RESET);
    printf(CYAN GRAS "====================================================\n" RESET);

    if (argc != 3) {
        printf(ROUGE GRAS "\n[ERREUR] Nombre d'arguments invalide.\n" RESET);
        printf(BLEU GRAS "Commande attendue : " RESET GRAS "%s <MODE> <fichier.csv>\n" RESET, argv[0]);
        printf(BLEU GRAS "Modes disponibles : " RESET GRAS "YEAR_DATA" RESET ", " GRAS "AGE_DATA" RESET ", " GRAS "CRASH_DATA\n\n" RESET);
        return 1;
    }

    printf(BLEU GRAS "Mode selectionne : " RESET GRAS "%s\n" RESET, argv[1]);
    printf(BLEU GRAS "Fichier source   : " RESET GRAS "%s\n" RESET, argv[2]);
    printf(CYAN "----------------------------------------------------\n" RESET);

    // Lancement du mode choisi
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode YEAR_DATA...\n" RESET);
        lancer_mode_annee(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode AGE_DATA...\n" RESET);
        lancer_mode_age(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode CRASH_DATA...\n" RESET);
        lancer_mode_accident(argv[2]);
    } else {
        printf(ROUGE GRAS "\n[ERREUR] Mode inconnu.\n" RESET);
        printf(BLEU GRAS "Modes disponibles : " RESET GRAS "YEAR_DATA" RESET ", " GRAS "AGE_DATA" RESET ", " GRAS "CRASH_DATA\n\n" RESET);
        return 1;
    }

    return 0;
}
