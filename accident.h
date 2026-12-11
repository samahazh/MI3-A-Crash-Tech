#ifndef ACCIDENT_H
#define ACCIDENT_H

// Structure qui contient les informations d'une victime
typedef struct Victime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct Victime* suivant;
} DonneesVictime;

// Structure qui contient les informations d'un vehicule
typedef struct Vehicule {
    char id_vehicule[16];
    int motif;
    DonneesVictime* liste_victimes;
    struct Vehicule* suivant;
} DonneesVehicule;

typedef struct Accident DonneesAccident;

DonneesVehicule* obtenir_ou_ajouter_vehicule(DonneesAccident* accident, char* id_vehicule, int motif);
void ajouter_victime(DonneesVehicule* vehicule, int age, int type, int genre, int gravite);
void liberer_arbre_accidents(DonneesAccident* racine);
int convertir_id_collision(char* texte, long long* resultat);
char* texte_type_usager(int type);
char* texte_genre(int genre);
char* texte_gravite(int gravite);
char* texte_motif(int motif);
void afficher_accident(DonneesAccident* accident);
void lancer_mode_accident(char* chemin_fichier);

#endif
