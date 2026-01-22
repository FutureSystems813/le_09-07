#include <stdio.h>
#include <string.h>
#include "functions.h"

/*
Menü und Interaktion:
Erstellen Sie ein Menüsystem, das dem Benutzer die folgenden Optionen bietet:
     1. Buch hinzufügen
     2. Alle Bücher anzeigen
     3. Buch suchen
     4. Buch aktualisieren
     5. Programm beenden

*/

void show_menu(buch* liste, int* count) {
    int choice;

    while (1) {

        printf("\nHauptmenü:\n");
        printf("1 - Buch hinzufügen\n");
        printf("2 - Alle bücher anzeigen\n");
        printf("3 - Buch suchen\n");
        printf("4 - Buch aktualisieren\n");
        printf("5 - Programm beenden\n");
        printf("Eingabe: ");

        choice = scanf_s_clear_int();

        switch (choice) {
        case 1:
            buch_add(liste, count);
            break;

        case 2:
            buch_show_all(liste, *count);
            break;

        case 3:
            buch_search(liste, *count);
            break;

        case 4:
            buch_update(liste, count);
            break;
        case 5:
            printf("Programm wird geschlossen.\n");
            return;

        default:
            input_error();
            break;
        }
    }
}

void buch_add(buch* liste, int* count) {
    if (*count >= MAX_PUFFER) {
        printf("Liste ist voll!\n");
        return;
    }
    /*debuggen
    if (!liste || !count) {
        printf("Fehler: Ungültige Parameter!\n");
        return;
    }
    */
    

    printf("Bitte geben Sie ein Buch ein: \n");
    printf("Buchtitel: ");
    fgets(liste[*count].titel, sizeof(liste[*count].titel), stdin);
    fgets_clear(liste[*count].titel);

    /*debuggen
    
    printf("DEBUG: *count = %d\n", *count);
    printf("DEBUG: sizeof titel = %zu\n", sizeof(liste[*count].titel));

    */
    printf("Autor: ");
    fgets(liste[*count].autor, sizeof(liste[*count].autor), stdin);
    fgets_clear(liste[*count].autor);

    int menge;
    while (1) {
        printf("Bitte Menge eingeben: ");
        menge = scanf_s_clear_int();
        if (menge < 0) {
            continue;
        }
        break;
    }
    liste[*count].menge = menge;

    double preis;
    while (1) {
        printf("Bitte Preis pro Buch eingeben ('.' für Centbeträge verwenden!): ");
        preis = scanf_s_clear_double();
        if (preis < 0) {
            continue;
        }
        break;
    }
    liste[*count].preis = preis;


    printf("titel: %s,autor: %s, menge: %d, preis: %.2lf\n",
        liste[*count].titel,
        liste[*count].autor,
        liste[*count].menge,
        liste[*count].preis);

    (*count)++;
}

void buch_search(buch* liste, int count) {
    char book_to_search[MAX_TITEL];

        printf("Suche:\nGeben Sie einen Titel ein: ");
       
        fgets(book_to_search, sizeof(book_to_search), stdin);
        fgets_clear(book_to_search);

        int j = NOT_FOUND;
        for (int i = 0; i < count && j == NOT_FOUND; i++){
            if (strcmp(book_to_search, liste[i].titel) == 0){
                j = i;
                printf("Ihr Buch %s wurde gefunden. Stelle: %d\n", liste[i].titel, i+1);
                break;
            }
        }
        if (j == NOT_FOUND) {
            printf("Kein Buch mit diesem Titel gefunden.\n");
        }
}

void buch_show_all(buch* liste, int count) {
    if (count == 0) {
        printf("Liste ist leer!\n");
        return;
    }
    printf("\n\nAlle Bücher anzeigen: \n");
    for (int i = 0; i < count; i++) {
        printf("Titel: %s | Autor: %s | Menge: %d | Preis: %.2lf\n",
            liste[i].titel,
            liste[i].autor,
            liste[i].menge,
            liste[i].preis);
    }
}

void buch_update(buch* liste, int* count) {
    char book_to_update[MAX_TITEL];

    printf("Welches Buch wollen Sie updaten?\nEingabe: ");
    fgets(book_to_update, MAX_TITEL, stdin);
    fgets_clear(book_to_update);

    int index = buch_search_index(liste, *count, book_to_update);
    if (index == NOT_FOUND) {
        printf("Kein Buch gefunden\n");
        return;
    }

    int choice_update;
    printf("Was wollen Sie updaten?\n");
    printf("Titel [1], Autor [2], Menge [3], Preis [4]\n");
    printf("Eingabe: ");
    choice_update = scanf_s_clear_int();

    switch (choice_update) {
    case 1:
        printf("Neuer Titel: ");
        fgets(liste[index].titel, MAX_TITEL, stdin);
        fgets_clear(liste[index].titel);
        break;

    case 2:
        printf("Neuer Autor: ");
        fgets(liste[index].autor, MAX_AUTOR, stdin);
        fgets_clear(liste[index].autor);
        break;

    case 3:
        printf("Neue Menge: ");
        liste[index].menge = scanf_s_clear_int();
        break;

    case 4:
        printf("Neuer Preis: ");
        liste[index].preis = scanf_s_clear_double();
        break;

    default:
        printf("Ungültige Auswahl\n");
        return;
    }

    printf("Buch wurde aktualisiert:\n");
    printf("Titel: %s | Autor: %s | Menge: %d | Preis: %.2lf\n",
        liste[index].titel,
        liste[index].autor,
        liste[index].menge,
        liste[index].preis);
}

int buch_search_index(buch* liste, int count, const char* titel) {
    for (int i = 0; i < count; i++) {
        if (strcmp(liste[i].titel, titel) == 0) {
            return i;
        }
    }
    return NOT_FOUND;
}

void input_error() {
    printf("Ungültige Eingabe!\n");
    return;
}

int scanf_s_clear_int() {
    int i;
    int c;

    while (1) {
        if (scanf_s("%d", &i) != 1) {
            input_error();
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        while ((c = getchar()) != '\n' && c != EOF);
        return i;
    }
}

double scanf_s_clear_double() {
    double d;
    int c;
    while (1) {
        if (scanf_s("%lf", &d) != 1) {
            input_error();
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF);
        return d;
    }
}

void fgets_clear(char* str) {
    if (!str) return;
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}