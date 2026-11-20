#include"Vue.hpp"



Vue::Vue(sf::RenderWindow & fenetre): fenetre{fenetre}
{

}
void Vue::dessiner(const Monde & monde)
{
    for(int i = 0; i< monde.getNBLignes();i++)
    {
        for(int j=0; j<monde.getNBColonnes();j++)
        {
            Position pos{j,i};
            dessinerCase(monde[{j,i}],pos);
        }
    }
}
void Vue::dessinerCase(const Case & c, const Position& pos)
{
    sf::RectangleShape rectangle(sf::Vector2f(tailleCase, tailleCase));
    rectangle.setPosition(pos.x*tailleCase,pos.y*tailleCase);
    rectangle.setFillColor(couleurSol(c.getSol()));
    rectangle.setOutlineThickness(-0.5f);
    rectangle.setOutlineColor(sf::Color(70,70,80));
    fenetre.draw(rectangle);
}
sf::Color Vue::couleurSol(Sol sol ) const
{
    switch (sol)
    {
    // case Sol::Neige:return sf::Color(245,250,255); //blanc
    case Sol::Cible:return sf::Color(170,215,170); // vert
    case Sol::Mur  :return sf::Color(70,70,80); //gris
    case Sol::Vide :return sf::Color(230,190,170);  //beige
    }
    return sf::Color(230,200,60);
}