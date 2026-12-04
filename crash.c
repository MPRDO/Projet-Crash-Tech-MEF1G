#include "crash.h"
#include "lecture.h"

Accident* creer_accident(long long cle) {

    Accident* nouveau = malloc(sizeof(Accident));

    if (nouveau == NULL) {
        erreur("Memoire insuffisante");
    }

    nouveau->cle = cle;
    nouveau->hauteur = 1;

    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    nouveau->vehicules = NULL;

    return nouveau;
}

int hauteur(Accident* a) {

    if (a == NULL) {
        return 0;
    }

    return a->hauteur;
}

void actualiser(Accident* a) {

    int g = hauteur(a->gauche);
    int d = hauteur(a->droite);

    if (g > d) {
        a->hauteur = g + 1;
    }
    else {
        a->hauteur = d + 1;
    }
}

Accident* rotation_gauche(Accident* a) {

    Accident* b = a->droite;

    a->droite = b->gauche;
    b->gauche = a;

    actualiser(a);
    actualiser(b);

    return b;
}

Accident* rotation_droite(Accident* a) {

    Accident* b = a->gauche;

    a->gauche = b->droite;
    b->droite = a;

    actualiser(a);
    actualiser(b);

    return b;
}

Accident* double_rotation_gauche(Accident* a) {

    a->droite = rotation_droite(a->droite);

    return rotation_gauche(a);
}

Accident* double_rotation_droite(Accident* a) {

    a->gauche = rotation_gauche(a->gauche);

    return rotation_droite(a);
}
