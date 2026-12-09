#ifndef AGE_H
#define AGE_H

// Structure qui stocke les statistiques pour chaque age.
typedef struct DonneesAge {
    int age;
    int compteurs[3][3]; // Compteurs selon le genre et le type d'usager.
    struct DonneesAge* suivant; // Pointeur vers le maillon suivant.
} DonneesAge;

// Ajoute un age ou met a jour ses compteurs.
DonneesAge* ajouter_ou_maj_age(DonneesAge* liste, int age, int genre, int type);

// Libere la memoire de toute la liste des ages.
void liberer_liste_age(DonneesAge* liste);

// Affiche la pyramide des ages selon le mode et les filtres choisis.
void afficher_pyramide(DonneesAge* liste, int mode, int filtre_genre, int filtre_type);

// Lance le mode AGE_DATA a partir du fichier CSV.
void lancer_mode_age(char* chemin_fichier);

#endif
