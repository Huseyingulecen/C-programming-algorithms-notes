---
subtitle: TP 8 – Le calcul d’intégrale
---

# Buts

* Écrire des fonctions mathématiques en C
* Manipuler des nombres à virgule flottante (`double`)
* Utiliser des arguments de programme et des pointeurs
* Approcher une intégrale par la méthode des rectangles

# Introduction

Le but de cet exercice est d'étudier numériquement des fonctions mathématiques.
On travaille avec le type `double` pour garder de la précision.

# Fichiers

* `tp8.c` – votre programme. C'est le seul fichier que vous modifiez.
* `tp8_tests.c` – les tests automatiques. Ne le modifiez pas.
* `Makefile` – pour compiler, lancer et tester.

# Commandes

```
make          compile votre programme
make run      lance le programme sans argument (affiche l'usage)
make test     compile et lance les tests
make clean    supprime les fichiers générés
```

`make run` lance le programme sans argument : il affiche le message
d'usage. Pour lancer une vraie étude, passez les arguments directement :

```
./tp8 -1 3 0.1
```

# Première partie – Compter les changements de signe

Soit la fonction $g(x) = 3x^3 + x^2 - 27$.
Cette fonction change de signe une fois dans l'intervalle $[-1; 3]$, comme on peut le voir sur le graphique ci-dessous.

![Fonction g(x)](fonction.svg)

Pour compter les changements de signe, on utilise une technique naïve : on découpe l'intervalle $[a; b]$ en tranches de largeur $\epsilon$, et on regarde si le signe change entre deux tranches consécutives.

Écrivez les fonctions suivantes :

```c
double g(double x);
```
qui renvoie la valeur de la fonction $g$ pour un $x$ donné.

```c
int sign(double x);
```
qui renvoie `1` si `x` est positif et `-1` si `x` est négatif.
On considère que `0` est positif.

```c
int study_function(double epsilon, double low, double high, double *integral);
```
qui renvoie le nombre de fois que la fonction change de signe dans l'intervalle `[low, high]`, avec une précision de `epsilon`, et qui stocke dans `*integral` la valeur estimée de l'intégrale.

`study_function` doit obligatoirement utiliser `g` et `sign`.

## Validation

Une fois vos fonctions écrites, vérifiez que `study_function` donne bien 1 changement de signe sur l'intervalle `[-1, 3]`.

Pour tester avec une autre fonction, vous pouvez temporairement modifier `g(x)` (par exemple par `sin(x)`), recompiler, et vérifier visuellement le résultat avec [WolframAlpha](https://www.wolframalpha.com).
Par exemple, la fonction $\sin(x)$ change de signe trois fois entre $-3.5$ et $3.5$.

![La fonction g(x)=sin(x) change de signe trois fois entre -3.5 et 3.5.](wolfram02.png)

# Deuxième partie – Paramètres et intégrale

## Paramètres du programme

Faites en sorte que les bornes basse et haute, ainsi que `epsilon`, soient passés en paramètre du programme.
Par exemple :

```
./tp8 -1 3 0.1
```

La fonction `main` prend deux paramètres : `argc` (le nombre d'arguments) et `argv[]` (les arguments, avec `argv[0]` qui contient le nom de l'exécutable).
Pour convertir les arguments en nombres, utilisez `atof` de `<stdlib.h>`.

## Calcul d'intégrale

Ajoutez la possibilité de calculer l'intégrale de la fonction dans l'intervalle donné.
On calcule la somme des aires de petits rectangles de largeur $\epsilon$ et de hauteur $g(x)$.

Modifiez la signature de `study_function` :

```c
int study_function(double epsilon, double low, double high, double *integral);
```

Le comportement est le même qu'avant, et en plus la fonction stocke dans `*integral` la valeur estimée de l'intégrale.

Pour l'intervalle `[-1, 3]`, l'intégrale exacte de $g$ est $-\frac{116}{3} \approx -38.667$, comme le montre WolframAlpha :

![Calcul de l'intégrale de -1 à 3.](wolfram03.png)

Essayez avec $\epsilon = 0.1$ et $\epsilon = 0.001$ et observez comment la précision change.

# À faire

Ouvrez `tp8.c`.
Complétez les trois fonctions, repérées par des commentaires
`TODO`.
Remplissez la fonction `main`.

Travaillez une fonction à la fois : écrivez-la, lancez `make test`, regardez quels tests passent, puis passez à la suivante.

# Pièges à éviter

* Les calculs flottants accumulent des erreurs.
  Pour tester si un nombre est zéro, ne faites pas `x == 0.0`, mais `fabs(x) < 1e-9`.
* `sign(0.0)` doit renvoyer `1`.
  Attention aux nombres très proches de zéro mais négatifs (par exemple `-0.0000001`).
* Dans `study_function`, la boucle doit aller de `low` à `high` par pas de `epsilon`.
  Faites attention aux erreurs d'arrondi qui peuvent faire manquer le dernier pas.
* L'intégrale se calcule avec `area += g(x) * epsilon`.
  C'est l'aire d'un rectangle de largeur `epsilon` et de hauteur `g(x)`.
* L'intégrale peut être négative si la fonction est sous l'axe des abscisses.
  Ce n'est pas une erreur.

# Points à vérifier

* `make test` affiche tous les tests au vert.
* `./tp8 -1 3 0.001` affiche 1 changement de signe et une intégrale proche de -38.67.
