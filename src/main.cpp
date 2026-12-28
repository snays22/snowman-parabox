#include <iostream>
#include <exception>
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

#include "Level.hpp"
#include "Vue.hpp"
#include "Controleur.hpp"
#include "Parser.hpp"

static const int TAILLE_CASE = 64;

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
void configurerFenetre(sf::RenderWindow& fenetre, const Level& level, int indiceNiveau)
{
    const Monde& monde = level[level.getIdCourant()];

    fenetre.create(
        sf::VideoMode(
            monde.getNBColonnes() * TAILLE_CASE,
            monde.getNBLignes() * TAILLE_CASE
        ),
        "Snowman Parabox - Niveau " + std::to_string(indiceNiveau)
    );

    fenetre.setFramerateLimit(60);
    centrerFenetre(fenetre);
}

int main()
{
    try
    {
        // Liste des fichiers de niveaux.
        std::vector<std::string> fichiersNiveaux = {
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
            "levels/niveau12.txt"
        };

        // Indice du niveau actuel.
        int indiceNiveau = 0;

        // Vérification de la présence des niveaux.
        if (fichiersNiveaux.empty())
        {
            std::cout << "Aucun niveau disponible." << std::endl;
            return 0;
        }

        // Chargement du premier niveau.
        Level level = Parser::charger(fichiersNiveaux[indiceNiveau]);

        // Création de la fenêtre.
        sf::RenderWindow fenetre;
        configurerFenetre(fenetre, level, indiceNiveau +1);

        // Création de la vue et du contrôleur.
        Vue vue(fenetre);
        Controleur controleur(fenetre, level );

        // Boucle principale du jeu.
        while (fenetre.isOpen())
        {
            // Gestion des événements.
            controleur.traiterEvenements();

            // Vérification de la réussite du niveau.
            if (level.estResolut())
            {
                std::cout << "Niveau " << indiceNiveau + 1
                          << " réussi !" << std::endl;

                indiceNiveau++;
                

                // Vérification de la fin du jeu.
                if (indiceNiveau >= static_cast<int>(fichiersNiveaux.size()))
                {
                    std::cout << "Bravo ! Tous les niveaux sont terminés !"
                              << std::endl;

                    fenetre.close();
                    continue;
                }

                // Chargement du niveau suivant.
                level = Parser::charger(fichiersNiveaux[indiceNiveau]);

                // Adaptation de la fenêtre.
                configurerFenetre(fenetre, level, indiceNiveau +1);
            }

            // Affichage du niveau.
            fenetre.clear();

            vue.dessiner(level[level.getIdCourant()]);

            fenetre.display();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}