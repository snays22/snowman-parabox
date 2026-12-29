#include <iostream>
#include <exception>
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

#include "Jeu.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"
#include "Interface.hpp"

using namespace std;

// Centre la fenêtre sur l'écran.
void centrerFenetre(sf::RenderWindow& fenetre)
{
    sf::VideoMode mode = sf::VideoMode::getDesktopMode();

    fenetre.setPosition(sf::Vector2i(
        (mode.width - fenetre.getSize().x) / 2,
        (mode.height - fenetre.getSize().y) / 2
    ));
}

// Adapte la fenêtre aux dimensions du niveau.
void configurerFenetre(sf::RenderWindow& fenetre,
                       const Level& level,
                       int indiceNiveau)
{
    const Monde& monde = level[level.getIdCourant()];

    fenetre.create(
        sf::VideoMode(
            monde.getNBColonnes() * TAILLE_CASE,
            monde.getNBLignes() * TAILLE_CASE
        ),
        "Snowman Parabox - Niveau " + to_string(indiceNiveau)
    );

    fenetre.setFramerateLimit(60);
    centrerFenetre(fenetre);
}

int main()
{
    try
    {
        // Liste des fichiers de niveaux.
        vector<string> fichiersNiveaux = {
            "levels/niveau1.txt",
            "levels/niveau2.txt",
            "levels/niveau3.txt",
            "levels/niveau4.txt",
            "levels/niveau5.txt",
            "levels/niveau6.txt",
            "levels/niveau7.txt",
            "levels/niveau8.txt",
            "levels/niveau9.txt",
            "levels/niveau10.txt",
            "levels/niveau11.txt",
            "levels/niveau12.txt",
            "levels/niveau13.txt",
            "levels/niveau14.txt"
        };

        // Création du jeu.
        Jeu jeu{fichiersNiveaux};

        // Création de la fenêtre.
        sf::RenderWindow fenetre;

        configurerFenetre(
            fenetre,
            jeu.getLevel(),
            jeu.getIndiceNiveau() + 1
        );

        // Création de la vue et du contrôleur.
        Vue vue(fenetre);
        Controleur controleur(fenetre, jeu);

        Interface interface{fenetre, jeu, vue, controleur};
        interface.lancer();
    }
/*
        // Boucle principale du jeu.
        while(fenetre.isOpen())
        {
            // Gestion des événements.
            controleur.traiterEvenements();

            // Vérification de la réussite du niveau.
            if(jeu.getLevel().estResolut())
            {
                cout << "Niveau " << jeu.getIndiceNiveau() + 1
                     << " réussi !" << endl;

                // Passage au niveau suivant.
                if(!jeu.niveauSuivant())
                {
                    cout << "Bravo ! Tous les niveaux sont terminés !"
                         << endl;

                    fenetre.close();
                    continue;
                }

                // Adaptation de la fenêtre au nouveau niveau.
                configurerFenetre(
                    fenetre,
                    jeu.getLevel(),
                    jeu.getIndiceNiveau() + 1
                );
            }

            // Affichage du niveau.
            fenetre.clear();

            vue.dessiner(
                jeu.getLevel()[jeu.getLevel().getIdCourant()]
            );

            fenetre.display();
        }
    }*/
    catch(const exception& e)
    {
        cerr << "Erreur : " << e.what() << endl;
        return 1;
    }

    return 0;
}
