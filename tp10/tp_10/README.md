---
subtitle: TP 10 – Pointeurs et mémoire dynamique
---

# Buts

* Analyser et corriger du code utilisant des pointeurs
* Allouer et libérer de la mémoire dynamiquement (`malloc`, `free`)
* Manipuler des tableaux via des pointeurs
* Utiliser le *AddressSanitizer* pour détecter les fuites de mémoire

# Fichiers

* `tp10.c` – votre programme. C’est le seul fichier que vous modifiez.
* `tp10_tests.c` – les tests automatiques. Ne le modifiez pas.
* `Makefile` – pour compiler, lancer et tester.

# Commandes

```
make          compile votre programme
make run      lance le programme
make test     compile et lance les tests
make clean    supprime les fichiers générés
```

Le `Makefile` active automatiquement le *AddressSanitizer*.

# Exercice 1 – Chasse aux bugs

Ouvrez `tp10.c` et regardez la fonction `hunt_bugs()`.
Elle contient **trois erreurs** classiques liées aux pointeurs et à la mémoire.

Votre travail : corrigez-les une par une.
À chaque correction, relancez `make run` et regardez ce que l’AddressSanitizer dit.

**Étape 1.** Le programme plante probablement avec un `heap-buffer-overflow`.
C’est normal : il y a une erreur dans l’allocation.
Trouvez-la, corrigez-la, et relancez.✅️

**Étape 2.** Le programme ne plante plus, mais le sanitizer affiche un rapport de fuite (`LeakSanitizer`).
Ajoutez les `free` manquants.✅️

**Étape 3.** Le programme tourne proprement, mais la valeur de `a` après `ptr` n’est pas celle attendue.
Regardez ce que `ptr_copy` modifie réellement, et corrigez.✅️

Quand tout est corrigé :
* `make run` affiche `a = 8`, `tab1[3] = 2`, `tab2[3] = 2`, et
  `[fin de hunt_bugs]` ;
* l’AddressSanitizer ne rapporte **aucune erreur** (ni crash, ni fuite).

# Exercice 2 – Mémoire dynamique

Écrivez un programme *modulaire* qui réalise les tâches suivantes :

* demander à l’utilisateurice d’entrer la valeur de `size` pour la création d’un tableau de `int` ;
* remplir le tableau `tab` de toutes les valeurs entre `0` et `size-1` dans l’ordre ;
* afficher le tableau ;
* effectuer une permutation aléatoire de tous les éléments de `tab` ;
* effectuer une permutation cyclique de tous les éléments de `tab` d’un nombre `n` d’éléments vers la droite.

# À faire

Ouvrez `tp10.c`.
La fonction `main` est déjà écrite.
Complétez les fonctions, repérées par des commentaires `TODO`.

| Fonction | Rôle |
|---|---|
| `hunt_bugs()` | corrige les trois erreurs (pointeur, buffer, fuite) |
| `fill_sequence(tab, size)` | remplit `tab` de 0 à `size - 1` |
| `print_array(tab, size)` | affiche le tableau |
| `shuffle(tab, size)` | mélange le tableau aléatoirement |
| `rotate_right(tab, size, n)` | décale de `n` cases vers la droite |

Travaillez une fonction à la fois :
écrivez-la, lancez `make test`, regardez quels tests passent, puis passez à la suivante.

# Indications

**Créer un tableau**.
Dans `main`, le tableau est créé avec `malloc`.
N’oubliez pas `free(tab)` à la fin (c’est déjà fait).

**Mélanger un tableau**.
Pour échanger deux éléments, il faut utiliser une variable temporaire.
Le mélange aléatoire peut utiliser la fonction `rand() % size`.

**Rotation cyclique**.
Si on décale `[1, 2, 3, 4, 5]` de 2 vers la droite, on obtient `[4, 5, 1, 2, 3]`.
On peut créer un tableau temporaire, y copier les éléments, puis recopier dans `tab`.
N’oubliez pas de libérer le tableau temporaire !

# Points à vérifier

* `make test` affiche tous les tests au vert.
* `make run` fonctionne et affiche le tableau à chaque étape.
* Le sanitizer ne rapporte **aucune erreur** (pas de fuite, pas de débordement) à la fin de l’exécution.
