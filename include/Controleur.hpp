#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP
#include <SFML/Graphics.hpp>
#include "Level.hpp"
#include "Direction.hpp"
#include "Jeu.hpp"

class Controleur{

    private:
        sf::RenderWindow & fenetre;
        Level & level;
        Jeu & jeu;

    public:
        Controleur(sf::RenderWindow& fenetre, Level& level);
        void traiterEvenements();
    
    private:
        void gererTouche(sf::Keyboard::Key touche);
        void deplacerJoueur(Direction d);


};

#endif