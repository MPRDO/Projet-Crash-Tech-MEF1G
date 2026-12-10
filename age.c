#include "age.h"
#include "lecture.h"

Chainon* creer_age(int age) {

    Chainon* nouveau = malloc(sizeof(Chainon));

    if (nouveau == NULL) {
        erreur("Memoire insuffisante");
    }

    nouveau->age = age;

    nouveau->conducteurs_hommes = 0;
    nouveau->conducteurs_femmes = 0;
    nouveau->conducteurs_inconnus = 0;

    nouveau->passagers_hommes = 0;
    nouveau->passagers_femmes = 0;
    nouveau->passagers_inconnus = 0;

    nouveau->pietons_hommes = 0;
    nouveau->pietons_femmes = 0;
    nouveau->pietons_inconnus = 0;

    nouveau->suivant = NULL;

    return nouveau;
}

Chainon* inserer_age(Chainon* tete, int age) {

    if (tete == NULL || age < tete->age) {

        Chainon* nouveau = creer_age(age);

        nouveau->suivant = tete;

        return nouveau;
    }

    if (age > tete->age) {

        tete->suivant = inserer_age(
            tete->suivant, age
        );
    }

    return tete;
}

Chainon* chercher_age(Chainon* tete, int age) {

    while (tete != NULL && tete->age != age) {

        tete = tete->suivant;
    }

    return tete;
}

void liberer_age(Chainon* tete) {

    while (tete != NULL) {

        Chainon* suivant = tete->suivant;

        free(tete);

        tete = suivant;
    }
}
