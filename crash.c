#include "crash.h"
#include "lecture.h"

Accident* creer_accident(long long cle) {

    Accident* nouveau = malloc(sizeof(Accident));
// verif du malloc
    if (nouveau == NULL) {
        erreur("Memoire insuffisante");
    }
//initialisation des valeurs
    nouveau->cle = cle;
    nouveau->hauteur = 1;

    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    nouveau->vehicules = NULL;

    return nouveau;
}

int hauteur(Accident* a) {
//si l'abre est vide
    if (a == NULL) {
        return 0;
    }

    return a->hauteur;
}

void actualiser(Accident* a) {
//recuperer la hauteur des sous arbres
    int g = hauteur(a->gauche);
    int d = hauteur(a->droite);
// prendre la plus grande et ajouter 1
    if (g > d) {
        a->hauteur = g + 1;
    }
    else {
        a->hauteur = d + 1;
    }
}

Accident* rotation_gauche(Accident* a) {

    Accident* b = a->droite;
//modifier liens noeuds
    a->droite = b->gauche;
    b->gauche = a;
//actualiser hauteurs
    actualiser(a);
    actualiser(b);

    return b;
}

Accident* rotation_droite(Accident* a) {

    Accident* b = a->gauche;
//modifier liens noeud
    a->gauche = b->droite;
    b->droite = a;
//actualiser hauteurs
    actualiser(a);
    actualiser(b);

    return b;
}

Accident* double_rotation_gauche(Accident* a) {
//rotation droite fils droit
    a->droite = rotation_droite(a->droite);
//rotation gauche noeud
    return rotation_gauche(a);
}

Accident* double_rotation_droite(Accident* a) {
//rotation gauche fils gauche
    a->gauche = rotation_gauche(a->gauche);
//rotation droite du noeud
    return rotation_droite(a);
}

Accident *equilibrer(Accident *a) {
    actualiser(a);
    //calcul equilibrage
    int e = hauteur(a->droite)-hauteur(a->gauche);
//desequilibre a droite
    if (e > 1) {
        //double rotation ou simple
        if (hauteur(a->droite->gauche) > hauteur(a->droite->droite))
            return double_rotation_gauche(a);

        return rotation_gauche(a);
    }
//desequilibre a gauche
    if (e < -1) {
        //double rotation ou simple
        if (hauteur(a->gauche->droite) > hauteur(a->gauche->gauche))
            return double_rotation_droite(a);

        return rotation_droite(a);
    }

    return a;
}

Accident *inserer(Accident *a, long long cle) {
    //creer noeud si arbre est vide
    if (a == NULL) return creer_accident(cle);
//inserer si clée plus petite
    if (cle < a->cle)
        a->gauche = inserer(a->gauche, cle);
//inserer si clée plus grande
    else if (cle > a->cle)
        a->droite = inserer(a->droite, cle);
//si l'accident existe deja
    else return a;
//reequilibrage
    return equilibrer(a);
}

Accident *rechercher(Accident *a, long long cle) {
    //trouver un accident
    while (a != NULL && a->cle != cle) {
        if (cle < a->cle) a = a->gauche;
        else a = a->droite;
    }

    return a;
}

Vehicule* creer_vehicule(Ligne ligne) {
    Vehicule* nouveau = malloc(sizeof(Vehicule));
//verification du malloc
    if (nouveau == NULL) erreur("Pas assez de memoire");
//copier l'id vehicule
    strcpy(nouveau->identifiant, ligne.id_vehicule);
//initialiser valeurs
    nouveau->trajet = ligne.trajet;
    nouveau->personnes = NULL;
    nouveau->suivant = NULL;

    return nouveau;
}

Vehicule* chercher_vehicule(Vehicule* tete, char identifiant[]) {
    //parcourir vehicules
    while (tete != NULL) {
        //comparer les id
        if (strcmp(tete->identifiant, identifiant) == 0)
            return tete;

        tete = tete->suivant;
    }

    return NULL;
}

Vehicule* inserer_vehicule(Vehicule* tete, Ligne ligne) {
    //creer vehicule
    Vehicule* nouveau = creer_vehicule(ligne);
    //inserer en tete
    nouveau->suivant = tete;

    return nouveau;
}

Victime* creer_victime(Ligne ligne) {
    Victime* nouveau = malloc(sizeof(Victime));
//verif malloc
    if (nouveau == NULL) erreur("manque memoire");
//recuperer les infos de la victime
    nouveau->age = age_victime(ligne);
    nouveau->genre = ligne.genre;
    nouveau->gravite = ligne.gravite;
    nouveau->type = ligne.type;
    nouveau->suivant = NULL;

    return nouveau;
}

