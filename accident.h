
#ifndef ACCIDENT_H
#define ACCIDENT_H

// Structure qui contient les informations d'une victime.
typedef struct Victime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct Victime* suivant; // Pointeur vers la victime suivante.
} DonneesVictime;

// Structure qui contient les informations d'un vehicule.
typedef struct Vehicule {
    char id_vehicule[16];
    int motif;
    DonneesVictime* liste_victimes; // Liste des victimes du vehicule.
    struct Vehicule* suivant; // Pointeur vers le vehicule suivant.
} DonneesVehicule;

// Lance le mode de recherche et d'affichage des accidents.
void lancer_mode_accident(char* chemin_fichier);

#endif
