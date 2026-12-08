#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Farmacie {
    char* denumire;
    char* adresa;
    char* telefonul;
    int ore;
    int volum;
};

void checkString(char **s) {
    char temp[256];
    int f, ch;

    do {
        f = scanf(" %255[^\n]", temp);

        if (f == EOF)
            exit(EXIT_FAILURE);

        while ((ch = getchar()) != '\n' && ch != EOF);

        if (f != 1)
            printf("Invalid input! Try again: ");

    } while (f != 1);

    *s = malloc(strlen(temp) + 1);

    if (*s == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    strcpy(*s, temp);
}

static int parseInt(const char *input, int *number) {
    char *end;
    errno = 0;
    long value = strtol(input, &end, 10);

    if (end == input || errno != 0 || value < INT_MIN || value > INT_MAX)
        return 0;

    while (isspace((unsigned char)*end))
        end++;
    if (*end != '\0')
        return 0;

    *number = (int)value;
    return 1;
}

void checkInt(int *c) {
    char input[256];

    while (fgets(input, sizeof input, stdin) != NULL) {
        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                continue;
        } else if (parseInt(input, c)) {
            return;
        }

        printf("Introduceti un numar intreg: ");
    }

    exit(feof(stdin) ? EXIT_SUCCESS : EXIT_FAILURE);
}

void freeTable(struct Farmacie **f, int *n);

int dynamicMem(struct Farmacie **f, int *n) {
    int count;

    printf("Numarul de farmacii: ");
    checkInt(&count);

    if (count <= 0 || (uintmax_t)count > SIZE_MAX / sizeof **f) {
        puts("Numarul de farmacii trebuie sa fie pozitiv si sa incapa in memorie.");
        return 0;
    }

    struct Farmacie *table = calloc((size_t)count, sizeof *table);
    if (table == NULL) {
        perror("calloc");
        return 0;
    }

    if (*f != NULL)
        freeTable(f, n);

    *f = table;
    *n = count;
    puts("Memorie alocata. Alegeti 2 pentru a introduce datele.");
    return 1;
}

void enterElements(struct Farmacie *f, int n) {
    if (f == NULL || n <= 0) {
        printf("Memoria nu este alocata!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\nFarmacia nr. %d\n", i + 1);

        printf("Denumire: ");
        free(f[i].denumire);
        checkString(&f[i].denumire);

        printf("Adresa: ");
        free(f[i].adresa);
        checkString(&f[i].adresa);

        printf("Telefonul: ");
        free(f[i].telefonul);
        checkString(&f[i].telefonul);

        printf("Ore: ");
        checkInt(&f[i].ore);

        printf("Volum: ");
        checkInt(&f[i].volum);
    }
}

void searchElement(struct Farmacie *f, int n) {
    if (f == NULL || n <= 0) {
        printf("Nu exista farmacii in tabel.\n");
        return;
    }

    int c, value, match, found = 0;
    char *name = NULL;

    printf("Cautare dupa:\n");
    printf("1. Denumire\n");
    printf("2. Adresa\n");
    printf("3. Telefonul\n");
    printf("4. Ore\n");
    printf("5. Volum\n");

    do {
        printf("Alege campul: ");
        checkInt(&c);

        if (c < 1 || c > 5)
            printf("Optiune invalida!\n");

    } while (c < 1 || c > 5);

    printf("Introdu valoarea cautata: ");

    if (c <= 3)
        checkString(&name);
    else
        checkInt(&value);

    for (int i = 0; i < n; i++) {
        match = 0;

        switch (c) {
            case 1:
                match = strcmp(f[i].denumire, name) == 0;
                break;

            case 2:
                match = strcmp(f[i].adresa, name) == 0;
                break;

            case 3:
                match = strcmp(f[i].telefonul, name) == 0;
                break;

            case 4:
                match = f[i].ore == value;
                break;

            case 5:
                match = f[i].volum == value;
                break;
        }

        if (match) {
            printf("\nFarmacia nr. %d\n", i + 1);
            printf("Denumire: %s\n", f[i].denumire);
            printf("Adresa: %s\n", f[i].adresa);
            printf("Telefonul: %s\n", f[i].telefonul);
            printf("Ore: %d\n", f[i].ore);
            printf("Volum: %d\n", f[i].volum);

            found = 1;
        }
    }

    if (!found)
        printf("Farmacia nu a fost gasita!\n");

    free(name);
}

