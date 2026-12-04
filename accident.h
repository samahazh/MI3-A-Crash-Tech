#include "accident.h"
#include "csv.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DonneesVehicule *obtenir_vehicule(DonneesAccident *a,
                                         const char *identifiant, int motif) {
    for (DonneesVehicule *v = a->liste_vehicules; v != NULL; v = v->suivant) {
        if (strcmp(v->id_vehicule, identifiant) == 0) {
            return v;
        }
    }
    DonneesVehicule *v = calloc(1, sizeof *v);
    if (v == NULL) {
        return NULL;
    }
    strcpy(v->id_vehicule, identifiant); /* longueur verifiee au parsing */
    v->motif = motif;
    v->suivant = a->liste_vehicules;
    a->liste_vehicules = v;
    return v;
}
int ajouter_victime(DonneesVehicule *v, int age, int type,
                          int genre, int gravite) {
    DonneesVictime *p = malloc(sizeof *p);
    if (p == NULL) {
        return 0;
    }
    p->age = age;
    p->type_usager = type;
    p->genre = genre;
    p->gravite = gravite;
    p->suivant = v->liste_victimes;
    v->liste_victimes = p;
    return 1;
}
void liberer_arbre(DonneesAccident *a) {
    if (a == NULL) {
        return;
    }
    liberer_arbre(a->gauche);
    liberer_arbre(a->droite);
    DonneesVehicule *v = a->liste_vehicules;
    while (v) {
        DonneesVehicule *suivant_v = v->suivant;
        DonneesVictime *p = v->liste_victimes;
        while (p) {
            DonneesVictime *suivant_p = p->suivant;
            free(p);
            p = suivant_p;
        }
        free(v);
        v = suivant_v;
    }
    free(a);
}
int identifiant_collision(const char *texte, long long *resultat) {
    long long n = 0;
    size_t longueur = strlen(texte);
    if (longueur == 0 || longueur > 8) {
        return 0;
    }
    for (size_t i = 0; i < longueur; ++i) {
        if (texte[i] < '0' || texte[i] > '9') {
            return 0;
        }
        n = n * 10 + texte[i] - '0';
    }
    *resultat = n;
    return 1;
}
const char *nom_type(int type) {
    switch (type) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Non renseigne";
    }
}

const char *nom_genre(int genre) {
    switch (genre) {
        case 1: return "Masculin";
        case 2: return "Feminin";
        default: return "Non renseigne";
    }
}

const char *nom_gravite(int gravite) {
    switch (gravite) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse grave";
        case 4: return "Blesse leger";
        default: return "Non renseignee";
    }
}

const char *nom_motif(int motif) {
    switch (motif) {
        case 1: return "Domicile-travail";
        case 2: return "Domicile-ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        case -1:
        case 0: return "Non renseigne";
        default: return "Autre";
    }
}

