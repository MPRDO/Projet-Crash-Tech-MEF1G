// Prototypes des fonctions communes de lecture du CSV et de saisie utilisateur.

#ifndef LECTURE_H
#define LECTURE_H

#include "structures.h"

void erreur(char* message);

FILE* ouvrir(char* nom);

int lire_ligne(FILE* fichier, Ligne* ligne);

int age_victime(Ligne ligne);

long long cle_accident(int annee, int collision);

int demander(char* message, int* valeur);

#endif