void sortTable(struct Farmacie *f, int n) {
    if (f == NULL || n <= 0) {
        printf("Nu exista farmacii in tabel.\n");
        return;
    }

    int c, swap;
    struct Farmacie temp;

    printf("Sortare dupa:\n");
    printf("1. Denumire\n");
    printf("2. Adresa\n");
    printf("3. Telefonul\n");
    printf("4. Ore\n");
    printf("5. Volum\n");

    do {
        printf("Alege campul: ");
        checkInt(&c);

        if (c < 1 || c > 5)
            printf("Optiune invalida!\n");

    } while (c < 1 || c > 5);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            swap = 0;

            switch (c) {
                case 1:
                    swap = strcmp(f[j].denumire,
                                  f[j+1].denumire) > 0;
                    break;

                case 2:
                    swap = strcmp(f[j].adresa,
                                  f[j+1].adresa) > 0;
                    break;

                case 3:
                    swap = strcmp(f[j].telefonul,
                                  f[j+1].telefonul) > 0;
                    break;

                case 4:
                    swap = f[j].ore > f[j+1].ore;
                    break;

                case 5:
                    swap = f[j].volum > f[j+1].volum;
                    break;
            }

            if (swap) {
                temp = f[j];
                f[j] = f[j+1];
                f[j+1] = temp;
            }
        }
    }

    printf("Tabelul a fost sortat cu succes!\n");
}

void redact(struct Farmacie *f, int n) {
    if (f == NULL || n <= 0) {
        printf("Nu exista farmacii in tabel.\n");
        return;
    }

    int index, c;

    for (int i = 0; i < n; i++) {
        printf("%d. %s\n", i + 1, f[i].denumire);
    }

    printf("Selectati farmacia: ");

    do {
        checkInt(&index);

        if (index < 1 || index > n)
            printf("Index invalid!\n");

    } while (index < 1 || index > n);

    index--;

    while (1) {
        printf("\nFarmacia: %s\n", f[index].denumire);

        printf("1. Modifica denumirea\n");
        printf("2. Modifica adresa\n");
        printf("3. Modifica telefonul\n");
        printf("4. Modifica orele\n");
        printf("5. Modifica volumul\n");
        printf("0. Revenire la meniul principal\n");
        printf("Alege optiunea: ");

        checkInt(&c);

        switch (c) {
            case 1:
                printf("Denumirea noua: ");
                free(f[index].denumire);
                checkString(&f[index].denumire);
                break;

            case 2:
                printf("Adresa noua: ");
                free(f[index].adresa);
                checkString(&f[index].adresa);
                break;

            case 3:
                printf("Telefonul nou: ");
                free(f[index].telefonul);
                checkString(&f[index].telefonul);
                break;

            case 4:
                printf("Orele noi: ");
                checkInt(&f[index].ore);
                break;

            case 5:
                printf("Volumul nou: ");
                checkInt(&f[index].volum);
                break;

            case 0:
                return;

            default:
                printf("Optiune invalida!\n");
                continue;
        }

        printf("Elementul a fost modificat cu succes!\n");
    }
}

void addNewElementEnd(struct Farmacie **f, int *n) {
    if (*n == INT_MAX || (uintmax_t)*n >= SIZE_MAX / sizeof **f) {
        puts("Tabelul a atins dimensiunea maxima.");
        return;
    }

    struct Farmacie *temp;

    temp = realloc(*f, (*n + 1) * sizeof(struct Farmacie));

    if (temp == NULL) {
        perror("realloc");
        return;
    }

    *f = temp;

    printf("Denumire: ");
    checkString(&(*f)[*n].denumire);

    printf("Adresa: ");
    checkString(&(*f)[*n].adresa);

    printf("Telefonul: ");
    checkString(&(*f)[*n].telefonul);

    printf("Ore: ");
    checkInt(&(*f)[*n].ore);

    printf("Volum: ");
    checkInt(&(*f)[*n].volum);

    (*n)++;

    printf("Elementul a fost adaugat cu succes!\n");
}

