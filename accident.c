#include "accident.h"
#include "couleurs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>

/* Hauteur stockee dans equilibre (0 pour un sous-arbre vide). */
static int hauteur(const DonneesAccident *a) { return a ? a->equilibre : 0; }
static int maximum(int a, int b) { return a > b ? a : b; }
static void actualiser(DonneesAccident *a) {
    a->equilibre = 1 + maximum(hauteur(a->gauche), hauteur(a->droite));
}
static DonneesAccident *rotation_droite(DonneesAccident *a) {
    DonneesAccident *b = a->gauche;
    a->gauche = b->droite;
    b->droite = a;
    actualiser(a);
    actualiser(b);
    return b;
}
static DonneesAccident *rotation_gauche(DonneesAccident *a) {
    DonneesAccident *b = a->droite;
    a->droite = b->gauche;
    b->gauche = a;
    actualiser(a);
    actualiser(b);
    return b;
}
static DonneesAccident *equilibrer(DonneesAccident *a) {
    actualiser(a);
    int balance = hauteur(a->gauche) - hauteur(a->droite);
    if (balance > 1) {
        if (hauteur(a->gauche->gauche) < hauteur(a->gauche->droite))
            a->gauche = rotation_gauche(a->gauche);
        return rotation_droite(a);
    }
    if (balance < -1) {
        if (hauteur(a->droite->droite) < hauteur(a->droite->gauche))
            a->droite = rotation_droite(a->droite);
        return rotation_gauche(a);
    }
    return a;
}
/* Retourne l'accident existant ou nouvellement cree dans *trouve. */
static DonneesAccident *inserer(DonneesAccident *racine, long long cle,
                                DonneesAccident **trouve) {
    if (!racine) {
        DonneesAccident *a = calloc(1, sizeof *a);
        if (!a) return NULL;
        a->cle = cle;
        a->equilibre = 1;
        *trouve = a;
        return a;
    }
    if (cle == racine->cle) { *trouve = racine; return racine; }
    if (cle < racine->cle) {
        DonneesAccident *enfant = inserer(racine->gauche, cle, trouve);
        if (!*trouve) return racine;
        racine->gauche = enfant;
    } else {
        DonneesAccident *enfant = inserer(racine->droite, cle, trouve);
        if (!*trouve) return racine;
        racine->droite = enfant;
    }
    return equilibrer(racine);
}
static DonneesAccident *rechercher(DonneesAccident *a, long long cle) {
    while (a && a->cle != cle) a = cle < a->cle ? a->gauche : a->droite;
    return a;
}
static DonneesVehicule *obtenir_vehicule(DonneesAccident *a,
                                         const char *identifiant, int motif) {
    for (DonneesVehicule *v = a->liste_vehicules; v; v = v->suivant)
        if (strcmp(v->id_vehicule, identifiant) == 0) return v;
    DonneesVehicule *v = calloc(1, sizeof *v);
    if (!v) return NULL;
    strcpy(v->id_vehicule, identifiant); /* longueur verifiee au parsing */
    v->motif = motif;
    v->suivant = a->liste_vehicules;
    a->liste_vehicules = v;
    return v;
}
static int ajouter_victime(DonneesVehicule *v, int age, int type,
                          int genre, int gravite) {
    DonneesVictime *p = malloc(sizeof *p);
    if (!p) return 0;
    p->age = age;
    p->type_usager = type;
    p->genre = genre;
    p->gravite = gravite;
    p->suivant = v->liste_victimes;
    v->liste_victimes = p;
    return 1;
}
static void liberer_arbre(DonneesAccident *a) {
    if (!a) return;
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
static int entier(const char *texte, int *resultat) {
    char *fin;
    long valeur;
    if (!texte || !*texte) return 0;
    errno = 0;
    valeur = strtol(texte, &fin, 10);
    if (errno || fin == texte || *fin || valeur < INT_MIN || valeur > INT_MAX)
        return 0;
    *resultat = (int)valeur;
    return 1;
}
static int identifiant_collision(const char *texte, long long *resultat) {
    long long n = 0;
    size_t longueur = strlen(texte);
    if (longueur == 0 || longueur > 8) return 0;
    for (size_t i = 0; i < longueur; ++i) {
        if (!isdigit((unsigned char)texte[i])) return 0;
        n = n * 10 + texte[i] - '0';
    }
    *resultat = n;
    return 1;
}
static int lire_ligne(FILE *f, char **ligne, size_t *capacite) {
    size_t longueur = 0;
    int c;
    if (!*ligne) {
        *capacite = 256;
        *ligne = malloc(*capacite);
        if (!*ligne) return -1;
    }
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (longueur + 1 >= *capacite) {
            if (*capacite > SIZE_MAX / 2) return -1;
            size_t nouvelle = *capacite * 2;
            char *tmp = realloc(*ligne, nouvelle);
            if (!tmp) return -1;
            *ligne = tmp;
            *capacite = nouvelle;
        }
        (*ligne)[longueur++] = (char)c;
    }
    if (ferror(f)) return -1;
    if (c == EOF && longueur == 0) return 0;
    if (longueur && (*ligne)[longueur - 1] == '\r') --longueur;
    (*ligne)[longueur] = '\0';
    return 1;
}
static int decouper(char *ligne, char *colonnes[9]) {
    char *debut = ligne;
    for (int i = 0; i < 9; ++i) {
        colonnes[i] = debut;
        char *sep = strchr(debut, ';');
        if (i == 8) return sep == NULL;
        if (!sep) return 0;
        *sep = '\0';
        debut = sep + 1;
    }
    return 0;
}
static const char *nom_type(int type) {
    switch (type) { case 1: return "Conducteur"; case 2: return "Passager";
                    case 3: return "Pieton"; default: return "Non renseigne"; }
}
static const char *nom_genre(int genre) {
    switch (genre) { case 1: return "Masculin"; case 2: return "Feminin";
                     default: return "Non renseigne"; }
}
static const char *nom_gravite(int gravite) {
    switch (gravite) { case 1: return "Indemne"; case 2: return "Tue";
                       case 3: return "Blesse grave"; case 4: return "Blesse leger";
                       default: return "Non renseignee"; }
}
static const char *nom_motif(int motif) {
    switch (motif) { case 1: return "Domicile-travail";
                     case 2: return "Domicile-ecole";
                     case 3: return "Courses";
                     case 4: return "Deplacement professionnel";
                     case 5: return "Loisirs";
                     case -1: case 0: return "Non renseigne";
                     default: return "Autre"; }
}
static void afficher_accident(const DonneesAccident *a) {
    printf("\n" BLEU GRAS "========== ACCIDENT %lld ==========" RESET "\n", a->cle);
    for (const DonneesVehicule *v = a->liste_vehicules; v; v = v->suivant) {
        printf("\n" CYAN GRAS "Vehicule %s" RESET " | Trajet : %s (%d)\n",
               v->id_vehicule, nom_motif(v->motif), v->motif);
        for (const DonneesVictime *p = v->liste_victimes; p; p = p->suivant)
            printf("  - Age : %d | %s | %s | %s\n", p->age,
                   nom_type(p->type_usager), nom_genre(p->genre),
                   nom_gravite(p->gravite));
    }
    printf(BLEU "====================================" RESET "\n");
}
void lancer_mode_accident(const char *chemin_fichier) {
    if (!chemin_fichier) { fputs(ROUGE "Erreur : chemin de fichier absent." RESET "\n", stderr); return; }
    FILE *f = fopen(chemin_fichier, "r");
    if (!f) { fprintf(stderr, ROUGE "Impossible d'ouvrir le CSV : %s" RESET "\n", strerror(errno)); return; }
    DonneesAccident *racine = NULL;
    char *ligne = NULL;
    size_t capacite = 0, numero = 0, victimes = 0;
    int statut, erreur = 0;
    while ((statut = lire_ligne(f, &ligne, &capacite)) == 1) {
        ++numero;
        if (numero == 1 && strncmp(ligne, "year;", 5) == 0) continue;
        char *c[9];
        int annee, emplacement, type, gravite, genre, naissance, motif;
        long long collision;
        if (!decouper(ligne, c) || !entier(c[0], &annee) ||
            !identifiant_collision(c[1], &collision) ||
            !*c[2] || strlen(c[2]) >= sizeof(((DonneesVehicule *)0)->id_vehicule) ||
            !entier(c[3], &emplacement) || !entier(c[4], &type) ||
            !entier(c[5], &gravite) || !entier(c[6], &genre) ||
            !entier(c[7], &naissance) || !entier(c[8], &motif) ||
            annee < 2005 || annee > 2024 || naissance < 0 || naissance > annee) {
            fprintf(stderr, ROUGE "Erreur : ligne CSV invalide (ligne %zu)." RESET "\n", numero);
            erreur = 1;
            break;
        }
        (void)emplacement; /* Champ non utilise dans CRASH_DATA. */
        long long cle = (long long)annee * 100000000LL + collision;
        DonneesAccident *a = NULL;
        DonneesAccident *nouvelle_racine = inserer(racine, cle, &a);
        if (!a) { erreur = 1; break; }
        racine = nouvelle_racine;
        DonneesVehicule *v = obtenir_vehicule(a, c[2], motif);
        if (!v || !ajouter_victime(v, annee - naissance, type, genre, gravite)) {
            erreur = 1;
            break;
        }
        ++victimes;
    }
    if (statut == -1) erreur = 1;
    if (fclose(f) != 0) erreur = 1;
    free(ligne);
    if (erreur) {
        fputs(ROUGE "Erreur de lecture ou de memoire : chargement interrompu." RESET "\n", stderr);
        liberer_arbre(racine);
        return;
    }
    printf(VERT "Chargement termine : %zu victimes lues." RESET "\n", victimes);
    char saisie[128];
    for (;;) {
        int annee;
        long long collision;
        printf("\n" BLEU GRAS "--- Recherche d'accident (q pour quitter) ---" RESET "\n");
        printf(CYAN "Annee (2005-2024) : " RESET);
        if (!fgets(saisie, sizeof saisie, stdin)) break;
        saisie[strcspn(saisie, "\r\n")] = '\0';
        if (strcmp(saisie, "q") == 0 || strcmp(saisie, "Q") == 0) break;
        if (!entier(saisie, &annee) || annee < 2005 || annee > 2024) {
            printf(JAUNE "Annee invalide." RESET "\n");
            continue;
        }
        printf(CYAN "Collision ID (1 a 8 chiffres) : " RESET);
        if (!fgets(saisie, sizeof saisie, stdin)) break;
        saisie[strcspn(saisie, "\r\n")] = '\0';
        if (!identifiant_collision(saisie, &collision)) {
            printf(JAUNE "Identifiant invalide." RESET "\n");
            continue;
        }
        long long cle = (long long)annee * 100000000LL + collision;
        DonneesAccident *a = rechercher(racine, cle);
        if (a) {
            printf(VERT "Accident trouve !" RESET "\n");
            afficher_accident(a);
        } else {
            printf(ROUGE "Aucun accident ne correspond a cette recherche." RESET "\n");
        }
    }
    liberer_arbre(racine);
}
