#include"Vue.hpp"




// Couleurs partagées par les objets et leurs cibles
const sf::Color COULEUR_JOUEUR(220, 80, 120);   // rose
const sf::Color COULEUR_BOULE(245,250,255);   // 
const sf::Color COULEUR_BLOC(160, 110, 70);     // brun
const sf::Color COULEUR_BOITE(90, 120, 200);    // bleu
const sf::Color COULEUR_CIBLE(200, 40, 40);   // rouge : toutes les cibles
Vue::Vue(sf::RenderWindow & fenetre): fenetre{fenetre}
{
    texturesBoites.resize(4);
    chargerTextureBoites();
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
    dessinerCibles(monde);
    dessinerEntites(monde);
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
void Vue::dessinerCibles(const Monde& monde)
{
    float cote = tailleCase - 2 * margeCible;   // taille de la forme
    for (const Cible& cible : monde.getCibles()) {
        switch (cible.getType()) {
            case TypeCible::Rond: {
                // Trois cercles : la silhouette du bonhomme attendu
                float centreX = cible.getPosition().x * tailleCase + tailleCase / 2;
                float centreY = cible.getPosition().y * tailleCase + tailleCase / 2;
                for (int t = 1; t <= 3; t++) {
                    float rayon = tailleCase * 0.13f * t + 3.f;   // un peu plus grand que la boule
                    sf::CircleShape cercle(rayon);
                    cercle.setPosition(centreX - rayon, centreY - rayon);
                    cercle.setFillColor(sf::Color::Transparent);
                    cercle.setOutlineColor(COULEUR_CIBLE);
                    cercle.setOutlineThickness(-2.f);
                    fenetre.draw(cercle);
                }
                break;
}
            case TypeCible::Carre: {
                sf::RectangleShape forme(sf::Vector2f(cote, cote));
                dessinerContour(forme, cible.getPosition());
                break;
            }
            case TypeCible::Personne: {
                sf::CircleShape forme(cote / 2, 3);   // 3 points = triangle
                dessinerContour(forme, cible.getPosition());
                break;
            }
        }
    }
}
void Vue::dessinerEntites(const Monde& monde)
{
    float cote = tailleCase - 2 * marge;
    for (const Entite* e : monde.getEntites()) {
        sf::Color couleur = couleurEntite(*e);
        switch (e->getForme()) {
            case FormeObjet::Rond: {
                const BouleNeige* boule = dynamic_cast<const BouleNeige*>(e);
                if(boule != nullptr)
                    dessinerBoule(*boule);
                break;
            }
            case FormeObjet::Carre: {
                const Boite * boite = dynamic_cast<const Boite*>(e);

                if(boite != nullptr){
                    dessinerBoite(*boite);
                } else {
                    sf::RectangleShape forme(sf::Vector2f(cote, cote));
                    dessinerRempli(forme, e->getPosition(), couleur);
                }

                break;
            }
            case FormeObjet::Personne: {
                sf::CircleShape forme(cote / 2, 3);   // 3 points = triangle
                dessinerRempli(forme, e->getPosition(), couleur);
                break;
            }
        }
    }
}
void Vue::dessinerBoule(const BouleNeige& boule)
{

    Position pos = boule.getPosition();
    float centreX = pos.x * tailleCase + tailleCase / 2;
    float centreY = pos.y * tailleCase + tailleCase / 2;
    for(TailleNeige t :boule.getPile())
    {
        float rayon = tailleCase*0.13f*static_cast<int>(t);
        sf::CircleShape cercle(rayon);
        cercle.setPosition(centreX - rayon, centreY - rayon);
        cercle.setFillColor(sf::Color::White);
        cercle.setOutlineColor(sf::Color(60, 60, 60));
        cercle.setOutlineThickness(-2.f);
        fenetre.draw(cercle);
    }
    
}

sf::Color Vue::couleurSol(Sol sol) const
{
    switch (sol)
    {
    case Sol::Neige:return sf::Color(220,235,250); //blanc teinte
    case Sol::Mur  :return sf::Color(70,70,80); //gris
    case Sol::Vide :return sf::Color(230,190,170);  //beige
    case Sol::Chaud:return sf::Color(240,140,60); //orange
    }
    return sf::Color(230,200,60);
}
sf::Color Vue::couleurEntite(const Entite& e) const
{
    if(dynamic_cast<const Boite*>(&e) != nullptr)
        return COULEUR_BOITE;
    switch(e.getForme())
    {
        case  FormeObjet::Personne: return COULEUR_JOUEUR;
        case FormeObjet::Carre: return COULEUR_BLOC; 
        case FormeObjet::Rond :return COULEUR_BOULE;
    }
    return sf::Color::Black;
}
void Vue::dessinerContour(sf::Shape& forme, const Position& pos)
{
    forme.setFillColor(sf::Color::Transparent);
    forme.setOutlineColor(COULEUR_CIBLE);
    forme.setOutlineThickness(-3.f);
    forme.setPosition(pos.x*tailleCase+margeCible, pos.y*tailleCase+margeCible);
    fenetre.draw(forme);
}

void Vue::dessinerRempli(sf::Shape& forme, const Position& pos, sf::Color couleur)
{
    forme.setFillColor(couleur);
    forme.setOutlineColor(couleur);
    forme.setOutlineThickness(-2.f);
    forme.setPosition(pos.x*tailleCase+marge, pos.y*tailleCase+marge);
    fenetre.draw(forme);
}

void Vue::chargerTextureBoites(){
    if (!texturesBoites[0].loadFromFile("res/boite_haut.png") ||
        !texturesBoites[1].loadFromFile("res/boite_bas.png") ||
        !texturesBoites[2].loadFromFile("res/boite_gauche.png") ||
        !texturesBoites[3].loadFromFile("res/boite_droite.png"))
    {
        throw std::runtime_error("Vue::chargerTextureBoite : Impossible de charger les textures des boites");
    }
    
}

void Vue::dessinerBoite(const Boite &boite)
{
    int indice = 0;
    switch (boite.getOuverture()){
    case Direction::Haut : indice =0;
        break;
    case Direction::Bas : indice = 1; 
        break;
    case Direction::Gauche : indice =2;
        break;
    case Direction::Droite : indice =3;
        break;
    }

    sf::Sprite sprite(texturesBoites[indice]);

    sprite.setPosition(
        boite.getPosition().x * tailleCase,
        boite.getPosition().y * tailleCase
    );


    sf::Vector2 tailleImage = texturesBoites[indice].getSize();

    sprite.setScale(
        tailleCase / tailleImage.x,
        tailleCase / tailleImage.y
    );

    fenetre.draw(sprite);
}
