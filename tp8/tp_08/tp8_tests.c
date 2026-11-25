/*
 * tp8_tests.c – Tests automatiques pour le TP 8.
 *
 * Ne modifiez pas ce fichier.
 *
 * Compile avec tp8.c via :
 *     make test
 */

#include <stdio.h>
#include <math.h>

/* Les fonctions de tp8.c qu'on veut tester. */
double g(double x);
int sign(double x);
int study_function(double epsilon, double low, double high, double *integral);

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

/* Vérifie qu'une valeur double est proche d'une valeur attendue. */
static void verifier_double(const char* nom, double obtenu, double attendu) {
	total++;
	if (fabs(obtenu - attendu) < 0.1) {
		printf("  ok   %s\n", nom);
		reussis++;
	} else {
		printf("  FAIL %s (attendu %.4f, obtenu %.4f)\n",
		 nom, attendu, obtenu);
	}
}

static void test_g(void) {
	verifier_double("g(0) = -27",   g(0.0), -27.0);
	verifier_double("g(2) = 1",     g(2.0), 3*8 + 4 - 27);     /* 24 + 4 - 27 = 1 */
	verifier_double("g(3) = 63",    g(3.0), 3*27 + 9 - 27);    /* 81 + 9 - 27 = 63 */
	verifier_double("g(-1) = -29",  g(-1.0), 3*(-1) + 1 - 27); /* -3 + 1 - 27 = -29 */
}

static void test_sign(void) {
	verifier("sign(5) = 1",      sign(5.0)  == 1);
	verifier("sign(-5) = -1",    sign(-5.0) == -1);
	verifier("sign(0) = 1",      sign(0.0)  == 1);
	verifier("sign(-0.0) = 1",   sign(-0.0) == 1);       /* piège flottant */
	verifier("sign(1e-10) = 1",  sign(1e-10) == 1);
	verifier("sign(-1e-10) = 1", sign(-1e-10) == 1);     /* proche de 0 */
}

static void test_study(void) {
	double integral;

	/* g change de signe une fois dans [-1, 3]. */
	int changes = study_function(0.001, -1.0, 3.0, &integral);
	verifier("1 changement de signe entre -1 et 3", changes == 1);
	verifier_double("intégrale entre -1 et 3", integral, -38.667);

	/* g ne change pas de signe dans [2, 3] (toujours positif). */
	changes = study_function(0.001, 2.0, 3.0, &integral);
	verifier("0 changement de signe entre 2 et 3", changes == 0);

	/* g ne change pas de signe dans [-1, 1] (toujours négatif). */
	changes = study_function(0.001, -1.0, 1.0, &integral);
	verifier("0 changement de signe entre -1 et 1", changes == 0);
}

int main(void) {
	printf("Tests de tp8.c\n\n");

	printf("Fonction g :\n");
	test_g();
	printf("\n");

	printf("Fonction sign :\n");
	test_sign();
	printf("\n");

	printf("Fonction study_function :\n");
	test_study();
	printf("\n");

	printf("%d test(s) réussi(s) sur %d.\n", reussis, total);
	return (reussis == total) ? 0 : 1;
}
