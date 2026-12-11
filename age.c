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
    } else {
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

Accident* equilibrer(Accident* a) {
    actualiser(a);
    int e = hauteur(a->droite) - hauteur(a->gauche);

    if (e > 1) {
        if (hauteur(a->droite->gauche) > hauteur(a->droite->droite)) {
            return double_rotation_gauche(a);
        }
        return rotation_gauche(a);
    }

    if (e < -1) {
        if (hauteur(a->gauche->droite) > hauteur(a->gauche->gauche)) {
            return double_rotation_droite(a);
        }
        return rotation_droite(a);
    }
    return a;
}

Accident* inserer(Accident* a, long long cle) {
    if (a == NULL) {
        return creer_accident(cle);
    }
    if (cle < a->cle) {
        a->gauche = inserer(a->gauche, cle);
    } else if (cle > a->cle) {
        a->droite = inserer(a->droite, cle);
    } else {
        return a;
    }
    return equilibrer(a);
}

Accident* rechercher(Accident* a, long long cle) {
    while (a != NULL && a->cle != cle) {
        if (cle < a->cle) {
            a = a->gauche;
        } else {
            a = a->droite;
        }
    }
    return a;
}

Vehicule* creer_vehicule(Ligne ligne) {
    Vehicule* nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        erreur("Memoire insuffisante");
    }
    strcpy(nouveau->identifiant, ligne.id_vehicule);
    nouveau->trajet = ligne.trajet;
    nouveau->personnes = NULL;
    nouveau->suivant = NULL;
    return nouveau;
}

Vehicule* chercher_vehicule(Vehicule* tete, char identifiant[]) {
    while (tete != NULL) {
        if (strcmp(tete->identifiant, identifiant) == 0) {
            return tete;
        }
        tete = tete->suivant;
    }
    return NULL;
}

Vehicule* inserer_vehicule(Vehicule* tete, Ligne ligne) {
    Vehicule* nouveau = creer_vehicule(ligne);
    nouveau->suivant = tete;
    return nouveau;
}

Victime* creer_victime(Ligne ligne) {
    Victime* nouveau = malloc(sizeof(Victime));
    if (nouveau == NULL) {
        erreur("Memoire insuffisante");
    }
    nouveau->age = age_victime(ligne);
    nouveau->genre = ligne.genre;
    nouveau->gravite = ligne.gravite;
    nouveau->type = ligne.type;
    nouveau->suivant = NULL;
    return nouveau;
}

Victime* inserer_victime(Victime* tete, Ligne ligne) {
    Victime* nouveau = creer_victime(ligne);
    nouveau->suivant = tete;
    return nouveau;
}

void ajouter_victime(Accident* a, Ligne ligne) {
    Vehicule* v = chercher_vehicule(a->vehicules, ligne.id_vehicule);

    if (v == NULL) {
        a->vehicules = inserer_vehicule(a->vehicules, ligne);
        v = a->vehicules;
    } else if (v->trajet <= 0 && ligne.trajet > 0) {
        v->trajet = ligne.trajet;
    }

    v->personnes = inserer_victime(v->personnes, ligne);
}

void afficher_victime(Victime* p) {
    if (p->age < 0) {
        printf("Age inconnu\\n");
    } else {
        printf("Age : %d ans\\n", p->age);
    }

    if (p->genre == 1) {
        printf("Homme\\n");
    } else if (p->genre == 2) {
        printf("Femme\\n");
    } else {
        printf("Genre inconnu\\n");
    }

    if (p->type == 1) {
        printf("Conducteur\\n");
    } else if (p->type == 2) {
        printf("Passager\\n");
    } else if (p->type == 3) {
        printf("Pieton\\n");
    } else {
        printf("Type inconnu\\n");
    }

    if (p->gravite == 1) {
        printf("Indemne\\n");
    } else if (p->gravite == 2) {
        printf("Mort\\n");
    } else if (p->gravite == 3) {
        printf("Blesse grave\\n");
    } else if (p->gravite == 4) {
        printf("Blesse leger\\n");
    } else {
        printf("Gravite inconnue\\n");
    }
    printf("\\n");
}

void afficher_vehicule(Vehicule* v) {
    printf("Vehicule : %s\\n", v->identifiant);

    if (v->trajet <= 0) {
        printf("Trajet non renseigne\\n");
    } else if (v->trajet == 1) {
        printf("Domicile-travail\\n");
    } else if (v->trajet == 2) {
        printf("Domicile-ecole\\n");
    } else if (v->trajet == 3) {
        printf("Courses\\n");
    } else if (v->trajet == 4) {
        printf("Deplacement professionnel\\n");
    } else if (v->trajet == 5) {
        printf("Loisirs\\n");
    } else {
        printf("Autre trajet\\n");
    }

    Victime* p = v->personnes;
    while (p != NULL) {
        afficher_victime(p);
        p = p->suivant;
    }
}

void afficher(Accident* a) {
    printf("Accident : %lld\\n", a->cle);
    Vehicule* v = a->vehicules;
    while (v != NULL) {
        afficher_vehicule(v);
        v = v->suivant;
    }
}

void liberer_victimes(Victime* tete) {
    while (tete != NULL) {
        Victime* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer_vehicules(Vehicule* tete) {
    while (tete != NULL) {
        liberer_victimes(tete->personnes);
        Vehicule* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer(Accident* a) {
    if (a == NULL) {
        return;
    }
    liberer(a->gauche);
    liberer(a->droite);
    liberer_vehicules(a->vehicules);
    free(a);
}

void traitement_accident(FILE* fichier) {
    Accident* racine = NULL;
    Ligne ligne;

    while (lire_ligne(fichier, &ligne) == 1) {
        long long cle = cle_accident(ligne.annee, ligne.collision);
        racine = inserer(racine, cle);
        Accident* a = rechercher(racine, cle);
        ajouter_victime(a, ligne);
    }

    int annee;
    int collision;

    while (demander("Annee (0 pour quitter) : ", &annee) == 1 && annee != 0) {
        if (annee < 2005 || annee > 2024) {
            printf("Annee invalide\\n");
            continue;
        }

        if (demander("Identifiant accident : ", &collision) == 0) {
            break;
        }

        if (collision < 0 || collision > 99999999) {
            printf("Identifiant invalide\\n");
            continue;
        }

        long long cle = cle_accident(annee, collision);
        Accident* a = rechercher(racine, cle);

        if (a != NULL) {
            afficher(a);
        } else {
            printf("Accident introuvable\\n");
        }
    }

    liberer(racine);
}
