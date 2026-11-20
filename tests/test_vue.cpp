// Test graphique : Vue + Controleur (SFML 2.x)
// Attendu : une grille 8x6 avec un cadre de murs gris, 2 cases cibles vertes,
// quelques murs internes. Les fleches affichent le deplacement dans la console,
// Echap ou la croix ferme la fenetre.
#include <SFML/Graphics.hpp>
#include "Monde.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"

int main()
{
    const int colonnes = 8;
    const int lignes = 6;

    Monde monde{-1, 0, colonnes, lignes};

    // cadre de murs
    for (int x = 0; x < colonnes; x++) {
        monde[Position{x, 0}].setSol(Sol::Mur);
        monde[Position{x, lignes - 1}].setSol(Sol::Mur);
    }
    for (int y = 0; y < lignes; y++) {
        monde[Position{0, y}].setSol(Sol::Mur);
        monde[Position{colonnes - 1, y}].setSol(Sol::Mur);
    }

    // quelques murs internes et des cibles
    monde[Position{3, 2}].setSol(Sol::Mur);
    monde[Position{3, 3}].setSol(Sol::Mur);
    monde[Position{5, 1}].setSol(Sol::Cible);
    monde[Position{6, 4}].setSol(Sol::Cible);

    sf::RenderWindow fenetre(sf::VideoMode(colonnes * 64, lignes * 64, 32), "Test Vue");
    fenetre.setFramerateLimit(60);

    Vue vue{fenetre};
    Controleur controleur{fenetre, monde};

    while (fenetre.isOpen()) {
        controleur.traiterEvenements();
        fenetre.clear();
        vue.dessiner(monde);
        fenetre.display();
    }
    return EXIT_SUCCESS;
}
