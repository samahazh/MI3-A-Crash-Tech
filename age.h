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

awk -F';' '$1 ~ /^[0-9]+$/ && $8 ~ /^[0-9]+$/ && ($1 - $8 == 0) { print "type=" $5 " genre=" $7 }' cy_crash_tech_big_shuffled.csv | sort | uniq -c
