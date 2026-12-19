#include <iostream>
#include <SFML/Graphics.hpp>
#include "Level.hpp"
#include "LevelBuilder.hpp"
// #include "Entite.hpp"
// #include "Cible.hpp"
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
     .addBoite(0, Position{4,4},1)
     .addCible(0, Position{5, 5}, TypeCible::Rond)
     .addCible(0, Position{5, 1}, TypeCible::Carre)
     .addCible(0, Position{1, 5}, TypeCible::Personne);

    b.addBouleDeNeige(1, Position{2,2}, TailleNeige::Moyenne);
    b.addBoite(1,Position{2,2},0);
    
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
















// dans main : Level level = construireNiveauTest();
// Controleur controleur(fenetre, level);
// vue.dessiner(level[level.getIdCourant()]);

// Murs sur le bord, un peu de neige, des objets et des cibles
/*void construireMondeTest(Monde& monde)
{
    for (int x = 0; x < 7; x++) {
        monde[{x, 0}].setSol(Sol::Mur);
        monde[{x, 6}].setSol(Sol::Mur);
    }
    for (int y = 0; y < 7; y++) {
        monde[{0, y}].setSol(Sol::Mur);
        monde[{6, y}].setSol(Sol::Mur);
    }
    monde[{2, 4}].setSol(Sol::Neige);
    monde[{3, 4}].setSol(Sol::Chaud);

    monde.ajouterEntite(new Joueur({1, 1}));
    monde.ajouterEntite(new BouleNeige({2, 2}, TailleNeige::Petite));
    monde.ajouterEntite(new BouleNeige({4, 2},TailleNeige::Moyenne));
    monde.ajouterEntite(new BouleNeige({4, 4}, TailleNeige::Grande));

    monde.ajouterCible(Cible({5, 5}, TypeCible::Rond));
    //monde.ajouterCible(Cible({5, 1}, TypeCible::Carre));
    monde.ajouterCible(Cible({1, 5}, TypeCible::Personne));
}

int main()
{
    Monde monde(0, AUCUN_PARENT, 7, 7);
    construireMondeTest(monde);

    sf::RenderWindow fenetre(sf::VideoMode(monde.getNBColonnes() * 64, monde.getNBLignes() * 64), "Snowman Parabox");
    Vue vue(fenetre);
    Controleur controleur(fenetre, monde);

    while (fenetre.isOpen()) {
        controleur.traiterEvenements();
        fenetre.clear();
        vue.dessiner(monde);
        fenetre.display();
    }
    return 0;
}*/