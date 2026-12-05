# Crash Tech - Analyse des Accidents de la Route (2005 - 2024)

## Compilation et Exécution

Le projet utilise un fichier `Makefile` pour faciliter la compilation :

1. **Compiler le programme :**
   Ouvrez le terminal dans le dossier du projet et tapez :
   'make re'

2. **Lancer l'application :**
   Une fois la compilation terminée, exécutez le programme en précisant le mode de traitement souhaité et le chemin du fichier CSV :
   './crashTech <MODE> <fichier.csv>'

    Exemples d'exécution :
   './crashTech YEAR_DATA data.sorted.csv'
   './crashTech AGE_DATA data.sorted.csv'
   './crashTech CRASH_DATA data.sorted.csv'

3. **Nettoyer le dossier :**
   Pour supprimer l'exécutable généré :
   'make clean'

## Présentation du projet

Ce projet consiste à développer une application d'analyse statistique des accidents de la route survenus en France entre 2005 et 2024 en langage C, fonctionnant dans le terminal à partir d'un fichier de données brut au format .csv (plus de 1,28 million d'accidents et près de 2,9 millions de victimes).   

**L'objectif principal est de proposer une application permettant de :**

* Charger, filtrer et structurer un volume massif de données routières.
* Consulter les statistiques annuelles d'accidents et de gravité des blessures.
* Visualiser des pyramides des âges interactives avec filtres combinés.
* Rechercher instantanément le détail complet d'un accident (véhicules impliqués et victimes associées).
  
Ce projet met en pratique des notions de programmation en C : les tableaux statiques, les listes chaînées triées, les arbres binaires de recherche équilibrés (AVL), l'allocation dynamique et la libération complète de la mémoire.   

---

## Fonctionnalités principales :

### Mode YEAR_DATA (Tableau statique)

Ce mode fournit les statistiques globales par année entre 2005 et 2024.   

**Structure utilisée :** 
Un tableau statique de 20 cases (une case par année).

**Il permet de visualiser :**
* Le nombre total d'accidents distincts sur l'année sélectionnée.
* La répartition des victimes selon la gravité (Indemnes, Tués, Blessés graves, Blessés légers).

## Mode AGE_DATA (Liste chaînée)

Ce mode permet d'analyser la répartition par âge des personnes impliquées dans les accidents.   

**Structure utilisée :** 
Une liste chaînée triée par âge croissant, chaque maillon stockant une matrice de compteurs par genre et par type d'usager.

**Il permet de visualiser :**
* Des pyramides par genre : pourcentages côte à côte (Hommes, Femmes, Autre) et graphique en barres (#), avec filtre optionnel par type d'usager.
* Des pyramides par type d'usager : pourcentages côte à côte (Conducteurs, Passagers, Piétons) et graphique en barres (#), avec filtre optionnel par genre.
* Des pyramides par filtres précis : effectifs et pourcentages ciblés sur une sous-population précise (ex. : femmes piétonnes).

## Mode CRASH_DATA (Arbre AVL + Listes chaînées)

Ce mode permet de rechercher un accident précis à partir de son année et de son identifiant de collision.   

**Structure utilisée :**

* Un arbre AVL trié par clé unique garantissant une recherche en O(log n).
* Chaque nœud d'accident contient une liste chaînée triée des véhicules impliqués (identifiant du vehicule et motif de trajet).
* Chaque véhicule contient une liste chaînée triée des victimes associées (âge, type d'usager, genre et gravité).

---

## Informations sur le projet :

* Architecture modulaire : le code est divisé en modules pour une meilleure lisibilité (main.c, csv.h/csv.c, annee.h/annee.c, age.h/age.c, accident.h/accident.c, avl.h/avl.c, couleurs.h).
* Gestion mémoire : toutes les structures allouées dynamiquement (listes chaînées et arbre AVL complet) sont intégralement libérées avant la fermeture du programme.
* Sécurité et robustesse : contrôle des arguments en ligne de commande, validation des saisies clavier (fgets / sscanf) pour bloquer les entrées invalides, et messages d'erreur.

---

Projet réalisé par Azhani Samah, Feniche elfenich, Rasamuraly Atcchaya (Équipe MI3 - A) dans le cadre de la matière "Informatique - Pré-Ing 2 - 2026/2027" à CY Tech.

   
   
