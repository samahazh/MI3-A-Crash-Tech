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

void lancer_mode_accident(char* chemin_fichier);

#endif
