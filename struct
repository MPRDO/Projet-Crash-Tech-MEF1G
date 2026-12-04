#ifndef STRUCT_H
#define STRUCT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int annee, collision, emplacement, type, gravite, genre, naissance, trajet;
    char id_vehicule[32];
} Ligne;

typedef struct {
    int accidents, indemnes, morts, blesses_graves, blesses_legers;
} StatAnnee;

typedef struct Chainon {
    int age;
    int conducteurs_hommes, conducteurs_femmes, conducteurs_inconnus;
    int passagers_hommes, passagers_femmes, passagers_inconnus;
    int pietons_hommes, pietons_femmes, pietons_inconnus;
    struct Chainon *suivant;
} Chainon;

typedef struct Victime {
    int age, genre, gravite, type;
    struct Victime *suivant;
} Victime;
typedef struct Vehicule {
    char identifiant[32];
    int trajet;
    Victime *personnes;
    struct Vehicule *suivant;
} Vehicule;
typedef struct Accident {
    long long cle;
    int hauteur;
    struct Accident *gauche, *droite;
    Vehicule *vehicules;
} Accident;