void removeElement(struct Farmacie **f, int *n) {
    if (*f == NULL || *n <= 0) {
        printf("Nu exista farmacii in tabel.\n");
        return;
    }

    int index;

    for (int i = 0; i < *n; i++) {
        printf("%d. %s\n", i + 1, (*f)[i].denumire);
    }

    printf("Selectati farmacia pentru stergere: ");

    do {
        checkInt(&index);

        if (index < 1 || index > *n)
            printf("Index invalid!\n");

    } while (index < 1 || index > *n);

    index--;

    free((*f)[index].denumire);
    free((*f)[index].adresa);
    free((*f)[index].telefonul);

    for (int i = index; i < *n - 1; i++) {
        (*f)[i] = (*f)[i + 1];
    }

    (*n)--;

    if (*n == 0) {
        free(*f);
        *f = NULL;
    } else {
        struct Farmacie *temp;

        temp = realloc(*f, *n * sizeof **f);

        if (temp != NULL)
            *f = temp;
        else
            perror("realloc");
    }

    printf("Elementul a fost sters cu succes!\n");
}

void insertElement(struct Farmacie **f, int *n) {
    if (*n == INT_MAX || (uintmax_t)*n >= SIZE_MAX / sizeof **f) {
        puts("Tabelul a atins dimensiunea maxima.");
        return;
    }

    int index;
    struct Farmacie *temp;

    for (int i = 0; i < *n; i++) {
        printf("%d. %s\n", i + 1, (*f)[i].denumire);
    }

    printf("%d. Inserare la sfarsit\n", *n + 1);

    do {
        printf("Introduceti pozitia: ");
        checkInt(&index);

        if (index < 1 || index > *n + 1)
            printf("Pozitie invalida!\n");

    } while (index < 1 || index > *n + 1);

    index--;

    temp = realloc(*f, (*n + 1) * sizeof **f);

    if (temp == NULL) {
        perror("realloc");
        return;
    }

    *f = temp;

    for (int i = *n; i > index; i--) {
        (*f)[i] = (*f)[i - 1];
    }

    printf("Denumire: ");
    checkString(&(*f)[index].denumire);

    printf("Adresa: ");
    checkString(&(*f)[index].adresa);

    printf("Telefonul: ");
    checkString(&(*f)[index].telefonul);

    printf("Ore: ");
    checkInt(&(*f)[index].ore);

    printf("Volum: ");
    checkInt(&(*f)[index].volum);

    (*n)++;

    printf("Elementul a fost inserat cu succes!\n");
}

void displayTable(struct Farmacie *f, int n) {
    if (f == NULL || n <= 0) {
        printf("Tabloul este gol!\n");
        return;
    }

    printf("%-5s %-20s %-30s %-15s %-10s %-10s\n",
           "Nr.", "Denumire", "Adresa", "Telefonul", "Ore", "Volum");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-30s %-15s %-10d %-10d\n",
               i + 1,
               f[i].denumire,
               f[i].adresa,
               f[i].telefonul,
               f[i].ore,
               f[i].volum);
    }
}

static void destroyTable(struct Farmacie *table, int count) {
    for (int i = 0; i < count; i++) {
        free(table[i].denumire);
        free(table[i].adresa);
        free(table[i].telefonul);
    }
    free(table);
}

void freeTable(struct Farmacie **f, int *n) {
    if (*f == NULL) {
        puts("Memoria nu este alocata!");
        return;
    }

    destroyTable(*f, *n);
    *f = NULL;
    *n = 0;
    puts("Memoria a fost eliberata cu succes!");
}

static FILE *openTableFile(const char *mode) {
    char *path;
    printf("Calea fisierului: ");
    checkString(&path);

    FILE *file = fopen(path, mode);
    if (file == NULL)
        perror(path);
    free(path);
    return file;
}

static void saveTable(const struct Farmacie *table, int count) {
    FILE *file = openTableFile("wb");
    if (file == NULL)
        return;

    // Format: record count, followed by five lines per pharmacy.
    int ok = fprintf(file, "%d\n", count) >= 0;
    for (int i = 0; ok && i < count; i++) {
        ok = fprintf(file, "%s\n%s\n%s\n%d\n%d\n",
                     table[i].denumire, table[i].adresa, table[i].telefonul,
                     table[i].ore, table[i].volum) >= 0;
    }
    if (fclose(file) != 0)
        ok = 0;

    puts(ok ? "Tabelul a fost salvat." : "Eroare la scrierea fisierului.");
}

static int readFileLine(FILE *file, char line[257]) {
    if (fgets(line, 257, file) == NULL)
        return 0;
    char *newline = strchr(line, '\n');
    if (newline == NULL)
        return 0;
    *newline = '\0';
    return 1;
}

