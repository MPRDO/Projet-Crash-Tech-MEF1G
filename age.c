#include "age.h"
#include "lecture.h"

// Alloue et initialise un maillon correspondant à un âge.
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

// Insère un âge dans la liste en conservant l’ordre croissant. Si cet âge existe déjà, aucun nouveau maillon n’est créé.
Chainon* inserer_age(Chainon* tete, int age) {
    if (tete == NULL || age < tete->age) {
        Chainon* nouveau = creer_age(age);
        nouveau->suivant = tete;
        return nouveau;
    }

    if (age > tete->age) {
        tete->suivant = inserer_age(tete->suivant, age);
    }
    return tete;
}

// Parcourt la liste jusqu’à trouver le maillon portant l’âge demandé. Renvoie NULL si cet âge n’est pas présent.
Chainon* chercher_age(Chainon* tete, int age) {
    while (tete != NULL && tete->age != age) {
        tete = tete->suivant;
    }
    return tete;
}

// Libère successivement tous les maillons de la liste des âges.
void liberer_age(Chainon* tete) {
    while (tete != NULL) {
        Chainon* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

// Met à jour le compteur associé au type d’usager et au genre de la victime à partir des informations de la ligne CSV.
void compter_personne(Chainon* c, Ligne l) {
    if (l.type == 1) {
        if (l.genre == 1) {
            c->conducteurs_hommes++;
        } else if (l.genre == 2) {
            c->conducteurs_femmes++;
        } else {
            c->conducteurs_inconnus++;
        }
    } else if (l.type == 2) {
        if (l.genre == 1) {
            c->passagers_hommes++;
        } else if (l.genre == 2) {
            c->passagers_femmes++;
        } else {
            c->passagers_inconnus++;
        }
    } else if (l.type == 3) {
        if (l.genre == 1) {
            c->pietons_hommes++;
        } else if (l.genre == 2) {
            c->pietons_femmes++;
        } else {
            c->pietons_inconnus++;
        }
    }
}

// Calcule le nombre de personnes de ce maillon en appliquant les filtres. 0 signifie « tous » pour le type ou le genre.
int compter(Chainon* c, int type, int genre) {
    int total = 0;

    if (type == 0 || type == 1) {
        if (genre == 0 || genre == 1) total += c->conducteurs_hommes;
        if (genre == 0 || genre == 2) total += c->conducteurs_femmes;
        if (genre == 0 || genre == 3) total += c->conducteurs_inconnus;
    }

    if (type == 0 || type == 2) {
        if (genre == 0 || genre == 1) total += c->passagers_hommes;
        if (genre == 0 || genre == 2) total += c->passagers_femmes;
        if (genre == 0 || genre == 3) total += c->passagers_inconnus;
    }

    if (type == 0 || type == 3) {
        if (genre == 0 || genre == 1) total += c->pietons_hommes;
        if (genre == 0 || genre == 2) total += c->pietons_femmes;
        if (genre == 0 || genre == 3) total += c->pietons_inconnus;
    }

    return total;
}

// Affiche une barre proportionnelle à l'effectif maximal. Le sens permet de choisir le côté de la pyramide.
void afficher_barre(int nombre, int total, int sens, int maximum) {
    if (total == 0) {
        return;
    }

    float p = 100.0 * nombre / total;
// Calcule le nombre de hashtags sur une largeur maximale de 40.
    int n = (int)(40.0 * nombre / maximum + 0.5);

    if (n > 40) {
        n = 40;
    }

    if (sens == 1) {
        printf("%.2f%% ", p);

        for (int i = 0; i < 40 - n; i++) {
            printf(" ");
        }

        printf("\033[34m");
    } else {
        printf("\033[35m");
    }

    for (int i = 0; i < n; i++) {
        printf("#");
    }

    printf("\033[0m");

    if (sens == 2) {
        for (int i = 0; i < 40 - n; i++) {
            printf(" ");
        }

        printf(" %.2f%%", p);
    }
}

// Lit le CSV pour regrouper les victimes selon leur âge et construire les statistiques associées.
// Ignore les âges invalides et les types d'usagers non pris en compte, puis propose un menu permettant de consulter les résultats avec des filtres par type d'usager et par genre.
// Calcule l'effectif total et recherche l'effectif maximal selon les filtres choisis par l'utilisateur.
void traitement_age(FILE* fichier) {
    Chainon* tete = NULL;
    Ligne ligne;

    while (lire_ligne(fichier, &ligne) == 1) {
        int age = age_victime(ligne);

        if (age >= 0 && ligne.type >= 1 && ligne.type <= 3) {
            tete = inserer_age(tete, age);
            Chainon* c = chercher_age(tete, age);
            compter_personne(c, ligne);
        }
    }

    int mode;
    int type;
    int genre;

    while (demander("1: genres, 2: types, 0: quitter : ", &mode) == 1 && mode != 0) {
        if (mode != 1 && mode != 2) {
            printf("Choix invalide\n");
            continue;
        }

        if (demander("0: tous, 1: conducteur, 2: passager, 3: pieton : ", &type) == 0) {
            break;
        }

        if (demander("0: tous, 1: homme, 2: femme, 3: inconnu : ", &genre) == 0) {
            break;
        }

        if (type < 0 || type > 3 || genre < 0 || genre > 3) {
            printf("Filtre invalide\n");
            continue;
        }

        int total = 0;
        int maximum = 0;
        Chainon* c = tete;
        
        while (c != NULL) {
            total += compter(c, type, genre);

            for (int i = 1; i <= 3; i++) {

                int n = 0;

        if (mode == 1 && (genre == 0 || genre == i)) {
            n = compter(c, type, i);
        }

        if (mode == 2 && (type == 0 || type == i)) {
            n = compter(c, i, genre);
        }

        if (n > maximum) {
            maximum = n;
        }
    }

    c = c->suivant;
}

        if (total == 0) {
            printf("Aucune donnee\n");
            continue;
        }

        if (mode == 1) {
            printf("Hommes                                         | Age | Femmes                                         | Inconnus\n");
        } else {
            printf("Conducteurs                                    | Age | Passagers                                      | Pietons\n");
        }

        c = tete;

        while (c != NULL) {
            if (compter(c, type, genre) > 0) {
                int n1 = 0;
                int n2 = 0;
                int n3 = 0;

                if (mode == 1) {
                    if (genre == 0 || genre == 1) {
                        n1 = compter(c, type, 1);
                    }

                    if (genre == 0 || genre == 2) {
                        n2 = compter(c, type, 2);
                    }

                    if (genre == 0 || genre == 3) {
                        n3 = compter(c, type, 3);
                    }
                } else {
                    if (type == 0 || type == 1) {
                        n1 = compter(c, 1, genre);
                    }

                    if (type == 0 || type == 2) {
                        n2 = compter(c, 2, genre);
                    }

                    if (type == 0 || type == 3) {
                        n3 = compter(c, 3, genre);
                    }
                }
    // Affiche la première catégorie à gauche de l'âge.
                afficher_barre(n1, total, 1, maximum);
    
    

                printf(" | ");

                if (c->age < 10) {
                    printf("  ");
                } else if (c->age < 100) {
                    printf(" ");
                }

                printf("%d | ", c->age);
// Affiche la deuxième catégorie à droite de l'âge.
                afficher_barre(n2, total, 2, maximum);

                printf(" | \033[33m%.2f%%\033[0m\n",
                       100.0 * n3 / total);
            }

            c = c->suivant;
        }
    }

    liberer_age(tete);
} 
