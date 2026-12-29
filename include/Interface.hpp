#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <SFML/Graphics.hpp>
#include "Jeu.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"


class Interface {
    private:
        sf::RenderWindow& fenetre;
        sf::Font police;

        Jeu& jeu;
        Vue& vue;
        Controleur& controleur;

        bool menuPrincipal;

        void afficherMenuPrincipal();
        void gererEvenementsMenu();
        void dessinerBouton(const std::string&nom, float x, float y);

    public:
        Interface(sf::RenderWindow& , Jeu&, Vue&, Controleur&);

        void lancer();
};

#endif