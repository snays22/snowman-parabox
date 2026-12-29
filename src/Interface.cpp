#include "Interface.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

static const unsigned int LARGEUR_MENU = 800;
static const unsigned int HAUTEUR_MENU = 600;
static const int TAILLE_CASE = 64;


// Constructeur
Interface::Interface(sf::RenderWindow& fenetre,
                     Jeu& jeu,
                     Vue& vue,
                     Controleur& controleur)
    : fenetre{fenetre},
      jeu{jeu},
      vue{vue},
      controleur{controleur},
      menuPrincipal{true}
{
    if(!police.loadFromFile("res/DejaVuSans.ttf"))
        throw runtime_error("Impossible de charger la police");

    // Configuration de la fenêtre du menu
    fenetre.create(
        sf::VideoMode(LARGEUR_MENU, HAUTEUR_MENU),
        "Snowman Parabox"
    );

    fenetre.setFramerateLimit(60);
}


// Boucle principale de l'interface
void Interface::lancer()
{
    while(fenetre.isOpen())
    {
        if(menuPrincipal)
        {
            gererEvenementsMenu();
            afficherMenuPrincipal();
        }
        else
        {
            controleur.traiterEvenements();

            if(jeu.getLevel().estResolut())
            {
                cout << "Niveau " << jeu.getIndiceNiveau() + 1
                     << " réussi !" << endl;

                if(!jeu.niveauSuivant())
                {
                    cout << "Bravo ! Tous les niveaux sont terminés !"
                         << endl;

                    fenetre.close();
                    continue;
                }

                const Monde& monde =
                    jeu.getLevel()[jeu.getLevel().getIdCourant()];

                fenetre.create(
                    sf::VideoMode(
                        monde.getNBColonnes() * TAILLE_CASE,
                        monde.getNBLignes() * TAILLE_CASE
                    ),
                    "Snowman Parabox - Niveau "
                    + to_string(jeu.getIndiceNiveau() + 1)
                );

                fenetre.setFramerateLimit(60);
            }

            fenetre.clear();

            vue.dessiner(
                jeu.getLevel()[jeu.getLevel().getIdCourant()]
            );

            fenetre.display();
        }
    }
}


// Affichage du menu principal
void Interface::afficherMenuPrincipal()
{
    fenetre.clear(sf::Color(190, 220, 245));

    // Titre
    sf::Text titre;
    titre.setFont(police);
    titre.setString("SNOWMAN PARABOX");
    titre.setCharacterSize(42);
    titre.setFillColor(sf::Color(40, 65, 100));

    sf::FloatRect limitesTitre = titre.getLocalBounds();

    titre.setPosition(
        (LARGEUR_MENU - limitesTitre.width) / 2,
        120
    );

    fenetre.draw(titre);

    // Boutons
    dessinerBouton("JOUER", 300, 270);
    dessinerBouton("QUITTER", 300, 370);

    fenetre.display();
}


// Gestion des événements du menu
void Interface::gererEvenementsMenu()
{
    sf::Event event;

    while(fenetre.pollEvent(event))
    {
        if(event.type == sf::Event::Closed)
            fenetre.close();

        if(event.type == sf::Event::KeyPressed
           && event.key.code == sf::Keyboard::Escape)
            fenetre.close();

        if(event.type == sf::Event::MouseButtonPressed
           && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2i souris(
                event.mouseButton.x,
                event.mouseButton.y
            );

            // Bouton Jouer
            sf::FloatRect boutonJouer(300, 270, 200, 60);

            if(boutonJouer.contains(
                static_cast<float>(souris.x),
                static_cast<float>(souris.y)))
            {
                menuPrincipal = false;

                const Monde& monde =
                    jeu.getLevel()[jeu.getLevel().getIdCourant()];

                fenetre.create(
                    sf::VideoMode(
                        monde.getNBColonnes() * TAILLE_CASE,
                        monde.getNBLignes() * TAILLE_CASE
                    ),
                    "Snowman Parabox - Niveau "
                    + to_string(jeu.getIndiceNiveau() + 1)
                );

                fenetre.setFramerateLimit(60);
            }

            // Bouton Quitter
            sf::FloatRect boutonQuitter(300, 370, 200, 60);

            if(boutonQuitter.contains(
                static_cast<float>(souris.x),
                static_cast<float>(souris.y)))
            {
                fenetre.close();
            }
        }
    }
}


// Dessin d'un bouton
void Interface::dessinerBouton(const string& nom,
                               float x,
                               float y)
{
    sf::RectangleShape bouton(sf::Vector2f(200, 60));

    bouton.setPosition(x, y);
    bouton.setFillColor(sf::Color(245, 250, 255));
    bouton.setOutlineColor(sf::Color(100, 140, 180));
    bouton.setOutlineThickness(3);

    fenetre.draw(bouton);

    sf::Text texte;
    texte.setFont(police);
    texte.setString(nom);
    texte.setCharacterSize(24);
    texte.setFillColor(sf::Color(40, 65, 100));

    sf::FloatRect limites = texte.getLocalBounds();

    texte.setPosition(
        x + (200 - limites.width) / 2 - limites.left,
        y + (60 - limites.height) / 2 - limites.top
    );

    fenetre.draw(texte);
}