#include "age.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

// Ajoute un nouvel age ou met a jour les compteurs s'il existe deja.
DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type) {
    // Si la liste est vide ou que l'age va avant le premier element : on cree un maillon
    if (liste == NULL || age < liste->age) {
        DonneesAge* nouveau = malloc(sizeof(DonneesAge));
        if (nouveau == NULL) {
            printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
            exit(1);
        }
        nouveau->age = age;

        // Initialisation de tous les compteurs a zero.
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                nouveau->compteurs[i][j] = 0;
            }
        }

        // Incremente le compteur correspondant au genre et au type.
        if (genre >= 1 && genre <= 3 && type >= 1 && type <= 3) {
            nouveau->compteurs[genre - 1][type - 1]++;
        }
        nouveau->suivant = liste;
        return nouveau;
    }

    // Si le maillon de cet age existe deja : on incremente juste la bonne case
    if (liste->age == age) {
        if (genre >= 1 && genre <= 3 && type >= 1 && type <= 3) {
            liste->compteurs[genre - 1][type - 1]++;
        }
        return liste;
    }

    // Sinon on avance dans la liste pour trouver le bon emplacement.
    liste->suivant = ajouter_ou_maj_age(liste->suivant, age, genre, type);
    return liste;
}

// Libere la memoire utilisee par tous les maillons de la liste.
void liberer_liste_age(DonneesAge* liste) {
    DonneesAge* temporaire;
    while (liste != NULL) {
        temporaire = liste;
        liste = liste->suivant;
        free(temporaire);
    }
}

// Calcule le total d'un maillon en fonction des filtres choisis (0 = pas de filtre)
int compter_pour_age(DonneesAge* element, int filtre_genre, int filtre_type) {
    int somme = 0;

    // Parcours des differents genres et types d'usagers.
    for (int g = 0; g < 3; g++) {
        if (filtre_genre != 0 && (g + 1) != filtre_genre) {
            continue;
        }
        for (int t = 0; t < 3; t++) {
            if (filtre_type != 0 && (t + 1) != filtre_type) {
                continue;
            }

            // Additionne uniquement les compteurs correspondant aux filtres.
            somme = somme + element->compteurs[g][t];
        }
    }
    return somme;
}

// mode = 1 (pyramide par genre), mode = 2 (pyramide par type d'usager), mode = 3 (pyramide filtree)
void afficher_pyramide(DonneesAge* liste, int mode, int filtre_genre, int filtre_type) {
    // 1. Calcul du total general pour pouvoir faire des pourcentages
    int total_general = 0;
    DonneesAge* courant = liste;
    while (courant != NULL) {
        total_general = total_general + compter_pour_age(courant, filtre_genre, filtre_type);
        courant = courant->suivant;
    }

    // Verifie qu'il existe des donnees correspondant aux filtres.
    if (total_general == 0) {
        printf(ROUGE GRAS "\n[ERREUR] Aucune donnee ne correspond a ces criteres.\n" RESET);
        return;
    }

    // Noms affiches selon les differents choix de filtres.
    char* noms_genres[4] = {"Tous genres", "Hommes", "Femmes", "Autre"};
    char* noms_types[4] = {"Tous usagers", "Conducteurs", "Passagers", "Pietons"};

    // Affichage du titre et des informations sur les filtres.
    printf(CYAN GRAS "\n========================================================================\n" RESET);
    printf(CYAN GRAS "          PYRAMIDE DES AGES (Total : %d victimes)\n" RESET, total_general);
    if (mode == 1) {
        printf(VERT GRAS "          Pyramide par GENRE | Filtre : %s\n" RESET, noms_types[filtre_type]);
    } else if (mode == 2) {
        printf(VERT GRAS "          Pyramide par TYPE D'USAGER | Filtre : %s\n" RESET, noms_genres[filtre_genre]);
    } else {
        printf(VERT GRAS "          Filtres : %s + %s\n" RESET, noms_genres[filtre_genre], noms_types[filtre_type]);
    }
    printf(CYAN GRAS "========================================================================\n" RESET);

    // Les colonnes changent selon le mode choisi.
    if (mode == 1) {
        printf(GRAS "Age | Hommes (%%) | Femmes (%%) | Autre (%%) | Total (%%) | Graphique\n" RESET);
    } else if (mode == 2) {
        printf(GRAS "Age | Conduct. (%%) | Passag. (%%) | Pietons (%%) | Total (%%) | Graphique\n" RESET);
    } else {
        printf(GRAS "Age | Effectif | Pourcentage | Graphique\n" RESET);
    }
    printf(CYAN "------------------------------------------------------------------------\n" RESET);

    // 2. Parcours de chaque maillon d'age pour afficher sa ligne
    courant = liste;
    while (courant != NULL) {
        int total_age = compter_pour_age(courant, filtre_genre, filtre_type);

        if (total_age > 0) {
            // Calcul du pourcentage de cet age par rapport au total.
            double pct_total = (total_age * 100.0) / total_general;

            if (mode == 1) {
                // Calcul des pourcentages pour chaque genre.
                double pct_h = (compter_pour_age(courant, 1, filtre_type) * 100.0) / total_general;
                double pct_f = (compter_pour_age(courant, 2, filtre_type) * 100.0) / total_general;
                double pct_a = (compter_pour_age(courant, 3, filtre_type) * 100.0) / total_general;
                printf(BLEU GRAS "%3d" RESET " | %9.2f%% | %9.2f%% | %8.2f%% | " GRAS "%8.2f%%" RESET " | ", courant->age, pct_h, pct_f, pct_a, pct_total);
            } else if (mode == 2) {
                // Calcul des pourcentages pour chaque type d'usager.
                double pct_c = (compter_pour_age(courant, filtre_genre, 1) * 100.0) / total_general;
                double pct_p = (compter_pour_age(courant, filtre_genre, 2) * 100.0) / total_general;
                double pct_pi = (compter_pour_age(courant, filtre_genre, 3) * 100.0) / total_general;
                printf(BLEU GRAS "%3d" RESET " | %11.2f%% | %10.2f%% | %10.2f%% | " GRAS "%8.2f%%" RESET " | ", courant->age, pct_c, pct_p, pct_pi, pct_total);
            } else {
                // Affichage du nombre de victimes et de leur pourcentage.
                printf(BLEU GRAS "%3d" RESET " | %8d | " GRAS "%10.2f%%" RESET " | ", courant->age, total_age, pct_total);
            }

            // Barre visuelle proportionnelle au pourcentage (1 '#' par 0.25%)
            int nb_diese = (int)(pct_total * 4);
            printf(VERT);
            for (int i = 0; i < nb_diese; i++) {
                printf("#");
            }
            printf(RESET "\n");
        }
        courant = courant->suivant;
    }
    printf(CYAN "------------------------------------------------------------------------\n" RESET);
}

