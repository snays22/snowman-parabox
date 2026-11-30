#include <iostream>
#include <SFML/Graphics.hpp>
#include "Monde.hpp"
#include "Entite.hpp"
#include "Cible.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"

// Murs sur le bord, un peu de neige, des objets et des cibles
void construireMondeTest(Monde& monde)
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
    monde[{3, 4}].setSol(Sol::Neige);

    monde.ajouterEntite(new Joueur({1, 1}));
    monde.ajouterEntite(new BouleNeige({2, 2}, TailleNeige::Petite));
    monde.ajouterEntite(new Bloc({4, 2}));
    monde.ajouterEntite(new Boite({4, 4}, 1));

    monde.ajouterCible(Cible({5, 5}, TypeCible::Rond));
    monde.ajouterCible(Cible({5, 1}, TypeCible::Carre));
    monde.ajouterCible(Cible({1, 5}, TypeCible::Personne));
}

int main()
{
    Monde monde(0, AUCUN_PARENT, 7, 7);
    construireMondeTest(monde);

    // Test du déplacement : la boule passe de (2, 2) à (3, 2)
    try {
        monde.deplacerEntite({2, 2}, {3, 2});
        monde.deplacerEntite({2, 2}, {3, 3});   // doit échouer : plus rien en (2, 2)
    } catch (const std::exception& e) {
        std::cout << "Erreur attendue : " << e.what() << std::endl;
    }

    // Test des cibles : aucune ne doit être satisfaite
    for (const Cible& cible : monde.getCibles())
        std::cout << "Cible satisfaite : " << cible.estSatisfaite(monde) << std::endl;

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
}