Victime* inserer_victime(Victime* tete, Ligne ligne) {
    //creer victime
    Victime* nouveau = creer_victime(ligne);
    //inserer en tete
    nouveau->suivant = tete;

    return nouveau;
}

void ajouter_victime(Accident* a, Ligne ligne) {
    // rechercher vehicule dans l'accident
    Vehicule* v = chercher_vehicule(a->vehicules, ligne.id_vehicule);
//creer vehicule si il existe pas
    if (v == NULL) {
        a->vehicules = inserer_vehicule(a->vehicules, ligne);
        v = a->vehicules;
        //actualiser trajet
    } else if (v->trajet <= 0 && ligne.trajet > 0) {
        v->trajet = ligne.trajet;
    }
//ajouter victime a la liste
    v->personnes = inserer_victime(v->personnes, ligne);
}

void afficher_victime(Victime* p) {
    //afficher l'age
    if (p->age < 0) printf("Age inconnu\n");
    else printf("Age : %d ans\n", p->age);
//afficher le genre
    if (p->genre == 1) printf("Homme\n");
    else if (p->genre == 2) printf("Femme\n");
    else printf("Genre inconnu\n");
//afficher le type
    if (p->type == 1) printf("Conducteur\n");
    else if (p->type == 2) printf("Passager\n");
    else if (p->type == 3) printf("Pieton\n");
    else printf("Type inconnu\n");
// la gravité
    if (p->gravite == 1) printf("Indemne\n");
    else if (p->gravite == 2) printf("Mort\n");
    else if (p->gravite == 3) printf("Blesse grave\n");
    else if (p->gravite == 4) printf("Blesse leger\n");
    else printf("Gravite inconnu\n");

    printf("\n");
}

void afficher_vehicule(Vehicule* v) {
    //afficher id vehicule
    printf("Vehicule : %s\n", v->identifiant);
//afficher type de trajet
    if (v->trajet <= 0) printf("Trajet non renseigne\n");
    else if (v->trajet == 1) printf("Domicile vers travail\n");
    else if (v->trajet == 2) printf("Domicile vers ecole\n");
    else if (v->trajet == 3) printf("Courses\n");
    else if (v->trajet == 4) printf("Deplacement professionnel\n");
    else if (v->trajet == 5) printf("Loisirs\n");
    else printf("Autre \n");

    Victime* p = v->personnes;
//afficher les victimes du vehicule
    while (p != NULL) {
        afficher_victime(p);
        p = p->suivant;
    }
}

void afficher(Accident* a) {
    //afficher clé accident
    printf("Accident : %lld\n", a->cle);

    Vehicule* v = a->vehicules;
//afficher vehicules de l'accident
    while (v != NULL) {
        afficher_vehicule(v);
        v = v->suivant;
    }
}

void liberer_victimes(Victime* tete) {
    while (tete != NULL) {
        //sauvegarder l'adresse de la victime suivante
        Victime* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer_vehicules(Vehicule* tete) {
    while (tete != NULL) {
        //liberer victime d'abord
        liberer_victimes(tete->personnes);
        Vehicule* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer(Accident* a) {
    //si l'abre est vide
    if (a == NULL) return;
//liberer les sous arbres
    liberer(a->gauche);
    liberer(a->droite);
    //liberer vehicules d'abord
    liberer_vehicules(a->vehicules);
    free(a);
}

void traitement_accident(FILE *fichier) {
    //initialiser l'abre
    Accident *racine = NULL, *a;
    Ligne ligne;
//lire fichier construire avl
    while (lire_ligne(fichier, &ligne) == 1) {
        //calcul clé accident
        long long cle = cle_accident(ligne.annee, ligne.collision);
        //insertionde l'accident
        racine = inserer(racine, cle);
        //rechercher l'accident et ajouter victime
        a = rechercher(racine, cle);
        ajouter_victime(a, ligne);
    }

    int annee, collision;
//menu utilisateur
    while (demander("Annee (0 pour quitter) : ", &annee) == 1 && annee != 0) {
        //verification validité de l'année
        if (annee < 2005 || annee > 2024) {
            puts("Annee invalide");
            continue;
        }
//demander l'id de l'accident
        if (demander("Id accident : ", &collision) == 0)
            break;
//verifier que l'id est valide
        if (collision < 0 || collision > 99999999) {
            puts("Id invalide");
            continue;
        }
//rechercher l'accident
        a = rechercher(racine, cle_accident(annee, collision));
//si il existe, afficher accident
        if (a != NULL) afficher(a);
        else puts("l'accident n'existe pas");
    }

    liberer(racine);
}
