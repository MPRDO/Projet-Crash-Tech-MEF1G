#ifndef LECTURE_H
#define LECTURE_H

#include "structures.h"

void erreur(const char* message);

FILE* ouvrir(const char* nom);

int lire_ligne(FILE* fichier, Ligne* ligne);

int age_victime(Ligne ligne);

long long cle_accident(int annee, int collision);

int demander(const char* message, int* valeur);

#endif