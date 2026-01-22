#include <stdio.h>
#include "functions.h"

int main() {
	buch liste[MAX_PUFFER];
	int count = 0;

	show_menu(liste, &count);

	return 0;
}