#ifndef AGE_H
#define AGE_H

typedef struct Age {
    int age;
    int genre[3];
    int type_usager[3];
    struct Age* suivant;
} DonneesAge;

void lancer_mode_age(const char* chemin_fichier);

#endif

