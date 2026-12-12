#include "accident.h"
#include "avl.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
- Cherche un véhicule dans la liste chaînée d'un accident, ou l'ajoute dans l'ordre s'il n'existe pas.
- Paramètres : l'accident concerné, l'identifiant du véhicule et le motif du trajet.
- Renvoie : l'adresse du véhicule trouvé ou créé.
*/
DonneesVehicule* obtenir_ou_ajouter_vehicule(DonneesAccident* accident, char* id_vehicule, int motif) {
    DonneesVehicule* courant = accident->liste_vehicules;
    DonneesVehicule* precedent = NULL;

    // Recherche de la bonne position dans la liste triee :
    while (courant != NULL && strcmp(courant->id_vehicule, id_vehicule) < 0) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant != NULL && strcmp(courant->id_vehicule, id_vehicule) == 0) {
        return courant;
    }

    // Creation et insertion du nouveau vehicule :
    DonneesVehicule* nouveau = malloc(sizeof(DonneesVehicule));
    if (nouveau == NULL) {
        printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
        exit(1);
    }
    strcpy(nouveau->id_vehicule, id_vehicule);
    nouveau->motif = motif;
    nouveau->liste_victimes = NULL;
    nouveau->suivant = courant;

    if (precedent == NULL) {
        accident->liste_vehicules = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

/*
- Ajoute une victime dans la liste d'un véhicule en la triant par type d'usager.
- Paramètres : le véhicule concerné, l'âge, le type d'usager, le genre et la gravité.
*/
void ajouter_victime(DonneesVehicule* vehicule, int age, int type, int genre, int gravite) {
    DonneesVictime* nouvelle = malloc(sizeof(DonneesVictime));
    if (nouvelle == NULL) {
        printf(ROUGE GRAS "[ERREUR] Erreur d'allocation memoire\n" RESET);
        exit(1);
    }

    nouvelle->age = age;
    nouvelle->type_usager = type;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;

    DonneesVictime* courant = vehicule->liste_victimes;
    DonneesVictime* precedent = NULL;

    // Recherche de la position selon le type d'usager :
    while (courant != NULL && courant->type_usager <= type) {
        precedent = courant;
        courant = courant->suivant;
    }

    nouvelle->suivant = courant;
    if (precedent == NULL) {
        vehicule->liste_victimes = nouvelle;
    } else {
        precedent->suivant = nouvelle;
    }
}

/*
- Libère toute la mémoire de l'arbre AVL ainsi que les listes de véhicules et de victimes.
- Paramètres : le nœud courant de l'arbre des accidents.
*/
void liberer_arbre_accidents(DonneesAccident* noeud) {
    if (noeud == NULL) {
        return;
    }

    // Liberation recursive des sous-arbres :
    liberer_arbre_accidents(noeud->gauche);
    liberer_arbre_accidents(noeud->droite);

    // Liberation des listes chainees de vehicules et de victimes :
    DonneesVehicule* vehicule = noeud->liste_vehicules;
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

    free(noeud);
}

/*
- Vérifie qu'un identifiant de collision contient uniquement entre 1 et 8 chiffres et le convertit.
- Paramètres : le texte saisi et l'adresse où stocker le nombre converti.
- Renvoie : 1 si l'identifiant est valide, 0 sinon.
*/
int convertir_id_collision(char* texte, long long* resultat) {
    long long valeur = 0;
    int longueur = strlen(texte);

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

/*
- Donne le texte correspondant au code du type d'usager.
- Paramètres : le code du type d'usager.
- Renvoie : la chaîne de caractères correspondante.
*/
char* texte_type_usager(int type) {
    if (type == 1) return "Conducteur";
    if (type == 2) return "Passager";
    if (type == 3) return "Pieton";
    return "Non renseigne";
}

/*
- Donne le texte correspondant au code du genre.
- Paramètres : le code du genre.
- Renvoie : la chaîne de caractères correspondante.
*/
char* texte_genre(int genre) {
    if (genre == 1) return "Masculin";
    if (genre == 2) return "Feminin";
    return "Non renseigne";
}

/*
- Donne le texte correspondant au code de gravité.
- Paramètres : le code de la gravité.
- Renvoie : la chaîne de caractères correspondante.
*/
char* texte_gravite(int gravite) {
    if (gravite == 1) return "Indemne";
    if (gravite == 2) return "Tue";
    if (gravite == 3) return "Blesse grave";
    if (gravite == 4) return "Blesse leger";
    return "Non renseignee";
}

/*
- Donne le texte correspondant au code du motif de déplacement.
- Paramètres : le code du motif.
- Renvoie : la chaîne de caractères correspondante.
*/
char* texte_motif(int motif) {
    if (motif == 1) return "Domicile-travail";
    if (motif == 2) return "Domicile-ecole";
    if (motif == 3) return "Courses";
    if (motif == 4) return "Deplacement professionnel";
    if (motif == 5) return "Loisirs";
    if (motif == -1 || motif == 0) return "Non renseigne";
    return "Autre";
}

/*
- Affiche les détails d'un accident avec chacun de ses véhicules et ses victimes.
- Paramètres : l'accident à afficher.
*/
void afficher_accident(DonneesAccident* accident) {
    long long annee = accident->identifiant / 100000000LL;
    long long collision = accident->identifiant % 100000000LL;

    printf(CYAN GRAS "\n====================================================\n" RESET);
    printf(CYAN GRAS "   DETAILS DE L'ACCIDENT N°%08lld (Annee %lld)\n" RESET, collision, annee);
    printf(CYAN GRAS "====================================================\n" RESET);

    // Parcours des vehicules et de leurs victimes :
    DonneesVehicule* vehicule = accident->liste_vehicules;
    while (vehicule != NULL) {
        printf(CYAN "--------------------------------------------------------------------" RESET);
        printf(BLEU GRAS "\n                Vehicule %s" RESET " | " GRAS "Trajet : " RESET "%s\n",
               vehicule->id_vehicule, texte_motif(vehicule->motif));
        printf(CYAN "--------------------------------------------------------------------\n" RESET);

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

/*
- Fonction principale du mode CRASH_DATA.
- Lit le fichier CSV, construit l'arbre AVL des accidents et gère la recherche utilisateur.
- Paramètres : le chemin du fichier CSV.
*/
void lancer_mode_accident(char* chemin_fichier) {
    FILE* fichier = ouvrir_fichier_csv(chemin_fichier);

    DonneesAccident* racine = NULL;
    DonneesLigne ligne;

    // Lecture du fichier CSV et construction de l'arbre AVL :
    while (lire_ligne_csv(fichier, &ligne) == 1) {
        long long collision = 0;

        if (ligne.annee >= 2005 && ligne.annee <= 2024 &&
            ligne.id_vehicule[0] != '\0' &&
            convertir_id_collision(ligne.id_accident, &collision) == 1) {

            long long numero_accident = (long long)ligne.annee * 100000000LL + collision;
            racine = inserer_accident_avl(racine, numero_accident);
            DonneesAccident* accident = rechercher_accident_avl(racine, numero_accident);

            if (accident != NULL) {
                DonneesVehicule* vehicule = obtenir_ou_ajouter_vehicule(accident, ligne.id_vehicule, ligne.motif);

                int age = -1;
                if (ligne.annee_naissance > 0 && ligne.annee_naissance <= ligne.annee) {
                    age = ligne.annee - ligne.annee_naissance;
                }

                ajouter_victime(vehicule, age, ligne.type_usager, ligne.genre, ligne.gravite);
            }
        }
    }
    fclose(fichier);

    char saisie[64];
    char reste;
    int annee = -1;

    // Menu de recherche d'un accident :
    while (annee != 0) {
        printf(CYAN GRAS "\n====================================================\n" RESET);
        printf(CYAN GRAS "              RECHERCHE D'UN ACCIDENT               \n" RESET);
        printf(CYAN GRAS "====================================================\n" RESET);
        printf(BLEU GRAS "Entrez une annee entre 2005 et 2024 (0 pour quitter) : " RESET);

        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }

        if (sscanf(saisie, "%d %c", &annee, &reste) != 1) {
            printf(ROUGE GRAS "[ERREUR] Saisie invalide. Veuillez entrer une annee.\n" RESET);
            annee = -1;
            continue;
        }

        if (annee == 0) {
            break;
        }

        if (annee < 2005 || annee > 2024) {
            printf(ROUGE GRAS "[ERREUR] Annee invalide (doit etre entre 2005 et 2024).\n" RESET);
            continue;
        }

        printf(BLEU GRAS "Numero de collision (1 a 8 chiffres, ex: 00000045) : " RESET);
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        for (int i = 0; saisie[i] != '\0'; i++) {
            if (saisie[i] == '\n' || saisie[i] == '\r') {
                saisie[i] = '\0';
            }
        }

        long long collision = 0;
        if (convertir_id_collision(saisie, &collision) == 0) {
            printf(ROUGE GRAS "[ERREUR] Identifiant de collision invalide.\n" RESET);
            continue;
        }

        // Recherche de l'accident correspondant dans l'arbre :
        long long numero_accident = (long long)annee * 100000000LL + collision;
        DonneesAccident* accident = rechercher_accident_avl(racine, numero_accident);

        if (accident != NULL) {
            afficher_accident(accident);
        } else {
            printf(ROUGE GRAS "\n[ERREUR] Aucun accident ne correspond a cette recherche.\n" RESET);
        }
    }

    printf(VERT GRAS "\nFermeture du mode CRASH_DATA. Au revoir !\n" RESET);

    liberer_arbre_accidents(racine);
}
