---
subtitle: Sudoku automatique
---

# Buts

* Utilisation de tableaux à deux dimensions
* Modularisation du code
* Récursivité
* Algorithmes de recherche avec backtracking
* *Bonus* : gestion des pauses dans l’execution d’un code

# Énoncé

Le but de ce travail est d'implémenter un programme permettant de résoudre automatiquement des grilles de Sudoku en C.

Le Sudoku est un jeu de logique composé d'une grille carrée de 9 lignes et 9 colonnes, divisée en neuf sous-grilles de 3 lignes et 3 colonnes.

L'objectif est de compléter la grille en respectant les règles suivantes :

* chaque ligne contient exactement une fois les chiffres de 1 à 9 ;
* chaque colonne contient exactement une fois les chiffres de 1 à 9 ;
* chaque sous-grille 3×3 contient exactement une fois les chiffres de 1 à 9.

Les cases vides sont représentées par la valeur 0 ou le caractère espace.

Par exemple, la grille suivante :

```bash
5 3   |   7   |
6     | 1 9 5 |
  9 8 |       |   6
------+-------+------
8     |   6   |     3
4     | 8   3 |     1
7     |   2   |     6
------+-------+------
  6   |       | 2 8
      | 4 1 9 |     5
      |   8   |   7 9
```

possède une solution unique.

# Principe de résolution

Votre programme devra utiliser un algorithme de backtracking.

L'idée générale est la suivante :

* rechercher une case vide ;✅️
* essayer successivement les chiffres de 1 à 9 ;
* vérifier si le chiffre placé respecte les règles du Sudoku ;
* si c'est le cas, poursuivre récursivement la résolution ;
* si une impasse est rencontrée, annuler le placement effectué et essayer la valeur suivante ;
* lorsqu'il n'y a plus de case vide, la grille est résolue.

La fonction principale de résolution devra donc être récursive.

# Utilisation

Votre programme se lance depuis la ligne de commande selon la syntaxe suivante :

```bash
$ ./main
```

Le programme :

* affiche la grille initiale ;
* tente de la résoudre ;
* affiche la solution ;

En cas d'absence de solution, un message d'erreur devra être affiché.

# Structure de fichiers

## La grille

La grille du Sudoku sera représentée par un tableau à deux dimensions de taille fixe et elle est directement initialisée :

```C
#define SIZE 9

int board[SIZE][SIZE] = {
	{0, 0, 0, 0, 3, 0, 0, 0, 5},
	{0, 9, 0, 0, 6, 0, 0, 1, 0},
	{0, 0, 0, 0, 0, 0, 9, 0, 6},
	{0, 0, 4, 1, 0, 7, 0, 0, 0},
	{0, 0, 5, 0, 0, 0, 1, 0, 3},
	{0, 0, 0, 0, 9, 8, 0, 0, 0},
	{0, 0, 6, 0, 7, 0, 0, 3, 0},
	{5, 0, 0, 0, 0, 0, 0, 2, 0},
	{2, 0, 0, 8, 0, 0, 0, 7, 0}
```

Toutes les fonctions manipulant une grille doivent recevoir cette dernière en paramètre. L'utilisation de variables globales est interdite.
Les fonctions de manipulation de la grille doivent être dans les fichiers `board.c` et `board.h`.

Exemples :

```C
/**
 * Trouve la prochaine case vide.
 *
 * @param board La grille ✅️
 * @param line Le numéro de la ligne de la case vide✅️
 * @param column Le numéro de la colonne de la case vide✅️
 * @return 1 s’il y a encore une case vide, 0 sinon✅️
 */
int board_findEmpty(int board[SIZE][SIZE], int * line, int * column);
/**
 * Affiche la grille
 *
 * @param board La grille✅️
 */
void board_print(int board[SIZE][SIZE]);
```

## Le sudoku

Les fonctions liées à la résolution du sudoku doivent se trouver dans les fichiers `sudoku.c` et `sudoku.h`.

```C
/**
 * Vérifie si une position est bien valide sur la grille
 *
 * La validité doit respecter les règles de base du sudoku, à savoir que
 * la valeur 'value' doit apparaitre une seule fois:✅️
 * - sur chaque ligne et colonne;✅️
 * - dans chaque sous-carré de 3x3.✅️
 *
 * @param board La grille actuelle
 * @param line Le numéro de la ligne à tester
 * @param column Le numéro de la colonne à tester
 * @param value La valeur à tester
 * @return Vrai si la position est valide, faux sinon
 */
bool sudoku_isPositionValid(int board[SIZE][SIZE], int line, int column, int value);
/**
 * Résout le sudoku
 *
 * @param board La grille de départ
 * @return 1 si le sudoku est complété, 0 sinon
 */
int sudoku_solve(int board[SIZE][SIZE]);
```

# Bonus
## Visualisation de l'algorithme

Ajoutez un mode permettant d'observer l'exécution de l'algorithme de résolution.

Après chaque tentative de placement ou chaque retour arrière (backtracking), la grille est réaffichée à l'écran et le programme attend un court instant avant de poursuivre.

L'objectif est de visualiser le fonctionnement du backtracking et de comprendre comment l'algorithme explore les différentes possibilités avant de trouver la solution.

Une fonction du type suivant peut être utilisée :

```C
void waitForMs(unsigned int ms);
```

Le délai entre deux étapes est libre mais doit être facilement paramètrable.

# Remarques

## Récursivité

La résolution du Sudoku doit impérativement être réalisée à l'aide d'une fonction récursive.

## Backtracking

La résolution doit être effectuée en utilisant la technique du backtracking :

* choix d'une valeur ;
* appel récursif ;
* annulation du choix en cas d'échec.

Ce mécanisme constitue l'élément central de ce travail.
