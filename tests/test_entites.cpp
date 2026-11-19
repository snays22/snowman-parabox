#include <iostream>
#include <vector>
#include "Entite.hpp"

using namespace std;

int nbEchecs = 0;

void verifier(bool cond, const string& msg) {
    cout << (cond ? "[OK]    " : "[ECHEC] ") << msg << endl;
    if (!cond) nbEchecs++;
}

int main() {
    vector<Entite*> items;
    items.push_back(new Joueur(0, 1));
    items.push_back(new Bloc(5, 0));
    items.push_back(new Boite(0, 8, 2));
    items.push_back(new BouleNeige(4, 8, TailleNeige::Moyenne));

    for (size_t i = 0; i < items.size(); i++)
        cout << *items[i] << endl;

    verifier(!items[0]->estPoussable() && !items[0]->estEntrable(), "Joueur : ni poussable ni entrable");
    verifier(items[1]->estPoussable() && !items[1]->estEntrable(), "Bloc : poussable, pas entrable");
    verifier(items[2]->estPoussable() && items[2]->estEntrable(), "Boite : poussable et entrable");
    verifier(items[3]->estPoussable() && !items[3]->estEntrable(), "BouleNeige : poussable, pas entrable");

    for (size_t i = 0; i < items.size(); i++) {
        Entite* c = items[i]->clone();
        verifier(c != items[i] && c->getType() == items[i]->getType(), "clone : nouvel objet, meme type");
        delete c;
    }

    Entite* cb = items[2]->clone();
    Boite* boite = dynamic_cast<Boite*>(cb);
    verifier(boite != nullptr && boite->getIdMondeInterieur() == 2, "clone de Boite conserve l'id du monde");
    delete cb;

    Entite* copie = items[1]->clone();
    copie->setPosition(9, 9);
    verifier(items[1]->getX() == 5 && copie->getX() == 9, "la copie est independante");
    delete copie;

    BouleNeige b(0, 0, TailleNeige::Petite);
    verifier(b.grossir() && b.grossir(), "Petite -> grossir x2");
    verifier(b.getTaille() == TailleNeige::Grande, "taille Grande");
    verifier(!b.grossir(), "grossir sur Grande renvoie false");
    verifier(b.diminuer() && b.diminuer(), "Grande -> diminuer x2");
    verifier(!b.diminuer(), "diminuer sur Petite renvoie false");

    for (size_t i = 0; i < items.size(); i++) delete items[i];

    cout << (nbEchecs == 0 ? "Tous les tests passent." : "Des tests ont echoue.") << endl;
    return nbEchecs == 0 ? 0 : 1;
}