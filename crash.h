#ifndef CRASH_H
#define CRASH_H

#include "structures.h"

Accident* creer_accident(long long cle);

int hauteur(Accident* a);

void actualiser(Accident* a);

Accident* rotation_gauche(Accident* a);

Accident* rotation_droite(Accident* a);

Accident* double_rotation_gauche(Accident* a);

Accident* double_rotation_droite(Accident* a);

Accident* equilibrer(Accident* a);

Accident* inserer(Accident* a, long long cle);

Accident* rechercher(Accident* a, long long cle);

Vehicule* creer_vehicule(Ligne ligne);

Vehicule* chercher_vehicule(Vehicule* tete, char identifiant[]);

Vehicule* inserer_vehicule(Vehicule* tete, Ligne ligne);

Victime* creer_victime(Ligne ligne);

Victime* inserer_victime(Victime* tete, Ligne ligne);

void ajouter_victime(Accident* a, Ligne ligne);

void afficher_victime(Victime* p);

void afficher_vehicule(Vehicule* v);

void afficher(Accident* a);

void liberer_victimes(Victime* tete);

void liberer_vehicules(Vehicule* tete);

void liberer(Accident* a);

void traitement_accident(FILE* fichier);

#endif