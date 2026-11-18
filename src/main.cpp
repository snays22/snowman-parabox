#include <iostream>
#include <vector>
#include "Entity.hpp"

using namespace std;

int nbEchecs = 0;

void check(bool cond, const string& msg) {
    cout << (cond ? "[OK]    " : "[ECHEC] ") << msg << endl;
    if (!cond) nbEchecs++;
}

int main() {
    // Test 1 : affichage polymorphe
    cout << "--- Test 1 : affichage ---" << endl;
    vector<Entity*> items;
    items.push_back(new Wall(0, 0));
    items.push_back(new Player(0, 1));
    items.push_back(new Block(5, 0));
    items.push_back(new Box(0, 80, 2));
    items.push_back(new Snowball(4, 8, MEDIUM));

    for (size_t i = 0; i < items.size(); i++){
        cout << *items[i] << endl;
    }

    check(!items[0]->isPushable() && !items[0]->isEnterable(), "Wall : ni poussable ni enterable");
    check(!items[1]->isPushable() && !items[1]->isEnterable(), "Player : ni poussable ni enterable");
    check(items[2]->isPushable() && !items[2]->isEnterable(), "Block : poussable, pas enterable");
    check(items[3]->isPushable() && items[3]->isEnterable(), "Box : poussable et enterable");
    check(items[4]->isPushable() && !items[4]->isEnterable(), "Snowball : poussable, pas enterable");

    // Test 2 : clone() 
    cout << "--- Test 2 : clone ---" << endl;
    for (size_t i = 0; i < items.size(); i++) {
        Entity* c = items[i]->clone();
        check(c != items[i] && c->kind() == items[i]->kind(), "clone : nouvel objet, meme kind");
        delete c;
    }
    Entity* cb = items[3]->clone();
    Box* box = dynamic_cast<Box*>(cb);
    check(box != nullptr && box->getInnerWorldId() == 2, "clone de Box conserve innerWorldId");
    delete cb;

    // Test 3 : independance de la copie
    cout << "--- Test 3 : independance ---" << endl;
    Entity* orig = items[2];
    Entity* copie = orig->clone();
    copie->setPosition(9, 9);
    check(orig->getX() == 5 && copie->getX() == 9, "modifier la copie ne touche pas l'original");
    delete copie;

    // Test 4 : Snowball grow / shrink avec codes de retour
    cout << "--- Test 4 : grow / shrink ---" << endl;
    Snowball s(0, 0, SMALL);
    check(s.grow() && s.grow(), "SMALL -> grow x2 reussit");
    check(s.getSize() == LARGE, "taille LARGE");
    check(!s.grow(), "grow sur LARGE renvoie false");
    check(s.getSize() == LARGE, "taille inchangee apres grow refuse");
    check(s.shrink() && s.shrink(), "LARGE -> shrink x2 reussit");
    check(s.getSize() == SMALL, "taille SMALL");
    check(!s.shrink(), "shrink sur SMALL renvoie false");

    // Nettoyage : destructeur virtuel via Entity*
    for (size_t i = 0; i < items.size(); i++) delete items[i];

    cout << (nbEchecs == 0 ? "Tous les tests passent." : "Des tests ont echoue.") << endl;
    return nbEchecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}