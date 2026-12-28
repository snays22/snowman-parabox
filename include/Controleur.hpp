#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP

#include <SFML/Graphics.hpp>
#include "Direction.hpp"
#include "Jeu.hpp"

class Controleur {

private:
    sf::RenderWindow& fenetre;
    Jeu& jeu;

public:
    Controleur(sf::RenderWindow& fenetre, Jeu& jeu);
    void traiterEvenements();

private:
    void gererTouche(sf::Keyboard::Key touche);
    void deplacerJoueur(Direction d);
};

#endif