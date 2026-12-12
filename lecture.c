#include "lecture.h"
//fonction d'erreur
void erreur(char* message) {
    printf("Erreur : %s\n", message);
    exit(1);
}

FILE* ouvrir(char* nom) {
//ouvrir le fichier
    FILE* fichier = fopen(nom, "r");
    char entete[512];
//fichier impossible a ouvrir
    if (fichier == NULL) {
        erreur("Fichier inaccessible");
    }

    // sauter la premiere ligne du fichier et verif si il est vide
    if (fgets(entete, 512, fichier) == NULL) {
        erreur("Fichier vide");
    }

    return fichier;
}

int lire_ligne(FILE* fichier, Ligne* ligne) {

    char texte[512];
//on verifie si c'est la fin ou erreur
    if (fgets(texte, 512, fichier) == NULL) {

        if (ferror(fichier)) {
            erreur("Lecture impossible");
        }

        return 0;
    }
//recuperer valeurs ligne
    int n = sscanf(texte,
        "%d;%d;%31[^;];%d;%d;%d;%d;%d;%d",
        &ligne->annee,
        &ligne->collision,
        ligne->id_vehicule,
        &ligne->emplacement,
        &ligne->type,
        &ligne->gravite,
        &ligne->genre,
        &ligne->naissance,
        &ligne->trajet
    );
// verifier que ligne bien reucpere et valide
    if (n != 9) {
        erreur("Ligne CSV incorrecte");
    }

    if (ligne->annee < 2005 ||
        ligne->annee > 2024 ||
        ligne->collision < 0 ||
        ligne->collision > 99999999) {

        erreur("Annee ou identifiant incorrect");
    }

    return 1;
}

int age_victime(Ligne ligne) {
// annee naissance coherente
    if (ligne.naissance <= 0 ||
        ligne.naissance > ligne.annee) {

        return -1;
    }
//calcul age
    return ligne.annee - ligne.naissance;
}

long long cle_accident(int annee, int collision) {
//calcul formule id accident
    return annee * 100000000LL + collision;
}
// verification année est entier
int demander(char* message, int* valeur) {

    printf("%s", message);

    if (scanf("%d", valeur) != 1) {
        printf("erreur, année invalide\n");
        return 0;
    }

    return 1;
}
