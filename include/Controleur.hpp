#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP
#include <SFML/Graphics.hpp>
#include "Monde.hpp"
#include "Direction.hpp"

class Controleur{

    private:
        sf::RenderWindow & fenetre;
        Monde & monde;

    public:
        Controleur(sf::RenderWindow& fenetre, Monde& monde);
        void traiterEvenements();
    
    private:
        void gererTouche(sf::Keyboard::Key touche);
        void deplacerJoueur(Direction d);


};

#endif