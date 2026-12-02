#include "age.h"
#include "csv.h"
#include <stdio.h>
#include <stdlib.h>

// Crée et initialise un nouveau maillon pour un âge donné
static DonneesAge* creer_maillon_age(int age) {
    DonneesAge* nouveau = malloc(sizeof(DonneesAge));
    if (nouveau == NULL) {
        perror("Erreur d'allocation memoire pour DonneesAge");
        exit(EXIT_FAILURE);
    }

    nouveau->age = age;
    for (int i = 0; i < 3; i++) {
        nouveau->genre[i] = 0;
        nouveau->type_usager[i] = 0;
    }
    nouveau->suivant = NULL;
    return nouveau;
}

// Cherche le maillon correspondant à 'age' dans la liste triée, ou l'insère à sa place
static DonneesAge* obtenir_ou_inserer_age(DonneesAge** tete, int age) {
    DonneesAge* precedent = NULL;
    DonneesAge* courant = *tete;

    // Avance tant que l'âge du maillon courant est strictement inférieur à l'âge recherché
    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }

    // Si le maillon existe déjà, on le retourne directement
    if (courant != NULL && courant->age == age) {
        return courant;
    }

    // Sinon on crée un nouveau maillon et on l'insère entre 'precedent' et 'courant'
    DonneesAge* nouveau = creer_maillon_age(age);
    nouveau->suivant = courant;

    if (precedent == NULL) {
        *tete = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

// Libère tous les maillons de la liste chaînée
static void liberer_liste_age(DonneesAge* tete) {
    while (tete != NULL) {
        DonneesAge* temp = tete;
        tete = tete->suivant;
        free(temp);
    }
}

// Affiche les statistiques pour un maillon d'âge donné
static void afficher_stats_maillon(const DonneesAge* maillon) {
    printf("\n=== Statistiques pour l'age %d ans ===\n", maillon->age);
    printf("Repartition par genre :\n");
    printf("  - Homme (1)        : %d\n", maillon->genre[0]);
    printf("  - Femme (2)        : %d\n", maillon->genre[1]);
    printf("  - Non renseigne(3) : %d\n", maillon->genre[2]);

    printf("Repartition par type d'usager :\n");
    printf("  - Conducteur (1)   : %d\n", maillon->type_usager[0]);
    printf("  - Passager (2)     : %d\n", maillon->type_usager[1]);
    printf("  - Pieton (3)       : %d\n", maillon->type_usager[2]);
}

void lancer_mode_age(const char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAge* liste_ages = NULL;
    DonneesLigne ligne;

    // Lecture du CSV ligne par ligne
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        // Calcul de l'âge au moment de l'accident et filtrage des valeurs incohérentes
        if (ligne.annee >= 2005 && ligne.annee <= 2024 && ligne.annee_naissance > 1900) {
            int age = ligne.annee - ligne.annee_naissance;

            if (age >= 0 && age <= 120) {
                DonneesAge* maillon = obtenir_ou_inserer_age(&liste_ages, age);

                // Genre : valeurs 1..3 stockées aux indices 0..2
                if (ligne.genre >= 1 && ligne.genre <= 3) {
                    maillon->genre[ligne.genre - 1]++;
                }

                // Type d'usager : valeurs 1..3 stockées aux indices 0..2
                if (ligne.type_usager >= 1 && ligne.type_usager <= 3) {
                    maillon->type_usager[ligne.type_usager - 1]++;
                }
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    int choix = 0;

    // Boucle interactive (-1 pour quitter)
    while (choix != -1) {
        printf("\nEntrez un age entre 0 et 120 (-1 pour quitter) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Erreur : saisie invalide.\n");
            choix = 0;
            continue;
        }

        if (choix == -1) {
            break;
        } else if (choix >= 0 && choix <= 120) {
            // Recherche l'âge demandé dans la liste chaînée
            DonneesAge* courant = liste_ages;
            while (courant != NULL && courant->age < choix) {
                courant = courant->suivant;
            }

            if (courant != NULL && courant->age == choix) {
                afficher_stats_maillon(courant);
            } else {
                printf("Aucune donnee enregistree pour l'age %d ans.\n", choix);
            }
        } else {
            printf("Erreur : age hors intervalle [0, 120].\n");
        }
    }

    liberer_liste_age(liste_ages);
}
