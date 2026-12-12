#include "age.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>

/*
- Ajoute un maillon d'âge dans la liste triée ou incrémente ses compteurs s'il existe déjà.
- Paramètres : la tête de liste, l'âge, le genre et le type d'usager.
- Renvoie : la nouvelle tête de liste.
*/
DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type) {
    // Creation d'un nouveau maillon si la liste est vide ou si l'age est plus petit :
    if (liste == NULL || age < liste->age) {
        DonneesAge* nouveau = malloc(sizeof(DonneesAge));
        if (nouveau == NULL) {
            printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
            exit(1);
        }
        nouveau->age = age;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                nouveau->compteurs[i][j] = 0;
            }
        }

        if (genre >= 1 && genre <= 3 && type >= 1 && type <= 3) {
            nouveau->compteurs[genre - 1][type - 1]++;
        }
        nouveau->suivant = liste;
        return nouveau;
    }

    // Mise a jour du maillon s'il existe deja :
    if (liste->age == age) {
        if (genre >= 1 && genre <= 3 && type >= 1 && type <= 3) {
            liste->compteurs[genre - 1][type - 1]++;
        }
        return liste;
    }

    liste->suivant = ajouter_ou_maj_age(liste->suivant, age, genre, type);
    return liste;
}

/*
- Libère toute la mémoire allouée pour la liste chaînée des âges.
- Paramètres : la tête de liste.
*/
void liberer_liste_age(DonneesAge* liste) {
    DonneesAge* temporaire;
    while (liste != NULL) {
        temporaire = liste;
        liste = liste->suivant;
        free(temporaire);
    }
}

/*
- Calcule le nombre de victimes pour un âge donné selon les filtres choisis.
- Paramètres : le maillon d'âge, le filtre genre (0 = tous) et le filtre type (0 = tous).
- Renvoie : le total des victimes correspondant aux filtres.
*/
int compter_pour_age(DonneesAge* element, int filtre_genre, int filtre_type) {
    int somme = 0;

    for (int g = 0; g < 3; g++) {
        if (filtre_genre != 0 && (g + 1) != filtre_genre) {
            continue;
        }
        for (int t = 0; t < 3; t++) {
            if (filtre_type != 0 && (t + 1) != filtre_type) {
                continue;
            }
            somme = somme + element->compteurs[g][t];
        }
    }
    return somme;
}

