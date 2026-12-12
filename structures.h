// Structures partagées entre les différents modules du programme.
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Données extraites d'une ligne du CSV. Une ligne correspond à une victime.
typedef struct {
    int annee;
    int collision;
    char id_vehicule[32];
    int emplacement;
    int type;
    int gravite;
    int genre;
    int naissance;
    int trajet;
} Ligne;

// Compteurs utilisés pour les statistiques annuelles: accidents distincts et victimes classées par gravité.
typedef struct {
    int accidents;
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} StatAnnee;

// Liste du mode AGE_DATA : un maillon par âge, avec les compteurs détaillés par type d’usager et genre.
typedef struct Chainon {
    int age;

    int conducteurs_hommes;
    int conducteurs_femmes;
    int conducteurs_inconnus;

    int passagers_hommes;
    int passagers_femmes;
    int passagers_inconnus;

    int pietons_hommes;
    int pietons_femmes;
    int pietons_inconnus;

    struct Chainon* suivant;
} Chainon;

// Une victime est rattachée à un véhicule dans le mode CRASH_DATA.
typedef struct Victime {
    int age;
    int genre;
    int gravite;
    int type;

    struct Victime* suivant;
} Victime;

// Un véhicule contient les victimes qui lui sont associées.
typedef struct Vehicule {
    char identifiant[32];
    int trajet;

    Victime* personnes;

    struct Vehicule* suivant;
} Vehicule;

// Nœud de l'AVL : la clé identifie l'accident et la liste contient ses véhicules.
typedef struct Accident {
    long long cle;
    int hauteur;

    struct Accident* gauche;
    struct Accident* droite;

    Vehicule* vehicules;
} Accident;

#endif
