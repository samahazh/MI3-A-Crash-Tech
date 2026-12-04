#include "age.h"
#include "csv.h"
#include <stdio.h>
#include <stdlib.h>

DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type) {
    // Si la liste est vide ou que l'age va avant le premier element : on cree un maillon en tete
    if (liste == NULL || age < liste->age) {
        DonneesAge* nouveau = malloc(sizeof(DonneesAge));
        if (nouveau == NULL) {
            printf("Erreur d'allocation memoire\n");
            exit(1);
        }
        nouveau->age = age;
        for (int i = 0; i < 3; i++) {
            nouveau->genre[i] = 0;
            nouveau->type_usager[i] = 0;
        }
        if (genre >= 1 && genre <= 3) nouveau->genre[genre - 1]++;
        if (type >= 1 && type <= 3) nouveau->type_usager[type - 1]++;
        nouveau->suivant = liste;
        return nouveau;
    }

    // Si on est sur le bon age : on met a jour les compteurs
    if (liste->age == age) {
        if (genre >= 1 && genre <= 3) liste->genre[genre - 1]++;
        if (type >= 1 && type <= 3) liste->type_usager[type - 1]++;
        return liste;
    }

    // Sinon on avance dans la liste
    liste->suivant = ajouter_ou_maj_age(liste->suivant, age, genre, type);
    return liste;
}

void liberer_liste_age(DonneesAge* liste) {
    DonneesAge* temporaire;
    while (liste != NULL) {
        temporaire = liste;
        liste = liste->suivant;
        free(temporaire);
    }
}

void afficher_stats_age(DonneesAge* element) {
    printf("\n=== Statistiques pour l'age %d ans ===\n", element->age);
    printf("Repartition par genre :\n");
    printf("  - Homme (1)        : %d\n", element->genre[0]);
    printf("  - Femme (2)        : %d\n", element->genre[1]);
    printf("  - Non renseigne(3) : %d\n", element->genre[2]);
    printf("Repartition par type d'usager :\n");
    printf("  - Conducteur (1)   : %d\n", element->type_usager[0]);
    printf("  - Passager (2)     : %d\n", element->type_usager[1]);
    printf("  - Pieton (3)       : %d\n", element->type_usager[2]);
}

void lancer_mode_age(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);
    DonneesAge* liste = NULL;
    DonneesLigne ligne;

    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024 && ligne.annee_naissance > 1900) {
            int age = ligne.annee - ligne.annee_naissance;
            if (age >= 0 && age <= 120) {
                liste = ajouter_ou_maj_age(liste, age, ligne.genre, ligne.type_usager);
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    int choix = 0;

    while (choix != -1) {
        printf("\nEntrez un age entre 0 et 120 (-1 pour quitter) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) break;
        if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Saisie invalide.\n");
            choix = 0;
            continue;
        }
        if (choix == -1) break;

        DonneesAge* courant = liste;
        while (courant != NULL && courant->age < choix) {
            courant = courant->suivant;
        }
        if (courant != NULL && courant->age == choix) {
            afficher_stats_age(courant);
        } else {
            printf("Aucune donnee pour l'age %d ans.\n", choix);
        }
    }
    liberer_liste_age(liste);
}
