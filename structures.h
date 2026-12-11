#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

typedef struct {
    int accidents;
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} StatAnnee;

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

typedef struct Victime {
    int age;
    int genre;
    int gravite;
    int type;

    struct Victime* suivant;
} Victime;

typedef struct Vehicule {
    char identifiant[32];
    int trajet;

    Victime* personnes;

    struct Vehicule* suivant;
} Vehicule;

typedef struct Accident {
    long long cle;
    int hauteur;

    struct Accident* gauche;
    struct Accident* droite;

    Vehicule* vehicules;
} Accident;

#endif
