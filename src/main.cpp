
#include "Monde.hpp"
#include"Controleur.hpp"
#include"Vue.hpp"
#include <SFML/Graphics.hpp>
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
    
    Monde monde = construireMondeTest();

    sf::RenderWindow fenetre (sf::VideoMode(monde.getNBColonnes()*64,monde.getNBLignes()*64),"Snowman Parabox");

    Vue vue(fenetre);
    Controleur contoleur(fenetre,monde);

    while(fenetre.isOpen())
    {
        contoleur.traiterEvenements();
    
        fenetre.clear();
        vue.dessiner(monde);
        fenetre.display();
    }
    return 0;

}
    