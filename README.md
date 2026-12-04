# Le jeu de la vie (projet POO, CESI CPI A2)

Groupe n°1 : Rachid Mokhbi, Yanis Ketita, Teyssir Mokhbi

Implémentation en C++ de l'automate cellulaire de John Conway, avec un mode console et un mode graphique (SFML).

## Compiler

Il faut un compilateur C++17 (g++ ou clang++) et la bibliothèque SFML 2.6.

    sudo apt install g++ libsfml-dev
    make

Pour compiler avec clang : `make CXX=clang++`

## Lancer

    ./main <fichier> [console|graphique] [iterations] [torique]

- `console` (par défaut) : chaque itération est écrite dans un fichier `iteration_<n>.txt` du dossier `<nom>_out/`, créé à côté du fichier d'entrée. Les résultats d'un lancement précédent sont effacés.
- `graphique` : ouvre une fenêtre SFML.
- `iterations` : nombre maximum d'itérations (100 par défaut, doit être un entier positif).
- `torique` : les bords de la grille se rejoignent.

Exemples :

    ./main glider.txt console 50
    ./main glider.txt graphique 500 torique
    ./main test

La simulation s'arrête quand la grille ne change plus ou quand le nombre maximum d'itérations est atteint. En mode graphique, la fenêtre reste ouverte à la fin (le titre indique « terminé ») jusqu'à ce qu'on la ferme.

Un argument inconnu (par exemple une faute de frappe sur le mode) ou un nombre d'itérations négatif affiche l'aide au lieu de lancer la simulation.

## Touches en mode graphique

| Touche | Effet |
|---|---|
| `+` et `-` du pavé numérique, ou flèches haut et bas | accélérer / ralentir |
| `1` | poser un planeur sous la souris |
| `2` | poser un clignotant sous la souris |
| `3` | poser un bloc sous la souris |

## Format du fichier d'entrée

Première ligne : le nombre de lignes puis le nombre de colonnes. Ensuite, une ligne de texte par ligne de la grille :

    5 10
    0 0 1 0 0 0 0 0 0 0
    0 0 0 1 0 0 0 0 0 0
    0 1 1 1 0 0 0 0 0 0
    0 0 0 0 0 0 0 0 0 0
    0 0 0 0 0 0 0 0 0 0

`0` = morte, `1` = vivante, `2` = obstacle mort, `3` = obstacle vivant (un obstacle ne change jamais d'état).

Si le fichier est mal formé (ligne manquante, valeur en trop, valeur autre que 0 à 3...), le programme indique la ligne en cause et s'arrête. La taille est limitée à 2000 x 2000.

## Organisation du code

| Couche | Classes |
|---|---|
| Présentation | Application, Affichage, AffichageConsole, AffichageGraphique |
| Métier | Jeu, Grille, Cellule, EtatCellule, EtatVivant, EtatMort, EtatObstacle, Regle, RegleConway, Motifs |
| Données | GestionFichier |
| Tests | TestsUnitaires |

Chaque classe a son fichier `.h` (déclaration) et son fichier `.cpp` (définition), dans `src/`.

## Tests

`./main test` lance 9 tests. Chacun part d'une grille, fait un nombre donné d'itérations, puis compare le résultat à la grille attendue : clignotant (1 et 2 itérations), bloc, planeur, planeur sur grille torique, obstacle, cellule isolée, grille vide, et fichier absent.