#include "Controleur.hpp"
#include <iostream>

Controleur::Controleur(sf::RenderWindow& fenetre, Level & level): fenetre{fenetre},level{level}
{

}
void Controleur::traiterEvenements()
{
    sf::Event event;
    while(fenetre.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
                fenetre.close();   
            if(event.type == sf::Event::KeyPressed)
                gererTouche(event.key.code);    
        }
}
void Controleur::gererTouche(sf::Keyboard::Key touche)
{
    switch(touche)
    {
        case sf::Keyboard::Escape: 
            fenetre.close();
            break;
        case sf::Keyboard::Up:  
            deplacerJoueur(Direction::Haut);
            break;
        case sf::Keyboard::Down: 
            deplacerJoueur(Direction::Bas);
            break;
        case sf::Keyboard::Left: 
            deplacerJoueur(Direction::Gauche);
            break;
        case sf::Keyboard::Right: 
            deplacerJoueur(Direction::Droite);
            break;
        case sf::Keyboard::Up: jeu.jouer(Direction::Haut);
        case sf::Keyboard::Z : jeu.undo(); break;
        case sf::Keyboard::Y: jeu.redo(); break;
        default:
            break;
    }
}
void Controleur::deplacerJoueur(Direction d){
    if(level.deplacerJoueur(d) && level.estResolut())
        std::cout<<"NIVEAU REUSSI!"<<std::endl;
    
}