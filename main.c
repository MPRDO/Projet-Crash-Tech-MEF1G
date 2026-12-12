#include "lecture.h"
#include "year.h"
#include "age.h"
#include "crash.h"

int main (int argc, char* argv[]) {
    //verifier nombre arguments
    if (argc != 3) {
        printf("Nombre d'arguments incorrect\n");
        return 1;
    }
// on ouvre le fichier
    FILE* fichier = ouvrir(argv[2]);
    //verifier mode choisi
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        traitement_annee(fichier);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        traitement_age(fichier);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        traitement_accident(fichier);
    } else {
        printf("Mode inconnu\n");
        fclose(fichier);
        return 1;
    }
//on ferme le fichier
    fclose(fichier);
    return 0;
}
