#ifndef AGE_H
#define AGE_H

// Structure qui stocke les statistiques pour chaque age
typedef struct DonneesAge {
    int age;
    int compteurs[3][3];
    struct DonneesAge* suivant;
} DonneesAge;

DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type);
void liberer_liste_age(DonneesAge* liste);
void afficher_pyramide(DonneesAge* liste, int mode, int filtre_genre, int filtre_type);
void lancer_mode_age(char* chemin_fichier);

#endif
