#include "year.h"
#include "lecture.h"
#include "crash.h"

// Calcule les statistiques de 2005 à 2024. Un AVL temporaire mémorise les clés déjà rencontrées afin de ne compter chaque accident qu’une fois, même si plusieurs victimes occupent plusieurs lignes du CSV. Les gravités sont elles comptées ligne par ligne, donc par victime.
void traitement_annee(FILE* fichier) {

    StatAnnee stats[20] = {0};

    Ligne ligne;

    Accident* vus = NULL;

    while (lire_ligne(fichier, &ligne) == 1) {

        int i = ligne.annee - 2005;

        long long cle = cle_accident(
            ligne.annee, ligne.collision
        );

        if (rechercher(vus, cle) == NULL) {

            stats[i].accidents++;

            vus = inserer(vus, cle);
        }

        if (ligne.gravite == 1) {
            stats[i].indemnes++;
        }
        else if (ligne.gravite == 2) {
            stats[i].morts++;
        }
        else if (ligne.gravite == 3) {
            stats[i].blesses_graves++;
        }
        else if (ligne.gravite == 4) {
            stats[i].blesses_legers++;
        }
    }

    liberer(vus);

    int annee;

    while (demander(
        "Annee (0 pour quitter) : ", &annee
    ) == 1 && annee != 0) {

        if (annee >= 2005 && annee <= 2024) {

            int i = annee - 2005;

            printf("Accidents : %d\n",
                stats[i].accidents);

            printf("Indemnes : %d\n",
                stats[i].indemnes);

            printf("Morts : %d\n",
                stats[i].morts);

            printf("Blesses graves : %d\n",
                stats[i].blesses_graves);

            printf("Blesses legers : %d\n",
                stats[i].blesses_legers);
        }
        else {
            printf("Annee incorrecte\n");
        }
    }
}
