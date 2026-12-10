#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define len_s 100

struct Farmacie {
    char denumire[len_s];
    char adresa[len_s];
    char telefonul[len_s];
    int ore;
    int volum;
};

void checkString(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL)
        exit(feof(stdin) ? EXIT_SUCCESS : EXIT_FAILURE);

    char *newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            continue;
    }

    size_t used = strlen(buffer);
    memset(buffer + used, 0, size - used);
}

int parseInt(const char *input, int *number) {
    char *end;
    errno = 0;
    long value = strtol(input, &end, 10);
    if (end == input || errno == ERANGE || value < INT_MIN || value > INT_MAX)
        return 0;

    while (isspace((unsigned char)*end))
        end++;
    if (*end != '\0')
        return 0;

    *number = (int)value;
    return 1;
}

void checkInt(int *number) {
    char input[len_s];

    while (1) {
        checkString(input, sizeof input);
        if (parseInt(input, number))
            return;
        printf("Introduceti un numar intreg: ");
    }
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
        checkString(f[i].denumire, sizeof f[i].denumire);

        printf("Adresa: ");
        checkString(f[i].adresa, sizeof f[i].adresa);

        printf("Telefonul: ");
        checkString(f[i].telefonul, sizeof f[i].telefonul);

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
    char name[len_s];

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
        checkString(name, sizeof name);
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
                checkString(f[index].denumire, sizeof f[index].denumire);
                break;

            case 2:
                printf("Adresa noua: ");
                checkString(f[index].adresa, sizeof f[index].adresa);
                break;

            case 3:
                printf("Telefonul nou: ");
                checkString(f[index].telefonul, sizeof f[index].telefonul);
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
    checkString((*f)[*n].denumire, sizeof (*f)[*n].denumire);

    printf("Adresa: ");
    checkString((*f)[*n].adresa, sizeof (*f)[*n].adresa);

    printf("Telefonul: ");
    checkString((*f)[*n].telefonul, sizeof (*f)[*n].telefonul);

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
    int last = *n + 1;

    for (int i = 0; i < *n; i++) {
        printf("%d. Inserare inainte de %s\n", i + 1, (*f)[i].denumire);
    }

    printf("%d. Inserare la sfarsit\n", last);

    do {
        printf("Introduceti pozitia (1-%d): ", last);
        checkInt(&index);

        if (index < 1 || index > last)
            printf("Pozitie invalida!\n");

    } while (index < 1 || index > last);

    index--;

    struct Farmacie *temp = realloc(*f, last * sizeof **f);

    if (temp == NULL) {
        perror("realloc");
        return;
    }

    *f = temp;

    for (int i = *n; i > index; i--) {
        (*f)[i] = (*f)[i - 1];
    }

    printf("Denumire: ");
    checkString((*f)[index].denumire, sizeof (*f)[index].denumire);

    printf("Adresa: ");
    checkString((*f)[index].adresa, sizeof (*f)[index].adresa);

    printf("Telefonul: ");
    checkString((*f)[index].telefonul, sizeof (*f)[index].telefonul);

    printf("Ore: ");
    checkInt(&(*f)[index].ore);

    printf("Volum: ");
    checkInt(&(*f)[index].volum);

    (*n)++;

    printf("Farmacia a fost inserata la pozitia %d.\n", index + 1);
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

void freeTable(struct Farmacie **f, int *n) {
    if (*f == NULL) {
        puts("Memoria nu este alocata!");
        return;
    }

    free(*f);
    *f = NULL;
    *n = 0;
    puts("Memoria a fost eliberata cu succes!");
}

void saveTable(const struct Farmacie *table, int count) {
    char path[256];
    printf("Calea fisierului: ");
    checkString(path, sizeof path);

    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        perror(path);
        return;
    }

    int ok = fputc(0, file) != EOF &&
             fwrite(&count, sizeof count, 1, file) == 1 &&
             (count == 0 || fwrite(table, sizeof *table, count, file) == (size_t)count);
    if (fclose(file) != 0)
        ok = 0;

    puts(ok ? "Tabelul a fost salvat." : "Eroare la scrierea fisierului.");
}

int loadTable(struct Farmacie **table, int *count) {
    char path[256];
    printf("Calea fisierului: ");
    checkString(path, sizeof path);

    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        perror(path);
        return 0;
    }

    int size;
    if (fgetc(file) != 0 || fread(&size, sizeof size, 1, file) != 1 || size < 0 ||
        (uintmax_t)size > SIZE_MAX / sizeof **table) {
        fclose(file);
        puts("Antet invalid in fisierul binar.");
        return 0;
    }

    struct Farmacie *loaded = size > 0 ? malloc((size_t)size * sizeof *loaded) : NULL;
    if (size > 0 && loaded == NULL) {
        perror("malloc");
        fclose(file);
        return 0;
    }

    int ok = size == 0 || fread(loaded, sizeof *loaded, size, file) == (size_t)size;
    fclose(file);

    if (!ok) {
        free(loaded);
        puts("Fisier invalid, incomplet sau imposibil de citit.");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        loaded[i].denumire[len_s - 1] = '\0';
        loaded[i].adresa[len_s - 1] = '\0';
        loaded[i].telefonul[len_s - 1] = '\0';
    }

    free(*table);
    *table = loaded;
    *count = size;
    printf("Farmacii incarcate: %d\n", size);
    return 1;
}

void clearScreen(void) {
    printf("\033[2J\033[H");
}

int main(void) {
    int c;
    int n = 0;
    int needsInput = 0;
    struct Farmacie *farmacii = NULL;

    while (1) {
        clearScreen();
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
             "\n 9. Salveaza in fisier binar"
             "\n10. Citeste din fisier binar"
             "\n11. Afiseaza tabelul"
             "\n12. Elibereaza memoria"
             "\n 0. Iesire");

        printf("\nAlege optiunea: ");
        checkInt(&c);
        clearScreen();

        if (needsInput && ((c >= 3 && c <= 9) || c == 11)) {
            puts("Introduceti mai intai datele cu optiunea 2.");
        } else switch (c) {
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

        char pause[2];
        printf("\nApasati Enter pentru a reveni la meniu...");
        checkString(pause, sizeof pause);
    }
}
