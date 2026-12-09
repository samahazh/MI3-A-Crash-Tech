
#include "accident.h"
#include "avl.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Recherche un vehicule dans la liste ou l'ajoute s'il n'existe pas.
DonneesVehicule* obtenir_ou_ajouter_vehicule(DonneesAccident* accident, char* id_vehicule, int motif) {
    DonneesVehicule* courant = accident->liste_vehicules;
    DonneesVehicule* precedent = NULL;

    // Parcours de la liste pour garder les vehicules dans l'ordre.
    while (courant != NULL && strcmp(courant->id_vehicule, id_vehicule) < 0) {
        precedent = courant;
        courant = courant->suivant;
    }

    // Si le vehicule existe deja, on le retourne.
    if (courant != NULL && strcmp(courant->id_vehicule, id_vehicule) == 0) {
        return courant;
    }

    // Creation d'un nouveau vehicule.
    DonneesVehicule* nouveau = malloc(sizeof(DonneesVehicule));
    if (nouveau == NULL) {
        printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
        exit(1);
    }
    strcpy(nouveau->id_vehicule, id_vehicule);
    nouveau->motif = motif;
    nouveau->liste_victimes = NULL;
    nouveau->suivant = courant;

    // Insertion du vehicule dans la liste chainee.
    if (precedent == NULL) {
        accident->liste_vehicules = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

// Ajoute une victime a la liste des victimes d'un vehicule.
void ajouter_victime(DonneesVehicule* vehicule, int age, int type, int genre, int gravite) {
    DonneesVictime* nouvelle = malloc(sizeof(DonneesVictime));
    if (nouvelle == NULL) {
        printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
        exit(1);
    }

    // Initialisation des informations de la victime.
    nouvelle->age = age;
    nouvelle->type_usager = type;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;

    DonneesVictime* courant = vehicule->liste_victimes;
    DonneesVictime* precedent = NULL;

    // Classement des victimes selon leur type d'usager.
    while (courant != NULL && courant->type_usager <= type) {
        precedent = courant;
        courant = courant->suivant;
    }

    // Insertion de la victime dans la liste.
    nouvelle->suivant = courant;
    if (precedent == NULL) {
        vehicule->liste_victimes = nouvelle;
    } else {
        precedent->suivant = nouvelle;
    }
}

// Libere toute la memoire utilisee par l'arbre et ses listes.
void liberer_arbre_accidents(DonneesAccident* racine) {
    if (racine == NULL) {
        return;
    }

    // Liberation des sous-arbres gauche et droit.
    liberer_arbre_accidents(racine->gauche);
    liberer_arbre_accidents(racine->droite);

    // Liberation des vehicules et de leurs victimes.
    DonneesVehicule* vehicule = racine->liste_vehicules;
    while (vehicule != NULL) {
        DonneesVehicule* vehicule_suivant = vehicule->suivant;
        DonneesVictime* victime = vehicule->liste_victimes;
        while (victime != NULL) {
            DonneesVictime* victime_suivante = victime->suivant;
            free(victime);
            victime = victime_suivante;
        }
        free(vehicule);
        vehicule = vehicule_suivant;
    }

    free(racine);
}

// Verifie que l'identifiant contient uniquement des chiffres.
int convertir_id_collision(char* texte, long long* resultat) {
    long long valeur = 0;
    int longueur = strlen(texte);

    // L'identifiant doit contenir entre 1 et 8 chiffres.
    if (longueur == 0 || longueur > 8) {
        return 0;
    }

    for (int i = 0; i < longueur; i++) {
        if (texte[i] < '0' || texte[i] > '9') {
            return 0;
        }
        valeur = valeur * 10 + (texte[i] - '0');
    }

    *resultat = valeur;
    return 1;
}

// Convertit le numero du type d'usager en texte.
char* texte_type_usager(int type) {
    if (type == 1) return "Conducteur";
    if (type == 2) return "Passager";
    if (type == 3) return "Pieton";
    return "Non renseigne";
}

// Convertit le numero du genre en texte.
char* texte_genre(int genre) {
    if (genre == 1) return "Masculin";
    if (genre == 2) return "Feminin";
    return "Non renseigne";
}

// Convertit le numero de gravite en texte.
char* texte_gravite(int gravite) {
    if (gravite == 1) return "Indemne";
    if (gravite == 2) return "Tue";
    if (gravite == 3) return "Blesse grave";
    if (gravite == 4) return "Blesse leger";
    return "Non renseignee";
}

// Convertit le numero du motif du trajet en texte.
char* texte_motif(int motif) {
    if (motif == 1) return "Domicile-travail";
    if (motif == 2) return "Domicile-ecole";
    if (motif == 3) return "Courses";
    if (motif == 4) return "Deplacement professionnel";
    if (motif == 5) return "Loisirs";
    if (motif == -1 || motif == 0) return "Non renseigne";
    return "Autre";
}

// Affiche les informations d'un accident, de ses vehicules et de ses victimes.
void afficher_accident(DonneesAccident* accident) {
    // Separation de la cle pour retrouver l'annee et le numero de collision.
    long long annee = accident->cle / 100000000LL;
    long long collision = accident->cle % 100000000LL;

    printf(CYAN GRAS "\n====================================================\n" RESET);
    printf(CYAN GRAS "   DETAILS DE L'ACCIDENT N°%08lld (Annee %lld)\n" RESET, collision, annee);
    printf(CYAN GRAS "====================================================\n" RESET);

    DonneesVehicule* vehicule = accident->liste_vehicules;
    while (vehicule != NULL) {
        printf(CYAN "--------------------------------------------------------------------" RESET);
        printf(BLEU GRAS "\n                Vehicule %s" RESET " | " GRAS "Trajet : " RESET "%s\n",
               vehicule->id_vehicule, texte_motif(vehicule->motif));
        printf(CYAN "--------------------------------------------------------------------\n" RESET);

        // Affichage de toutes les victimes du vehicule.
        DonneesVictime* victime = vehicule->liste_victimes;
        while (victime != NULL) {
            if (victime->age >= 0) {
                printf(GRAS "   Age : " RESET "%d ans", victime->age);
            } else {
                printf(GRAS "   Age : " RESET "Non renseigne");
            }
            printf(" | " GRAS "Type : " RESET "%s | " GRAS "Genre : " RESET "%s | " ROUGE GRAS "%s\n" RESET,
                   texte_type_usager(victime->type_usager),
                   texte_genre(victime->genre),
                   texte_gravite(victime->gravite));
            victime = victime->suivant;
        }
        vehicule = vehicule->suivant;
    }
    printf(CYAN "--------------------------------------------------------------------\n" RESET);
}

// Charge les accidents du fichier CSV puis permet de rechercher un accident.
void lancer_mode_accident(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAccident* racine = NULL;
    DonneesLigne ligne;

    // Lecture du fichier CSV ligne par ligne.
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        long long collision = 0;

        // On conserve uniquement les lignes correspondant aux criteres.
        if (ligne.annee >= 2005 && ligne.annee <= 2024 &&
            ligne.id_vehicule[0] != '\0' &&
            convertir_id_collision(ligne.id_accident, &collision) == 1) {

            // Construction d'une cle unique avec l'annee et la collision.
            long long cle = (long long)ligne.annee * 100000000LL + collision;
            racine = inserer_accident_avl(racine, cle);
            DonneesAccident* accident = rechercher_accident_avl(racine, cle);

            if (accident != NULL) {
                DonneesVehicule* vehicule = obtenir_ou_ajouter_vehicule(accident, ligne.id_vehicule, ligne.motif);

                // Calcul de l'age a partir de l'annee de naissance.
                int age = -1;
                if (ligne.annee_naissance > 0 && ligne.annee_naissance <= ligne.annee) {
                    age = ligne.annee - ligne.annee_naissance;
                }

                ajouter_victime(vehicule, age, ligne.type_usager, ligne.genre, ligne.gravite);
            }
        }
    }
    fclose(fichier);

    // Variables utilisees pour recuperer les saisies de l'utilisateur.
    char saisie[64];
    char reste;
    int annee = -1;

    // Le menu reste actif tant que l'utilisateur ne saisit pas 0.
    while (annee != 0) {
        printf(CYAN GRAS "\n====================================================\n" RESET);
        printf(CYAN GRAS "              RECHERCHE D'UN ACCIDENT               \n" RESET);
        printf(CYAN GRAS "====================================================\n" RESET);
        printf(BLEU GRAS "Entrez une annee entre 2005 et 2024 (0 pour quitter) : " RESET);

        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        // Verification de la saisie de l'annee.
        if (sscanf(saisie, "%d %c", &annee, &reste) != 1) {
            printf(ROUGE GRAS "[ERREUR] Saisie invalide. Veuillez entrer une annee.\n" RESET);
            annee = -1;
            continue;
        }

        if (annee == 0) {
            break;
        }

        // Verification de l'intervalle autorise.
        if (annee < 2005 || annee > 2024) {
            printf(ROUGE GRAS "[ERREUR] Annee invalide (doit etre entre 2005 et 2024).\n" RESET);
            continue;
        }

        printf(BLEU GRAS "Numero de collision (1 a 8 chiffres, ex: 00000045) : " RESET);
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        saisie[strcspn(saisie, "\r\n")] = '\0';

        // Verification du numero de collision.
        long long collision = 0;
        if (convertir_id_collision(saisie, &collision) == 0) {
            printf(ROUGE GRAS "[ERREUR] Identifiant de collision invalide.\n" RESET);
            continue;
        }

        // Recherche de l'accident dans l'arbre AVL.
        long long cle = (long long)annee * 100000000LL + collision;
        DonneesAccident* accident = rechercher_accident_avl(racine, cle);

        if (accident != NULL) {
            afficher_accident(accident);
        } else {
            printf(ROUGE GRAS "\n[ERREUR] Aucun accident ne correspond a cette recherche.\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode CRASH_DATA. Au revoir !\n" RESET);

    // Liberation de toute la memoire avant de quitter.
    liberer_arbre_accidents(racine);
}
