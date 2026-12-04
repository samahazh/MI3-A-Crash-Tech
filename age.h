#ifndef AGE_H
#define AGE_H

typedef struct DonneesAge {
    int age;
    int genre[3];
    int type_usager[3];
    struct DonneesAge* suivant;
} DonneesAge;

DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type);
void liberer_liste_age(DonneesAge* liste);
void afficher_stats_age(DonneesAge* element);
void lancer_mode_age(char* chemin_fichier);

#endif
