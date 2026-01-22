#ifndef FUNCTIONS_H
#define FUNCTIONS_H

//const int max_puffer = 100; funktioniert in C NICHT ALS KONSTANTE
#define MAX_PUFFER 100 //int
#define MAX_TITEL 100 //int
#define MAX_AUTOR 100 //int
#define NOT_FOUND -1


typedef struct _buch_ {
	char titel[MAX_TITEL];
	char autor[MAX_AUTOR];
	double preis;
	int menge;

}buch;


void show_menu(buch* liste, int* count);

void buch_add(buch* liste, int* count);

void buch_search(buch* liste, int count);

void buch_show_all(buch* liste, int count);

void buch_update(buch* liste, int* count);

int buch_search_index(buch* liste, int count, const char* titel);

void input_error();

int scanf_s_clear_int();

double scanf_s_clear_double();

void fgets_clear(char* str);

#endif // !FUNCTIONS_H

