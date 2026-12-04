#include <stdio.h>
#include <stdlib.h>
#include "csv.h"

FILE *openCsv(const char *name) {
    char line[256];
    FILE *f = fopen(name, "r");

    if (f == NULL) {
        printf("Error: cannot open the file\n");
        exit(1);
    }
    /* saute la première ligne */
    if (fgets(line, sizeof line, f) == NULL) {
        printf("Error: the file is empty\n");
        fclose(f);
        exit(1);
    }
    return f;
}

int readCsvRow(FILE *f, CsvRow *row) {
    char line[256];

    /* Lit jusqu'à ce qu'il trouev une ligne non pleine */
    do {
        if (fgets(line, sizeof line, f) == NULL) {
            return 0;                       /* fin du fichier */
        }
    } while (line[0] == '\n' || line[0] == '\r');

    /* sscanf lit les 9 colonnes et retourne le nombre de colonne qui ont été lu.
       %29: pour ne pas lire le /0 qui est après) */
    if (sscanf(line, "%d;%d;%29[^;];%d;%d;%d;%d;%d;%d",
               &row->year, &row->collision_id, row->vehicle_id, &row->location,
               &row->user_type, &row->severity, &row->gender, &row->birth_year,
               &row->purpose) != 9) {
        printf("Error: invalid file format\n");
        fclose(f);
        exit(1);
    }
    return 1;
}
