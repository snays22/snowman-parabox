Projet C++ M1

Binome 35

<!-- Djoni-Ba/
    Makefile
    README
    rapport.pdf
    src/
    res/
    include/ -->

# Lancement des tests : 
make -C tests -f Makefile.tests
make -C tests -f Makefile.tests run_entites
make -C tests -f Makefile.tests run_vue
make -C tests -f Makefile.tests clean

# Snowman Parabox

Jeu de réflexion en C++ et SFML qui combine les mécaniques de
*A Good Snowman Is Hard To Build* (boules de neige qui grossissent)
et de *Patrick's Parabox* (mondes imbriqués dans des cubes).

Projet de Master 1 Informatique, Université Paris Cité, 2026-2027.
Binôme : Nom1, Nom2.

## Prérequis

- g++ (C++17)
- make
- SFML 2.5 (sous Ubuntu : `sudo apt install libsfml-dev`)

## Compilation et lancement

```
make
./snowman-parabox
```

`make run` compile et lance le jeu en une seule commande.
`make clean` supprime les fichiers compilés.

## Commandes

| Touche | Action |
| --- | --- |
| Flèches | Déplacer le joueur |
| Échap | Quitter |

## Organisation du code

- `include/` : en-têtes des classes
- `src/` : implémentation
- `res/` : ressources (niveaux)

Architecture MVC : le modèle (`Monde`, `Case`, ...), la vue (`Vue`)
et le contrôleur (`Controleur`).

Convention : `x` désigne la colonne, `y` la ligne, comme dans SFML;