#include "lecture.h"

void erreur(char* message) {
    printf("Erreur : %s\n", message);
    exit(1);
}

FILE* ouvrir(char* nom) {

    FILE* fichier = fopen(nom, "r");
    char entete[512];

    if (fichier == NULL) {
        erreur("Fichier inaccessible");
    }

    // Passer la premiere ligne du CSV
    if (fgets(entete, 512, fichier) == NULL) {
        erreur("Fichier vide");
    }

    return fichier;
}

int lire_ligne(FILE* fichier, Ligne* ligne) {

    char texte[512];

    if (fgets(texte, 512, fichier) == NULL) {

        if (ferror(fichier)) {
            erreur("Lecture impossible");
        }

        return 0;
    }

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

    if (ligne.naissance <= 0 ||
        ligne.naissance > ligne.annee) {

        return -1;
    }

    return ligne.annee - ligne.naissance;
}

long long cle_accident(int annee, int collision) {

    return annee * 100000000LL + collision;
}

int demander(char* message, int* valeur) {

    printf("%s", message);

    if (scanf("%d", valeur) != 1) {
        printf("erreur, année invalide\n");
        return 0;
    }

    return 1;
}
