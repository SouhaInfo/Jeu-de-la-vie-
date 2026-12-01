# Jeu de la vie (C++)

Implémentation du jeu de la vie de Conway en C++, réalisée dans le cadre du TP 2 de POO2 (L3 Informatique).

<img width="800" height="500" alt="demo" src="https://github.com/user-attachments/assets/fbdde494-5ebe-41ad-bc8a-70921518a138" />


## Principe

La grille contient des cellules vivantes ou mortes. À chaque génération :

- une cellule morte avec exactement 3 voisines vivantes naît ;
- une cellule vivante avec 2 ou 3 voisines vivantes survit ;
- une cellule vivante avec 0 ou 1 voisine meurt d'isolement ;
- une cellule vivante avec 4 voisines ou plus meurt d'étouffement.

Les cases hors de la grille sont considérées comme mortes.

## Fichiers

| Fichier | Rôle |
|---|---|
| `grille.h` | déclaration de la classe `grille` et des types `etatcellule`, `structure`, `coordonnee` |
| `grille.cpp` | implémentation des méthodes |
| `main.cpp` | programme principal avec l'interface graphique SFML |
| `affichage_sfml.h` / `affichage_sfml.cpp` | affichage de la grille et gestion de la souris et du clavier |
| `CMakeLists.txt` | configuration de la compilation |

## Classe `grille`

- `grille(largeur, hauteur)` : crée une grille vide
- `vider()` : tue toutes les cellules
- `vivante(x, y)` : indique si une cellule est vivante
- `generer(x, y)` / `tuer(x, y)` : rend une cellule vivante / morte
- `afficher()` : affiche la grille (`*` = vivante, espace = morte)
- `ajouterstructure(s, x, y)` : ajoute une structure à partir du point (x, y)
- `vivantes(x, y)` : compte les voisines vivantes d'une cellule
- `evolution(resultat)` : calcule la génération suivante dans `resultat`

Structures disponibles : `oscillateurligne`, `floraison`, `planeur`, `oscillateurcroix`.

Les données sont stockées dans un `std::vector<std::vector<etatcellule>>`. La classe n'a ni constructeur par recopie ni destructeur écrits à la main (règle des 0).
