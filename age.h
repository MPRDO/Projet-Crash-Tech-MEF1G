// Prototypes des fonctions utilisées pour construire la liste et afficher les statistiques par âge. 

#ifndef AGE_H
#define AGE_H

#include "structures.h"

Chainon* creer_age(int age);

Chainon* inserer_age(Chainon* tete, int age);

Chainon* chercher_age(Chainon* tete, int age);

void liberer_age(Chainon* tete);

void compter_personne(Chainon* c, Ligne l);

int compter(Chainon* c, int type, int genre);

void afficher_barre(int nombre, int total, int sens, int maximum);

void traitement_age(FILE* fichier);

#endif
