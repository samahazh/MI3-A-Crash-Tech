#include "age.h"
#include "csv.h"
#include <stdio.h>
#include <stdlib.h>

DonneesAge* creer_maillon(int age) {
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
    nouveau->suivant = NULL;
    return nouveau;
}

DonneesAge* chercher_ou_ajouter(DonneesAge** liste, int age) {
    DonneesAge* prec = NULL;
    DonneesAge* courant = *liste;

    while (courant != NULL && courant->age < age) {
        prec = courant;
        courant = courant->suivant;
    }

    if (courant != NULL && courant->age == age) {
        return courant;
    }

    DonneesAge* nouveau = creer_maillon(age);
    nouveau->suivant = courant;

    if (prec == NULL) {
        *liste = nouveau;
    } else {
        prec->suivant = nouveau;
    }

    return nouveau;
}

void liberer_liste_age(DonneesAge* liste) {
    DonneesAge* temp;
    while (liste != NULL) {
        temp = liste;
        liste = liste->suivant;
        free(temp);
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

void lancer_mode_age(const char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAge* liste = NULL;
    DonneesLigne ligne;

    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024 && ligne.annee_naissance > 1900) {
            int age = ligne.annee - ligne.annee_naissance;

            if (age >= 0 && age <= 120) {
                DonneesAge* element = chercher_ou_ajouter(&liste, age);

                if (ligne.genre >= 1 && ligne.genre <= 3) {
                    element->genre[ligne.genre - 1]++;
                }
                if (ligne.type_usager >= 1 && ligne.type_usager <= 3) {
                    element->type_usager[ligne.type_usager - 1]++;
                }
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    int choix = 0;

    while (choix != -1) {
        printf("\nEntrez un age entre 0 et 120 (-1 pour quitter) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Saisie invalide.\n");
            choix = 0;
            continue;
        }

        if (choix == -1) {
            break;
        } else if (choix >= 0 && choix <= 120) {
            DonneesAge* courant = liste;
            while (courant != NULL && courant->age < choix) {
                courant = courant->suivant;
            }

            if (courant != NULL && courant->age == choix) {
                afficher_stats_age(courant);
            } else {
                printf("Aucune donnee pour l'age %d ans.\n", choix);
            }
        } else {
            printf("Age hors intervalle [0, 120].\n");
        }
    }

    liberer_liste_age(liste);
}
