#ifndef VUE_HPP
#define VUE_HPP
#include "Monde.hpp"
#include <SFML/Graphics.hpp>

class Vue{
    private:
        sf::RenderWindow& fenetre;
        const float tailleCase = 64.f;
        const float marge = 8.f;
        const float margeCible = 2.f;
        void dessinerCase(const Case &, const Position&);
        void dessinerCibles(const Monde &monde);
        void dessinerEntites(const Monde& monde);
        void dessinerRempli(sf::Shape &forme, const Position& pos, sf::Color couleur);
        void dessinerContour(sf::Shape& forme, const Position& post); 
        sf::Color couleurEntite(const Entite & e) const ;
        sf::Color couleurSol(Sol ) const;
        void dessinerBoule(const BouleNeige& boule);

        std::vector<sf::Texture> texturesBoites;
        void chargerTextureBoites();
        void dessinerBoite(const Boite& boite);

    public:
        explicit Vue(sf::RenderWindow & );
        void dessiner(const Monde & );
        
    

};
#endif