void afficher_accident(const DonneesAccident *a) {
    printf("\n" BLEU GRAS "========== ACCIDENT %lld ==========" RESET "\n", a->cle);
    for (const DonneesVehicule *v = a->liste_vehicules; v; v = v->suivant) {
        printf("\n" CYAN GRAS "Vehicule %s" RESET " | Trajet : %s (%d)\n",
               v->id_vehicule, nom_motif(v->motif), v->motif);
        for (const DonneesVictime *p = v->liste_victimes; p != NULL; p = p->suivant) {
            if (p->age >= 0) {
                printf("  - Age : %d", p->age);
            } else {
                printf("  - Age : non renseigne");
            }
            printf(" | %s | %s | %s\n", nom_type(p->type_usager),
                   nom_genre(p->genre), nom_gravite(p->gravite));
        }
    }
    printf(BLEU "====================================" RESET "\n");
}
/* csv.c retourne 1 pour une ligne valide et 0 en fin de fichier. */
void lancer_mode_accident(const char *chemin_fichier) {
    if (chemin_fichier == NULL) {
        printf(ROUGE "Erreur : chemin de fichier absent.\n" RESET);
        return;
    }

    FILE *fichier = ouvrir_fichier_csv((char *)chemin_fichier);
    if (fichier == NULL) {
        printf(ROUGE "Impossible d'ouvrir le fichier CSV.\n" RESET);
        return;
    }

    DonneesAccident *racine = NULL;
    DonneesLigne donnee;
    int statut = 0;
    int erreur = 0;
    long nombre_victimes = 0;

    while ((statut = lire_ligne_csv(fichier, &donnee)) == 1) {
        long long collision = 0;

        if (donnee.annee < 2005 || donnee.annee > 2024 ||
            donnee.annee_naissance > donnee.annee ||
            donnee.id_vehicule[0] == '\0' ||
            !identifiant_collision(donnee.id_accident, &collision)) {
            printf(ROUGE "Erreur : donnees CSV invalides.\n" RESET);
            erreur = 1;
            break;
        }

        long long cle = (long long)donnee.annee * 100000000LL + collision;
        DonneesAccident *accident = NULL;
        DonneesAccident *nouvelle_racine = inserer_accident_avl(racine, cle, &accident);

        if (accident == NULL) {
            erreur = 1;
            break;
        }
        racine = nouvelle_racine;

        DonneesVehicule *vehicule = obtenir_vehicule(
            accident, donnee.id_vehicule, donnee.motif);

        if (vehicule == NULL) {
            erreur = 1;
            break;
        }

        int age = -1;
        if (donnee.annee_naissance > 0) {
            age = donnee.annee - donnee.annee_naissance;
        }
        if (ajouter_victime(vehicule, age, donnee.type_usager,
                           donnee.genre, donnee.gravite) == 0) {
            erreur = 1;
            break;
        }

        nombre_victimes++;
    }

    if (statut < 0 || ferror(fichier)) {
        erreur = 1;
    }
    if (fclose(fichier) != 0) {
        erreur = 1;
    }

    if (erreur != 0) {
        printf(ROUGE "Erreur pendant le chargement du CSV.\n" RESET);
        liberer_arbre(racine);
        return;
    }

    printf(VERT "Chargement termine : %ld victimes.\n" RESET, nombre_victimes);

    char saisie[128];
    int continuer = 1;
    while (continuer == 1) {
        int annee = 0;
        long long collision = 0;

        printf("\n" BLEU GRAS "--- Recherche d'accident (q pour quitter) ---\n" RESET);
        printf(CYAN "Annee (2005-2024) : " RESET);
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        saisie[strcspn(saisie, "\r\n")] = '\0';

        if (strcmp(saisie, "q") == 0 || strcmp(saisie, "Q") == 0) {
            continuer = 0;
        } else {
            /* Verification avant convertir_nombre, qui retourne un int. */
            int valide = 1;
            if (saisie[0] == '\0') {
                valide = 0;
            }
            for (int i = 0; saisie[i] != '\0'; i++) {
                if (saisie[i] < '0' || saisie[i] > '9') {
                    valide = 0;
                }
            }
            if (valide == 1) {
                annee = convertir_nombre(saisie);
            }

            if (valide == 0 || annee < 2005 || annee > 2024) {
                printf(JAUNE "Annee invalide.\n" RESET);
                continue;
            }

            printf(CYAN "Collision ID (1 a 8 chiffres) : " RESET);
            if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
                break;
            }
            saisie[strcspn(saisie, "\r\n")] = '\0';

            if (identifiant_collision(saisie, &collision) == 0) {
                printf(JAUNE "Identifiant invalide.\n" RESET);
                continue;
            }

            long long cle = (long long)annee * 100000000LL + collision;
            DonneesAccident *accident = rechercher_accident_avl(racine, cle);

            if (accident != NULL) {
                printf(VERT "Accident trouve !\n" RESET);
                afficher_accident(accident);
            } else {
                printf(ROUGE "Aucun accident ne correspond a cette recherche.\n" RESET);
            }
        }
    }

    liberer_arbre(racine);
}
