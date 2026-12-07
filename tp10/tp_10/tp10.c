#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Fonction contenant trois erreurs classiques.
 * À vous de les corriger !
 *
 * Indices :
 * 1. Regardez ce que ptr_copy modifie réellement.
 * 2. Regardez la taille du tableau alloué pour tab2.
 * 3. N'oubliez pas de libérer la mémoire.
 */
void hunt_bugs(void) {
	printf("--- Partie 1 : pointeurs ---\n");
	int a = 5;

	int * ptr = &a;

	int * ptr_copy = ptr;
	*ptr_copy += 3;

	printf("a = %d\n", a);

	printf("\n--- Partie 2 : mémoire ---\n");
	int * tab1 = malloc(4 * sizeof(int));
	for (int i = 0; i < 4; i++) tab1[i] = 2;

	int * tab2 = malloc(3 * sizeof(int));
	for (int i = 0; i < 3; i++) tab2[i] = 2;

	printf("tab1[3] = %d\n", tab1[3]);
	printf("tab2[3] = %d\n", tab2[2]);
    free(tab1);
    free(tab2);
	printf("\n[fin de hunt_bugs]\n");
}

/*
 * Remplit tab[0..size-1] avec les valeurs 0, 1, 2, ..., size-1.
 */
void fill_sequence(int tab[], int size) {
    for(int i=0; i<size; i++){

        tab[i]=i;
	}
}

/*
 * Affiche le tableau tab[0..size-1].
 */
void print_array(int tab[], int size) {

    for(int i=0; i<size; i++){

        printf("tab[%d]: %d \n",i,tab[i]);
    }
}

/*
 * Mélange le tableau tab[0..size-1] aléatoirement.
 */
void shuffle(int tab[], int size) {

    for(int i=0; i<size; i++){

        int k = rand()%(i+1);

        int tmp = tab[i];
        tab[i]= tab[k];
        tab[k]=tmp;

    }
}

/*
 * Décale le tableau de n cases vers la droite, de façon circulaire.
 */
void rotate_right(int tab[], int size, int n) {
    int last_valeuer= -1;
    for (int i=0; i<n; i++){

        last_valeuer= tab[size-1];
        for(int k=size-1; k>0 ; k--){


            tab[k]= tab[k-1];
            //printf("\nK : %d tab[k] : %d ve tab[k-1]: %d\n ", k, tab[k], tab[k-1] );

        }
        tab[0]= last_valeuer;

    }

}

#ifndef TP_TEST
int main(void) {
	srand(time(NULL));

	printf("=== Exercice 1 ===\n");
	hunt_bugs();

	printf("\n=== Exercice 2 ===\n");
	int size;
	printf("Taille du tableau ? ");
	scanf("%d", &size);

	int * tab = malloc(size * sizeof(int));
	fill_sequence(tab, size);
	printf("Tableau initial : ");
	print_array(tab, size);

	shuffle(tab, size);
	printf("Après mélange : ");
	print_array(tab, size);

	int n;
	printf("Décalage de combien ? ");
	scanf("%d", &n);
	rotate_right(tab, size, n);
	printf("Après rotation de %d : ", n);
	print_array(tab, size);

	free(tab);

	return EXIT_SUCCESS;
}
#endif
