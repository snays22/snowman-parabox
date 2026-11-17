#ifndef VUE_HPP
#define VUE_HPP
#include "Monde.hpp"
#include <SFML/Graphics.hpp>

class Vue{
    private:
        sf::RenderWindow& fenetre;
        const float tailleCase = 64.f;
        
        void dessinerCase(const Case &, const Position&);
        sf::Color couleurSol(Sol ) const;
    public:
        explicit Vue(sf::RenderWindow & );
        void dessiner(const Monde & );
    

};
#endif