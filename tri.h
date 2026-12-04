#ifndef TRI_H
#define TRI_H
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

void erreur(const char *message);
FILE *ouvrir(const char *nom);
int lire_ligne(FILE *fichier, Ligne *ligne);
int age_victime(Ligne ligne);
long long cle_accident(int annee, int collision);
int demander(const char *message, int *valeur);

void traitement_annee(FILE *fichier);
void traitement_age(FILE *fichier);
void traitement_accident(FILE *fichier);
Accident *inserer(Accident *a, long long cle);
Accident *rechercher(Accident *a, long long cle);
void liberer(Accident *a);

#endif
