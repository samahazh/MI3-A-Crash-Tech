#ifndef ACCIDENT_H
#define ACCIDENT_H

typedef struct Victime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct Victime* suivant;
} DonneesVictime;

typedef struct Vehicule {
    char id_vehicule[16];
    int motif;
    DonneesVictime* liste_victimes;
    struct Vehicule* suivant;
} DonneesVehicule;

void lancer_mode_accident(char* chemin_fichier);

#endif
