
#include "Monde.hpp"
#include"Vue.hpp"
#include <SFML/Graphics.hpp>
#include<cstdlib>
#include<iostream>
using namespace std;

Monde construireMondeTest()
{
    Monde monde(0, 7, 7);
    for (int x = 0; x < 7; x++) {
        monde[{x, 0}].setSol(Sol::Mur);
        monde[{x, 6}].setSol(Sol::Mur);
    }
    for (int y = 0; y < 7; y++) {
        monde[{0, y}].setSol(Sol::Mur);
        monde[{6, y}].setSol(Sol::Mur);
    }
    monde[{2, 2}].setSol(Sol::Neige);
    monde[{3, 2}].setSol(Sol::Neige);
    monde[{4, 4}].setSol(Sol::Cible);
    return monde;
}



int main()
{
    
    sf::RenderWindow fenetre (sf::VideoMode(800,600),"Snowman Parabox");
    Monde monde = construireMondeTest();
    Vue vue(fenetre);

    while(fenetre.isOpen())
    {
        sf::Event event;
        while(fenetre.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
                fenetre.close();   
        }
    
        fenetre.clear();
        vue.dessiner(monde);
        fenetre.display();
    }
    return 0;

}
    