/*
- Affiche la pyramide des âges avec les pourcentages et les barres graphiques.
- Paramètres : la tête de liste, le mode (1=genre, 2=type, 3=filtres précis), le filtre genre et le filtre type.
*/
void afficher_pyramide(DonneesAge* liste, int mode, int filtre_genre, int filtre_type) {
    // Calcul du total general des victimes :
    int total_general = 0;
    DonneesAge* courant = liste;
    while (courant != NULL) {
        total_general = total_general + compter_pour_age(courant, filtre_genre, filtre_type);
        courant = courant->suivant;
    }

    if (total_general == 0) {
        printf(ROUGE GRAS "\n[ERREUR] Aucune donnee ne correspond a ces criteres.\n" RESET);
        return;
    }

    char* noms_genres[4] = {"Tous genres", "Hommes", "Femmes", "Autre"};
    char* noms_types[4] = {"Tous usagers", "Conducteurs", "Passagers", "Pietons"};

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

    if (mode == 1) {
        printf(GRAS "Age | Hommes (%%) | Femmes (%%) | Autre (%%) | Total (%%) | Graphique\n" RESET);
    } else if (mode == 2) {
        printf(GRAS "Age | Conduct. (%%) | Passag. (%%) | Pietons (%%) | Total (%%) | Graphique\n" RESET);
    } else {
        printf(GRAS "Age | Effectif | Pourcentage | Graphique\n" RESET);
    }
    printf(CYAN "------------------------------------------------------------------------\n" RESET);

    // Affichage ligne par ligne pour chaque age :
    courant = liste;
    while (courant != NULL) {
        int total_age = compter_pour_age(courant, filtre_genre, filtre_type);

        if (total_age > 0) {
            double pourcentage_total = (total_age * 100.0) / total_general;

            if (mode == 1) {
                double pourcentage_h = (compter_pour_age(courant, 1, filtre_type) * 100.0) / total_general;
                double pourcentage_f = (compter_pour_age(courant, 2, filtre_type) * 100.0) / total_general;
                double pourcentage_a = (compter_pour_age(courant, 3, filtre_type) * 100.0) / total_general;
                printf(BLEU GRAS "%3d" RESET " | %9.2f%% | %9.2f%% | %8.2f%% | " GRAS "%8.2f%%" RESET " | ", courant->age, pourcentage_h, pourcentage_f, pourcentage_a, pourcentage_total);
            } else if (mode == 2) {
                double pourcentage_c = (compter_pour_age(courant, filtre_genre, 1) * 100.0) / total_general;
                double pourcentage_p = (compter_pour_age(courant, filtre_genre, 2) * 100.0) / total_general;
                double pourcentage_pi = (compter_pour_age(courant, filtre_genre, 3) * 100.0) / total_general;
                printf(BLEU GRAS "%3d" RESET " | %11.2f%% | %10.2f%% | %10.2f%% | " GRAS "%8.2f%%" RESET " | ", courant->age, pourcentage_c, pourcentage_p, pourcentage_pi, pourcentage_total);
            } else {
                printf(BLEU GRAS "%3d" RESET " | %8d | " GRAS "%10.2f%%" RESET " | ", courant->age, total_age, pourcentage_total);
            }

            // Affichage de la barre graphique :
            int nb_diese = (int)(pourcentage_total * 4);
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

/*
- Lit un entier saisi par l'utilisateur dans le menu et vérifie qu'il est valide.
- Paramètres : le message à afficher avant la saisie.
- Renvoie : l'entier saisi, ou -1 si la saisie est invalide.
 */
int lire_choix_menu(char* message) {
    char saisie[64];
    int valeur = -1;
    char reste;
    printf(BLEU GRAS "%s" RESET, message);

    if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
        return -1;
    }

    if (sscanf(saisie, "%d %c", &valeur, &reste) != 1) {
        return -1;
    }
    return valeur;
}

/*
- Fonction principale du mode AGE_DATA.
- Lit le fichier CSV, construit la liste triée des âges et gère le menu utilisateur.
- Paramètres : le chemin du fichier CSV.
*/
void lancer_mode_age(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);
    DonneesAge* liste = NULL;
    DonneesLigne ligne;

    // Lecture du fichier CSV et remplissage de la liste :
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        if (ligne.annee >= 2005 && ligne.annee <= 2024 && ligne.annee_naissance > 0) {
            int age = ligne.annee - ligne.annee_naissance;

            if (age >= 0 && age <= 125) {
                liste = ajouter_ou_maj_age(liste, age, ligne.genre, ligne.type_usager);
            }
        }
    }
    fclose(fichier);

    // Menu du mode AGE_DATA :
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
            int filtre_type = lire_choix_menu("Filtrer par type d'usager ? (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            while (filtre_type < 0 || filtre_type > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_type = lire_choix_menu("Filtrer par type d'usager ? (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            }
            afficher_pyramide(liste, 1, 0, filtre_type);

        } else if (choix == 2) {
            int filtre_genre = lire_choix_menu("Filtrer par genre ? (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            while (filtre_genre < 0 || filtre_genre > 3) {
                printf(ROUGE GRAS "[ERREUR] Choix invalide (entrez 0, 1, 2 ou 3).\n" RESET);
                filtre_genre = lire_choix_menu("Filtrer par genre ? (0=Tous, 1=Homme, 2=Femme, 3=Autre) : ");
            }
            afficher_pyramide(liste, 2, filtre_genre, 0);

        } else if (choix == 3) {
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
            printf(ROUGE GRAS "[ERREUR] Choix invalide.\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode AGE_DATA. Au revoir !\n" RESET);

    liberer_liste_age(liste);
}
