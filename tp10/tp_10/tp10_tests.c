/*
 * tp10_tests.c – Tests automatiques pour le TP 10.
 *
 * Compile avec tp10.c via :
 *     make test
 */

#include <stdio.h>
#include <stdlib.h>

void fill_sequence(int tab[], int size);
void shuffle(int tab[], int size);
void rotate_right(int tab[], int size, int n);

static int total = 0;
static int reussis = 0;

static void verifier(const char* nom, int condition) {
	total++;
	if (condition) {
		printf("  ok   %s\n", nom);
		reussis++;
	} else {
		printf("  FAIL %s\n", nom);
	}
}

static void verifier_tableau(const char* nom, int tab[], int size,
                             const int attendu[]) {
	total++;
	for (int i = 0; i < size; i++) {
		if (tab[i] != attendu[i]) {
			printf("  FAIL %s (indice %d : attendu %d, obtenu %d)\n",
		  nom, i, attendu[i], tab[i]);
			return;
		}
	}
	printf("  ok   %s\n", nom);
	reussis++;
}

static void test_fill(void) {
	int tab[5];
	const int attendu[5] = { 0, 1, 2, 3, 4 };
	fill_sequence(tab, 5);
	verifier_tableau("fill pour size = 5", tab, 5, attendu);

	int tab1[1];
	const int attendu1[1] = { 0 };
	fill_sequence(tab1, 1);
	verifier_tableau("fill pour size = 1", tab1, 1, attendu1);
}

static void test_rotate(void) {
	int tab[5] = { 1, 2, 3, 4, 5 };
	const int attendu[5] = { 4, 5, 1, 2, 3 };
	rotate_right(tab, 5, 2);
	verifier_tableau("rotation de 2", tab, 5, attendu);

	int tab2[5] = { 1, 2, 3, 4, 5 };
	const int attendu2[5] = { 5, 1, 2, 3, 4 };
	rotate_right(tab2, 5, 1);
	verifier_tableau("rotation de 1", tab2, 5, attendu2);

	int tab3[5] = { 1, 2, 3, 4, 5 };
	const int attendu3[5] = { 1, 2, 3, 4, 5 };
	rotate_right(tab3, 5, 5);
	verifier_tableau("rotation de 5 (identité)", tab3, 5, attendu3);

	int tab4[5] = { 1, 2, 3, 4, 5 };
	const int attendu4[5] = { 4, 5, 1, 2, 3 };
	rotate_right(tab4, 5, 7);
	verifier_tableau("rotation de 7 (modulo)", tab4, 5, attendu4);
}

static void test_shuffle(void) {
	int tab[10];
	fill_sequence(tab, 10);
	int identical = 1;
	for (int essai = 0; essai < 5; essai++) {
		shuffle(tab, 10);
		int seen[10] = { 0 };
		for (int i = 0; i < 10; i++) {
			if (tab[i] < 0 || tab[i] >= 10 || seen[tab[i]]) {
				verifier("shuffle préserve les éléments", 0);
				return;
			}
			seen[tab[i]] = 1;
		}
		for (int i = 0; i < 10; i++) {
			if (tab[i] != i) identical = 0;
		}
	}
	verifier("shuffle préserve les éléments", 1);
	verifier("shuffle modifie l'ordre", !identical);
}

int main(void) {
	printf("Tests de tp10.c\n\n");

	printf("Remplissage :\n");
	test_fill();
	printf("\n");

	printf("Rotation :\n");
	test_rotate();
	printf("\n");

	printf("Mélange :\n");
	test_shuffle();
	printf("\n");

	printf("%d test(s) réussi(s) sur %d.\n", reussis, total);
	return (reussis == total) ? 0 : 1;
}
