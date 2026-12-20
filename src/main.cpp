#include <iostream>
#include <SFML/Graphics.hpp>
#include "Level.hpp"
#include "LevelBuilder.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"

static const int TAILLE_CASE = 64;

static void ajouterCadre(LevelBuilder & b, int idMonde, int colonnes, int lignes ){
    for(int x =0; x < colonnes; x++){
        b.addMur(idMonde, Position{x,0});
        b.addMur(idMonde, Position{x, lignes-1});
    }
    for(int y = 1 ; y < lignes -1; y++){
        b.addMur(idMonde, Position{0, y});
        b.addMur(idMonde, Position{colonnes - 1, y});
    }
}

// monde 0 : racine 7x7 ; monde 1 : interieur de la boite
static Level construireNiveauTest()
{
    LevelBuilder b;
    b.addMonde(AUCUN_PARENT, 7, 7);
    b.addMonde(0,5,5);
    
    ajouterCadre(b,0,7,7);
    ajouterCadre(b, 1,5,5);

    b.addNeige(0, Position{2, 4})
     .addChaud(0,Position{3,4})
     .addJoueur(0, Position{1, 1})
     .addBouleDeNeige(0, Position{2, 2}, TailleNeige::Petite)
     .addBloc(0, Position{4, 2})
     .addBoite(0, Position{4,3},1, Direction::Bas)
     .addCible(0, Position{5, 5}, TypeCible::Rond)
     .addCible(0, Position{5, 1}, TypeCible::Carre)
     .addCible(0, Position{1, 5}, TypeCible::Personne);

    b.addBouleDeNeige(1, Position{2,2}, TailleNeige::Moyenne);
    b.addBoite(1,Position{3,2},0 ,Direction::Haut);

    return b.build();
}



int main(int argc, char const *argv[])
{
    Level level = construireNiveauTest();
    const Monde& depart = level[level.getIdCourant()];

    sf::RenderWindow fenetre(
        sf::VideoMode(depart.getNBColonnes() * TAILLE_CASE,
            depart.getNBLignes() * TAILLE_CASE), 
        "Snowman Parabox");
    
    fenetre.setFramerateLimit(60);
    sf::VideoMode ecran = sf::VideoMode::getDesktopMode();
    sf::Vector2i position(
        (ecran.width - fenetre.getSize().x ) / 2,
        (ecran.height - fenetre.getSize().y) / 2
    );
    fenetre.setPosition(position);

    Vue vue(fenetre);
    Controleur controleur(fenetre, level);

    while (fenetre.isOpen()) {
        controleur.traiterEvenements();
        fenetre.clear();
        vue.dessiner(level[level.getIdCourant()]);
        fenetre.display();
    }

    return 0;
}
