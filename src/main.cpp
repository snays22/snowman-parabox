#include <iostream>
#include <exception>
#include <SFML/Graphics.hpp>

#include "Level.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"
#include "Parser.hpp"

static const int TAILLE_CASE = 64;

int main()
{
    try
    {
        // Chargement du niveau depuis le fichier texte.
        Level level = Parser::charger("levels/niveau1.txt");
        // Récupération du monde courant.
        const Monde& depart = level[level.getIdCourant()];

        // Création de la fenêtre.
        sf::RenderWindow fenetre(
            sf::VideoMode(
                depart.getNBColonnes() * TAILLE_CASE,
                depart.getNBLignes() * TAILLE_CASE
            ),
            "Snowman Parabox"
        );

        fenetre.setFramerateLimit(60);

        sf::VideoMode mode = sf::VideoMode::getDesktopMode();

        fenetre.setPosition(sf::Vector2i(
            (mode.width - fenetre.getSize().x) / 2,
            (mode.height - fenetre.getSize().y) / 2
        ));

        Vue vue(fenetre);
        Controleur controleur(fenetre, level);

        // Boucle principale.
        while (fenetre.isOpen())
        {
            controleur.traiterEvenements();

            fenetre.clear();

            vue.dessiner(level[level.getIdCourant()]);

            fenetre.display();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}