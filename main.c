#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "annee.h"
#include "age.h"
#include "accident.h"
#include "couleurs.h"

int main(int argc, char* argv[]) { // Récupère ce que l'utilisateur tape dans le terminal au lancement du programme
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

    // Lancement du mode donné (argv[1]) en lui transmettant le chemin du fichier CSV (argv[2])
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode YEAR_DATA...\n" RESET);
        lancer_mode_annee(argv[2]); // Lancement du mode YEAR_DATA
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode AGE_DATA...\n" RESET);
        lancer_mode_age(argv[2]); // Lancement du mode AGE_DATA
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf(VERT GRAS "Chargement du mode CRASH_DATA...\n" RESET);
        lancer_mode_accident(argv[2]); // Lancement du mode CRASH_DATA
    } else { 
        printf(ROUGE GRAS "\n[ERREUR] Mode inconnu \n" RESET);
        printf(BLEU "Modes disponibles : " RESET GRAS "YEAR_DATA" RESET ", " GRAS "AGE_DATA" RESET ", " GRAS "CRASH_DATA\n\n" RESET);
        return 1;
    }

    return 0;
}

    return 0;
}
