#include "Parser.hpp"
#include <sstream>

using namespace std;

static Direction lireDirection(const string& texte) {
    if (texte == "Haut")   return Direction::Haut;
    if (texte == "Bas")    return Direction::Bas;
    if (texte == "Gauche") return Direction::Gauche;
    if (texte == "Droite") return Direction::Droite;

    throw runtime_error("Direction inconnue : " + texte);
}

static bool estMotCle(const string& ligne) {
    return ligne == "fin" || ligne.rfind("boite ", 0) == 0;
}

Parser::Parser(const string& nom)
    : fichier{nom}, nomFichier{nom}, numLigne{0}, prochainId{0}
{
    if (!fichier.is_open())
        throw runtime_error("Impossible d'ouvrir le fichier : " + nom);
}

Level Parser::charger(const string& nomFichier) {
    Parser p{nomFichier};
    return p.lire();
}

runtime_error Parser::erreur(const string& message) const {
    return runtime_error(nomFichier + ":" + to_string(numLigne) + " : " + message);
}

bool Parser::lireLigne(string& ligne) {
    while (getline(fichier, ligne)) {
        numLigne++;

        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back(); // fichiers Windows

        if (!ligne.empty())
            return true;
    }

    return false;
}

Level Parser::lire() {
    lireEntete();

    string ligne;

    while (lireLigne(ligne)) {
        if (ligne == "finniveau") {
            try {
                return builder.build();
            }
            catch (const exception& e) {
                throw erreur(e.what());
            }
        }

        istringstream iss{ligne};
        string mot;
        int idParent;

        if (!(iss >> mot >> idParent) || mot != "monde")
            throw erreur("'monde <idParent>' attendu");

        lireMonde(idParent);
    }

    throw erreur("'finniveau' manquant");
}

void Parser::lireEntete() {
    string ligne;

    if (!lireLigne(ligne))
        throw erreur("fichier vide");

    istringstream iss{ligne};
    string mot;
    int numero;

    if (!(iss >> mot >> numero) || mot != "niveau" || numero < 0)
        throw erreur("entête 'niveau <n>' invalide");
}

void Parser::lireMonde(int idParent) {
    // 1. La grille, jusqu'au premier mot-clé.
    vector<string> grille;
    string ligne;

    bool ok = lireLigne(ligne);

    while (ok && !estMotCle(ligne)) {
        grille.push_back(ligne);
        ok = lireLigne(ligne);
    }

    int idMonde = creerMonde(idParent, grille);

    // 2. Les instructions, jusqu'à "fin".
    while (ok && ligne != "fin") {
        lireBoite(idMonde, ligne);
        ok = lireLigne(ligne);
    }

    if (!ok)
        throw erreur("monde non terminé ('fin' manquant)");
}

int Parser::creerMonde(int idParent, const vector<string>& grille) {
    if (grille.empty())
        throw erreur("grille vide");

    int lignes = static_cast<int>(grille.size());
    int colonnes = static_cast<int>(grille[0].size());

    for (const string& l : grille) {
        if (static_cast<int>(l.size()) != colonnes)
            throw erreur("les lignes de la grille n'ont pas la même longueur");
    }

    int idMonde = prochainId++;

    builder.addMonde(idParent, colonnes + 2, lignes + 2);

    for (int y = 0; y < lignes; y++) {
        for (int x = 0; x < colonnes; x++) {
            placerSymbole(idMonde, grille[y][x], Position{x + 1, y + 1});
        }
    }

    ajouterCadre(idMonde, colonnes + 2, lignes + 2);

    return idMonde;
}

void Parser::placerSymbole(int idMonde, char symbole, const Position& pos) {
    switch (symbole) {
        case '.': break;
        case '#': builder.addMur(idMonde, pos); break;
        case 'N': builder.addNeige(idMonde, pos); break;
        case 'H': builder.addChaud(idMonde, pos); break;
        case '@': builder.addJoueur(idMonde, pos); break;
        case 'B': builder.addBloc(idMonde, pos); break;

        case '1':
            builder.addBouleDeNeige(idMonde, pos, TailleNeige::Petite);
            break;

        case '2':
            builder.addBouleDeNeige(idMonde, pos, TailleNeige::Moyenne);
            break;

        case '3':
            builder.addBouleDeNeige(idMonde, pos, TailleNeige::Grande);
            break;

        case 'R': builder.addCible(idMonde, pos, TypeCible::Rond); break;
        case 'C': builder.addCible(idMonde, pos, TypeCible::Carre); break;
        case 'P': builder.addCible(idMonde, pos, TypeCible::Personne); break;

        default:
            throw erreur(string("symbole inconnu : '") + symbole + "'");
    }
}

void Parser::ajouterCadre(int idMonde, int colonnes, int lignes) {
    for (int x = 0; x < colonnes; x++) {
        builder.addMur(idMonde, Position{x, 0});
        builder.addMur(idMonde, Position{x, lignes - 1});
    }

    for (int y = 1; y < lignes - 1; y++) {
        builder.addMur(idMonde, Position{0, y});
        builder.addMur(idMonde, Position{colonnes - 1, y});
    }
}

void Parser::lireBoite(int idMonde, const string& ligne) {
    istringstream iss{ligne};

    string mot, orientation;
    int x, y, idInterieur;

    if (!(iss >> mot >> x >> y >> idInterieur >> orientation) || mot != "boite")
        throw erreur("usage : boite <x> <y> <idMondeInterieur> <direction>");

    Direction direction;

    try {
        direction = lireDirection(orientation);
    }
    catch (const exception& e) {
        throw erreur(e.what());
    }

    builder.addBoite(idMonde, Position{x + 1, y + 1}, idInterieur, direction);
}