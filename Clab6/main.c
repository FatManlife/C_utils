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

void checkInt(int *c) {
    int f, ch;

    do {
        f = scanf("%d", c);

        if (f == EOF)
            exit(0);

        if (f != 1) {
            printf("Invalid input! Enter an integer.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);
        }

    } while (f != 1);
}

void dynamicMem(struct Farmacie **f, int *n){
    system("clear");

    printf("Intrdou Nr de farmacii: ");
    
    checkInt(n);

    *f = malloc(*n * sizeof **f);

    if (*f == NULL){
        perror("malloc");
        exit(EXIT_FAILURE);
    }
}

void enterElements(struct Farmacie *f, int n) {
    system("clear");

    if (f == NULL || n <= 0) {
        printf("Memory is not allocated!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\nFarmacia nr. %d\n", i + 1);

        printf("Denumire: ");
        checkString(&f[i].denumire);

        printf("Adresa: ");
        checkString(&f[i].adresa);

        printf("Telefonul: ");
        checkString(&f[i].telefonul);

        printf("Ore: ");
        checkInt(&f[i].ore);

        printf("Volum: ");
        checkInt(&f[i].volum);
    }
}

void searchElement(struct Farmacie *f, int n) {
    system("clear");

    if (f == NULL || n <= 0) {
        printf("No elements available!\n");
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
    system("clear");

    if (f == NULL || n <= 0) {
        printf("No elements available!\n");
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
    system("clear");

    if (f == NULL || n <= 0) {
        printf("No elements available!\n");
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
    system("clear");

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
    system("clear");

    if (*f == NULL || *n <= 0) {
        printf("No elements available!\n");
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
    system("clear");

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
    system("clear");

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
    system("clear");

    if (*f == NULL) {
        printf("Memoria nu este alocata!\n");
        return;
    }

    for (int i = 0; i < *n; i++) {
        free((*f)[i].denumire);
        free((*f)[i].adresa);
        free((*f)[i].telefonul);
    }

    free(*f);

    *f = NULL;
    *n = 0;

    printf("Memoria a fost eliberata cu succes!\n");
}

int main(){
    int c,n;
    struct Farmacie *farmacii;

    while(1){
        system("clear");

        printf( "1. Alocarea dinamică a memoriei pentru tabloul de structuri\n"\
                "2. Introducerea elementelor tabloului de la tastatură.\n"\
                "3. Căutarea elementului tabloului\n"\
                "4. Sortarea tabloului\n"\
                "5. Redactarea elementului tabloului\n"\
                "6. Adăugarea unui element nou la sfârşit.\n"\
                "7. Eliminarea elementului indicat din tablou\n"\
                "8. Inserarea unui element nou.\n"\
                "9. Salvarea elementelor tabloului în fişier.\n"\
                "10. Citirea elementelor tabloului din fişier.\n"\
                "11. Extragerea elementelor tabloului la ecran\n"\
                "12. Eliberarea memoriei alocate pentru tablou\n"\
                "0. Ieșire din program\n\n"\
        );

        printf("Alege optiunea: ");

        checkInt(&c);

        switch(c){
            case 0:
                exit(0);
            case 1:
                dynamicMem(&farmacii, &n);
                break;
            case 2:
                enterElements(farmacii, n);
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
                break;
            case 10:
                break;
            case 11:
                displayTable(farmacii, n);
                break;
            case 12:
                freeTable(&farmacii, &n);
                break;
            default:
                printf("\nInput must be a number between 1-12");
        }
    }
}
