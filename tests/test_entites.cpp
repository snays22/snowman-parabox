// Test console : Entite, Case, Monde, Cible (pas de SFML necessaire)
#include <iostream>
#include <stdexcept>
#include "Entite.hpp"
#include "Case.hpp"
#include "Monde.hpp"
#include "Cible.hpp"

using namespace std;

static int nbEchecs = 0;

static void verifie(bool condition, const string& message)
{
    cout << (condition ? "[OK]    " : "[ECHEC] ") << message << endl;
    if (!condition) nbEchecs++;
}

int main()
{
    cout << "=== 1. Construction et affichage (liaison dynamique) ===" << endl;
    Joueur j{Position{1, 1}};
    Bloc bl{Position{2, 2}};
    Boite bo{Position{3, 3}, 42};
    BouleNeige bn{Position{4, 4}, TailleNeige::Petite};

    cout << j << endl << bl << endl << bo << endl << bn << endl;

    cout << "\n=== 2. Proprietes (poussable / entrable) ===" << endl;
    verifie(!j.estPoussable() && !j.estEntrable(), "Joueur : ni poussable ni entrable");
    verifie(bl.estPoussable() && !bl.estEntrable(), "Bloc : poussable, pas entrable");
    verifie(bo.estPoussable() && bo.estEntrable(), "Boite : poussable et entrable");
    verifie(bn.estPoussable() && !bn.estEntrable(), "Boule : poussable, pas entrable");
    verifie(bo.getIdMondeInterieur() == 42, "Boite : idMondeInterieur == 42");

    cout << "\n=== 3. setPosition ===" << endl;
    j.setPosition(5, 6);
    verifie(j.getPosition() == (Position{5, 6}), "Joueur deplace en (5,6)");

    cout << "\n=== 4. Boule de neige : grossir / diminuer ===" << endl;
    verifie(bn.getTaille() == TailleNeige::Petite, "taille initiale Petite");
    bn.grossir();
    verifie(bn.getTaille() == TailleNeige::Moyenne, "apres grossir : Moyenne");
    bn.grossir();
    verifie(bn.getTaille() == TailleNeige::Grande, "apres grossir : Grande");
    try {
        bn.grossir();
        verifie(false, "grossir sur Grande doit lever une exception");
    } catch (const out_of_range& e) {
        verifie(true, string("exception attendue : ") + e.what());
    }
    bn.diminuer();
    bn.diminuer();
    verifie(bn.getTaille() == TailleNeige::Petite, "apres 2 diminuer : Petite");
    try {
        bn.diminuer();
        verifie(false, "diminuer sur Petite doit lever une exception");
    } catch (const out_of_range& e) {
        verifie(true, string("exception attendue : ") + e.what());
    }

    cout << "\n=== 5. clone() polymorphe ===" << endl;
    Entite* original = new Boite(Position{7, 7}, 99);
    Entite* copie = original->clone();
    verifie(copie != original, "le clone est un autre objet");
    verifie(copie->getType() == TypeEntite::Boite, "le clone est bien une Boite");
    verifie(dynamic_cast<Boite*>(copie) != nullptr
            && dynamic_cast<Boite*>(copie)->getIdMondeInterieur() == 99,
            "le clone conserve idMondeInterieur");
    copie->setPosition(0, 0);
    verifie(original->getPosition() == (Position{7, 7}), "modifier le clone ne modifie pas l'original");
    cout << "original : " << *original << endl << "clone    : " << *copie << endl;
    delete original;   // destructeur virtuel : detruit bien une Boite
    delete copie;

    cout << "\n=== 6. Monde et Case ===" << endl;
    Monde m{-1, 0, 5, 4};   // 5 colonnes, 4 lignes
    verifie(m.getNBColonnes() == 5 && m.getNBLignes() == 4, "dimensions 5x4");
    verifie(m.contient(Position{4, 3}), "contient (4,3)");
    verifie(!m.contient(Position{5, 0}), "ne contient pas (5,0)");
    verifie(!m.contient(Position{0, -1}), "ne contient pas (0,-1)");
    verifie(m[Position{0, 0}].estLibre(), "case vide libre au depart");

    m[Position{0, 0}].setSol(Sol::Mur);
    verifie(!m[Position{0, 0}].estLibre(), "un Mur n'est pas libre");

    Entite* e = new Bloc(Position{2, 1});
    m[Position{2, 1}].setEntite(e);
    verifie(m[Position{2, 1}].getEntite() == e, "entite posee sur la case");
    verifie(!m[Position{2, 1}].estLibre(), "case occupee non libre");

    try {
        m[Position{10, 10}];
        verifie(false, "acces hors monde doit lever une exception");
    } catch (const out_of_range& ex) {
        verifie(true, string("exception attendue : ") + ex.what());
    }

    cout << "\n=== 7. Cible::estSatisfaite ===" << endl;
    Cible cCarre{Position{2, 1}, TypeCible::Carre};
    Cible cRond{Position{2, 1}, TypeCible::Rond};
    Cible cQuelconque{Position{2, 1}, TypeCible::Quelconque};
    Cible cVide{Position{3, 2}, TypeCible::Quelconque};
    Cible cHors{Position{9, 9}, TypeCible::Quelconque};

    verifie(cCarre.estSatisfaite(m), "Carre satisfaite par un Bloc");
    verifie(!cRond.estSatisfaite(m), "Rond non satisfaite par un Bloc");
    verifie(cQuelconque.estSatisfaite(m), "Quelconque satisfaite par un Bloc");
    verifie(!cVide.estSatisfaite(m), "case sans entite : non satisfaite");
    verifie(!cHors.estSatisfaite(m), "cible hors monde : non satisfaite");
    // Ce test revele un bug de Cible::getType() (renvoie TypeCible() = Rond) :
    verifie(cCarre.getType() == TypeCible::Carre, "getType() renvoie le type de la cible");

    delete e;   // la Case ne possede pas l'entite : on la libere nous-memes
    m[Position{2, 1}].setEntite(nullptr);

    cout << "\n" << (nbEchecs == 0 ? "Tous les tests passent." : "Des tests ont echoue.")
         << " (echecs : " << nbEchecs << ")" << endl;
    return nbEchecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