// Lit et verifie le choix saisi par l'utilisateur dans le menu.
int lire_choix_menu(char* message) {
    char saisie[64];
    int valeur = -1;
    char reste;
    printf(BLEU GRAS "%s" RESET, message);

    if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
        return -1;
    }

    // Verifie que la saisie contient un entier valide.
    if (sscanf(saisie, "%d %c", &valeur, &reste) != 1) {
        return -1;
    }
    return valeur;
}

// Charge les donnees du fichier CSV et lance le menu des statistiques par age.
void lancer_mode_age(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);
    DonneesAge* liste = NULL;
    DonneesLigne ligne;

    // Lecture du fichier CSV ligne par ligne.
    while (lire_ligne_csv(fichier, &ligne) == 1) {

        // On conserve les annees comprises entre 2005 et 2024.
        if (ligne.annee >= 2005 && ligne.annee <= 2024 && ligne.annee_naissance > 0) {
            // Calcul de l'age a partir de l'annee de naissance.
            int age = ligne.annee - ligne.annee_naissance;

            // On conserve uniquement les ages compris entre 0 et 125 ans.
            if (age >= 0 && age <= 125) {
                liste = ajouter_ou_maj_age(liste, age, ligne.genre, ligne.type_usager);
            }
        }
    }
    fclose(fichier);

    // Affichage du menu principal.
    int choix = -1;
    while (choix != 0) {
        printf(CYAN GRAS "\n====================================================\n" RESET);
        printf(CYAN GRAS "                       MENU               \n" RESET);
        printf(CYAN GRAS "====================================================\n" RESET);
        printf(RESET ROUGE "  1. Pyramide par " RESET ROUGE GRAS "GENRE" RESET " (Homme / Femme / Autre)\n");
        printf(RESET ROUGE "  2. Pyramide par " RESET ROUGE GRAS " TYPE D'USAGER " RESET " (Conducteur / Passager / Pieton)\n");
        printf(RESET ROUGE "  3. Pyramide par " RESET ROUGE GRAS " FILTRES PRECIS \n" RESET);
        printf(RESET ROUGE "  0. Quitter\n" RESET);
        printf(CYAN  "----------------------------------------------------\n" RESET);

        choix = lire_choix_menu("Votre choix : ");

        if (choix == 1) {
            // Choix d'un filtre par type d'usager.
            int filtre_type = lire_choix_menu("Filtrer par type d'usager ? (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            while (filtre_type < 0 || filtre_type > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_type = lire_choix_menu("Filtrer par type d'usager ? (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            }
            afficher_pyramide(liste, 1, 0, filtre_type);

        } else if (choix == 2) {
            // Choix d'un filtre par genre.
            int filtre_genre = lire_choix_menu("Filtrer par genre ? (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            while (filtre_genre < 0 || filtre_genre > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_genre = lire_choix_menu("Filtrer par genre ? (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            }
            afficher_pyramide(liste, 2, filtre_genre, 0);

        } else if (choix == 3) {
            // Choix independant des deux filtres.
            int filtre_genre = lire_choix_menu("Filtre genre (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            while (filtre_genre < 0 || filtre_genre > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_genre = lire_choix_menu("Filtre genre (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            }

            int filtre_type = lire_choix_menu("Filtre type (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            while (filtre_type < 0 || filtre_type > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_type = lire_choix_menu("Filtre type (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            }

            afficher_pyramide(liste, 3, filtre_genre, filtre_type);

        } else if (choix != 0) {
            // Affiche une erreur si le choix ne correspond a aucune option.
            printf(ROUGE GRAS "[ERREUR] Choix invalide.\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode AGE_DATA. Au revoir !\n" RESET);

    // Liberation de la memoire avant de quitter le mode.
    liberer_liste_age(liste);
}

