#include "Parser.hpp"
#include "LevelBuilder.hpp"
#include "Direction.hpp"
#include "Level.hpp"

#include <stdexcept>
#include <sstream>
#include <fstream>


using namespace std;


static void ajouterCadre(LevelBuilder & builder, int idMonde, int colonnes, int lignes ){
    for(int x =0; x < colonnes; x++){
        builder.addMur(idMonde, Position{x,0});
        builder.addMur(idMonde, Position{x, lignes-1});
    }
    for(int y = 1 ; y < lignes -1; y++){
        builder.addMur(idMonde, Position{0, y});
        builder.addMur(idMonde, Position{colonnes - 1, y});
    }
}

static void lireSymbole(LevelBuilder& builder, int idMonde, char symbole, int x, int y){
    Position pos{x+1, y+1};

    switch (symbole)
    {
        case '.' :
            break;
        case '#' :
            builder.addMur(idMonde, pos);
            break;
        case '@':
            builder.addJoueur(idMonde, pos);
            break;
        case 'B' :
            builder.addBloc(idMonde, pos);
            break;
        case 'N':
            builder.addNeige(idMonde, pos);
            break;
        case '1' : builder.addBouleDeNeige(idMonde, pos, static_cast<TailleNeige>(0));
            break;
        case '2':
            builder.addBouleDeNeige(idMonde, pos, static_cast<TailleNeige>(1));
            break;
        case '3' : 
            builder.addBouleDeNeige(idMonde, pos, static_cast<TailleNeige>(2));
            break;
        case 'C' :
            builder.addCible(idMonde, pos, static_cast<TypeCible>(0));
            break;
        case 'H' : 
            builder.addChaud(idMonde, pos);
            break;
        default:
            throw runtime_error("Symbole inconnu dans la grille");
    }
}


static Direction lireDirection(const std::string& texte){
    if(texte == "Haut") return Direction::Haut;
    if(texte == "Bas") return Direction::Bas;
    if(texte == "Gauche") return Direction::Gauche;
    if(texte == "Droite") return Direction::Droite;

    throw runtime_error("Direction inconnu : " + texte);
}


Level* Parser::parser(const string& nomFicher) const {
    ifstream fichier(nomFicher);
    if(!fichier.is_open()){
        throw runtime_error("Impossible d'ouvrir le fichier : "+ nomFicher);
    }
    string ligne;

    //lecture de l'entete

    if(!getline(fichier, ligne))
        throw runtime_error("Fichier de niveau vide");

    //Lecture du fichier
    istringstream entete(ligne); // sert a découpé une ligne en mot
    string mot;
    int numNiveau;

    entete >> mot >> numNiveau;

    if(mot != "niveau" || entete.fail()|| numNiveau < 0){
        throw runtime_error("Entete de niveau invalide");
    }

    LevelBuilder builder;

    int prochainId = 0;
    bool niveauTermine = false;

    while(getline(fichier, ligne)){
        //ignorer les lignes vides
        if(ligne.empty()) continue;

        istringstream lecture(ligne);
        string instruction;
        lecture >> instruction; // comme un cin

        if(instruction == "finniveau"){
            niveauTermine = true;
            break;
        }

        if(instruction != "monde"){
            throw runtime_error("insctruction inattendue : "+ instruction);
        }

        int idParent;
        if(!(lecture >> idParent))
            throw runtime_error("Id Parent manquant.");

        //Lecture de la grille du monde

        vector<string> grille;
        vector<string> instructions;

        bool debutInstruction = false;
        bool mondeTernime = false;

        while (getline(fichier, ligne)){
            if(ligne.empty()) continue;

            if(ligne == "fin"){
                mondeTernime = true;
                break;
            }

            //les instructions commencent par un mot clé
            if(ligne.rfind("boite ", 0) ==0){
                debutInstruction = true;
            }

            if(debutInstruction) 
                instructions.push_back(ligne);
            else grille.push_back(ligne);
        }

        if(!mondeTernime)
            throw runtime_error("monde non terminé");
        
        if(grille.empty())
            throw runtime_error("grille vide");
        
        int lignes = static_cast<int>(grille.size());
        int colonnes = static_cast<int>(grille[0].size());

        if(colonnes == 0)
            throw runtime_error("grille de largeur nulle");

        //vérifier que la grille est rectangulaire ou carré ( que toutes les lignes soit de meme longueur et les colonnes aussi)
        for (const string& ligneGrille : grille)
        {
            if (static_cast<int>(ligneGrille.size()) != colonnes)
                throw runtime_error("les lignes de la grille ont des tailles différentes");                
        }
        //le cadre aggrandit la grille
        builder.addMonde(idParent, colonnes+2, lignes+2);

        int idMonde = prochainId;

        //Lecture des caracteres de la grille

        for ( int y= 0; y < lignes; y++)
        {
            for(int x =0; x < colonnes; x++){
                lireSymbole(builder, idMonde, grille[y][x], x, y);
            }
        }

        //ajout du cadre de mur

        ajouterCadre(builder,idMonde, colonnes+2, lignes+2);

        // Lectures des instructions supplémentaires 

        for(const string& instructionLigne : instructions){
            istringstream instructionLecture(instructionLigne);

            string type;
            instructionLecture >> type;

            if(type =="boite"){
                int x, y, idInterieur;
                string orientation;

                if (!(instructionLecture >> x >> y >> idInterieur >> orientation)){
                    throw runtime_error("Instruction boite invalide");
                }

                builder.addBoite(idMonde, Position{x+1, y+1}, idInterieur, lireDirection(orientation));
                
            } else {
                throw runtime_error("instruction inconnue : " + type);
            }

            prochainId++;
        }

       
    }

     if(!niveauTermine)
            throw runtime_error("Fin du niveau manquant");

        
        //construction du niveau
        Level resultat = builder.build();

        return new Level(resultat);
}