static char *readFileString(FILE *file) {
    char line[257];
    if (!readFileLine(file, line) || line[0] == '\0')
        return NULL;

    char *value = malloc(strlen(line) + 1);
    if (value != NULL)
        strcpy(value, line);
    return value;
}

static int readPharmacy(FILE *file, struct Farmacie *pharmacy) {
    char line[257];
    return (pharmacy->denumire = readFileString(file)) != NULL &&
           (pharmacy->adresa = readFileString(file)) != NULL &&
           (pharmacy->telefonul = readFileString(file)) != NULL &&
           readFileLine(file, line) && parseInt(line, &pharmacy->ore) &&
           readFileLine(file, line) && parseInt(line, &pharmacy->volum);
}

static int loadTable(struct Farmacie **table, int *count) {
    FILE *file = openTableFile("rb");
    if (file == NULL)
        return 0;

    char line[257];
    int size;
    if (!readFileLine(file, line) || !parseInt(line, &size) || size < 0 ||
        (uintmax_t)size > SIZE_MAX / sizeof **table) {
        fclose(file);
        puts("Numar invalid de farmacii in fisier.");
        return 0;
    }

    struct Farmacie *loaded = size > 0 ? calloc((size_t)size, sizeof *loaded) : NULL;
    if (size > 0 && loaded == NULL) {
        perror("calloc");
        fclose(file);
        return 0;
    }

    int read = 0;
    while (read < size) {
        if (!readPharmacy(file, &loaded[read]))
            break;
        read++;
    }
    int ok = read == size && fgetc(file) == EOF && !ferror(file);
    fclose(file);

    if (!ok) {
        destroyTable(loaded, read < size ? read + 1 : read);
        puts("Fisier invalid, incomplet sau imposibil de citit.");
        return 0;
    }

    destroyTable(*table, *count);
    *table = loaded;
    *count = size;
    printf("Farmacii incarcate: %d\n", size);
    return 1;
}

int main(void) {
    int c;
    int n = 0;
    int needsInput = 0;
    struct Farmacie *farmacii = NULL;

    while (1) {
        puts("\n=== Registrul farmaciilor ===");
        if (needsInput)
            printf("Locuri alocate: %d (introduceti datele cu optiunea 2)\n", n);
        else
            printf("Farmacii inregistrate: %d\n", n);

        puts("\n 1. Aloca memorie pentru un tabel nou"
             "\n 2. Introdu datele farmaciilor"
             "\n 3. Cauta farmacii"
             "\n 4. Sorteaza tabelul"
             "\n 5. Editeaza o farmacie"
             "\n 6. Adauga o farmacie la sfarsit"
             "\n 7. Sterge o farmacie"
             "\n 8. Insereaza o farmacie la o pozitie"
             "\n 9. Salveaza in fisier"
             "\n10. Citeste din fisier"
             "\n11. Afiseaza tabelul"
             "\n12. Elibereaza memoria"
             "\n 0. Iesire");

        printf("\nAlege optiunea: ");
        checkInt(&c);

        if (needsInput && ((c >= 3 && c <= 9) || c == 11)) {
            puts("Introduceti mai intai datele cu optiunea 2.");
            continue;
        }

        switch (c) {
            case 0:
                if (farmacii != NULL)
                    freeTable(&farmacii, &n);
                return EXIT_SUCCESS;
            case 1:
                if (dynamicMem(&farmacii, &n))
                    needsInput = 1;
                break;
            case 2:
                enterElements(farmacii, n);
                needsInput = 0;
                break;
            case 3:
                searchElement(farmacii, n);
                break;
            case 4:
                sortTable(farmacii, n);
                break;
            case 5:
                redact(farmacii, n);
                break;
            case 6:
                addNewElementEnd(&farmacii, &n);
                break;
            case 7:
                removeElement(&farmacii, &n);
                break;
            case 8:
                insertElement(&farmacii, &n);
                break;
            case 9:
                saveTable(farmacii, n);
                break;
            case 10:
                if (loadTable(&farmacii, &n))
                    needsInput = 0;
                break;
            case 11:
                displayTable(farmacii, n);
                break;
            case 12:
                freeTable(&farmacii, &n);
                needsInput = 0;
                break;
            default:
                puts("Alegeti o optiune intre 0 si 12.");
        }
    }
}
