// Test console : Level, LevelBuilder, Passage (pas de SFML necessaire)
#include <iostream>
#include <stdexcept>
#include <string>
#include "Entite.hpp"
#include "Monde.hpp"
#include "Cible.hpp"
#include "Level.hpp"
#include "LevelBuilder.hpp"

using namespace std;

static int nbEchecs = 0;

static void verifie(bool condition, const string& message)
{
    cout << (condition ? "[OK]    " : "[ECHEC] ") << message << endl;
    if (!condition) nbEchecs++;
}

// Verifie qu'une instruction leve une exception du type donne.
// Une exception d'un autre type remonte jusqu'a executer().
#define ATTEND_EXCEPTION(instruction, TypeException, message)              \
    do {                                                                   \
        bool leve = false;                                                 \
        try { instruction; } catch (const TypeException&) { leve = true; } \
        verifie(leve, message);                                            \
    } while (0)

// Niveau de reference :
//  - monde 0 (racine) : 7 colonnes x 5 lignes (volontairement NON carre)
//      neige en (4,1), cible Carre en (5,2) laissee vide,
//      joueur (1,1), bloc (2,2), boite (3,3) vers le monde 1
//  - monde 1 (interieur de la boite) : 5x5, une petite boule en (1,1)
static Level construireNiveau()
{
    LevelBuilder b;
    b.addMonde(-1, 7, 5) // monde 0
     .addMonde(0, 5, 5) // monde 1
     .addNeige(0, Position{4, 1})
     .addCible(0, Position{5, 2}, TypeCible::Carre)
     .addJoueur(0, Position{1, 1})
     .addBloc(0, Position{2, 2})
     .addBoite(0, Position{3, 3}, 1)
     .addBouleDeNeige(1, Position{1, 1}, TailleNeige::Petite);
    return b.build();
}

static void testConstruction()
{
    Level l = construireNiveau();

    verifie(l.size() == 2, "le niveau contient 2 mondes");
    verifie(l.getIdCourant() == 0, "monde courant = racine (0)");
    verifie(l.idValide(0) && l.idValide(1), "ids 0 et 1 valides");
    verifie(!l.idValide(2) && !l.idValide(-1), "ids 2 et -1 invalides");

    verifie(l[0].getId() == 0 && l[0].getIdParent() == -1, "monde 0 : id 0, parent -1");
    verifie(l[1].getId() == 1 && l[1].getIdParent() == 0, "monde 1 : id 1, parent 0");
    verifie(l[0].getNBColonnes() == 7 && l[0].getNBLignes() == 5, "monde 0 : 7x5");
    verifie(l[1].getNBColonnes() == 5 && l[1].getNBLignes() == 5, "monde 1 : 5x5");

    Entite* joueur = l[0][Position{1, 1}].getEntite();
    verifie(joueur != nullptr && joueur->getType() == TypeEntite::Joueur, "joueur en (1,1)");

    Entite* bloc = l[0][Position{2, 2}].getEntite();
    verifie(bloc != nullptr && bloc->getType() == TypeEntite::Bloc, "bloc en (2,2)");

    Boite* boite = dynamic_cast<Boite*>(l[0][Position{3, 3}].getEntite());
    verifie(boite != nullptr && boite->getIdMondeInterieur() == 1, "boite en (3,3) vers le monde 1");

    BouleNeige* boule = dynamic_cast<BouleNeige*>(l[1][Position{1, 1}].getEntite());
    verifie(boule != nullptr && boule->getTaille() == TailleNeige::Petite,
            "petite boule en (1,1) dans le monde 1");

    verifie(l[0][Position{4, 1}].getSol() == Sol::Neige, "sol Neige en (4,1)");
    verifie(l[0][Position{5, 2}].getSol() == Sol::Cible, "sol Cible en (5,2)");
}

static void testErreursBuilder()
{
    {
        LevelBuilder b;
        ATTEND_EXCEPTION(b.build(), logic_error, "build sans monde : logic_error");
    }
    {
        LevelBuilder b;
        b.addMonde(0, 3, 3);   // pas de racine : aucun monde courant
        ATTEND_EXCEPTION(b.build(), logic_error, "build sans racine (monde courant inconnu) : logic_error");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 3, 3).addMonde(7, 3, 3);
        ATTEND_EXCEPTION(b.build(), logic_error, "build avec parent inconnu : logic_error");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 3, 3).addBoite(0, Position{1, 1}, 5);
        ATTEND_EXCEPTION(b.build(), logic_error, "build avec boite vers monde inexistant : logic_error");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 3, 3);
        ATTEND_EXCEPTION(b.addBloc(9, Position{0, 0}), invalid_argument, "addBloc dans monde inconnu : invalid_argument");
        ATTEND_EXCEPTION(b.addJoueur(9, Position{0, 0}), invalid_argument, "addJoueur dans monde inconnu : invalid_argument");
        ATTEND_EXCEPTION(b.addNeige(9, Position{0, 0}), invalid_argument, "addNeige dans monde inconnu : invalid_argument");
        ATTEND_EXCEPTION(b.addCible(9, Position{0, 0}, TypeCible::Rond), invalid_argument, "addCible dans monde inconnu : invalid_argument");
        ATTEND_EXCEPTION(b.setMondeCourant(9), invalid_argument, "setMondeCourant(9) : invalid_argument");
        // Position hors du monde : Monde::operator[] leve out_of_range
        // (attention : l'entite creee fuit dans ce cas, voir valgrind)
        ATTEND_EXCEPTION(b.addBloc(0, Position{50, 50}), out_of_range, "addBloc hors du monde : out_of_range");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 3, 3);
        Level l = b.build();
        ATTEND_EXCEPTION(b.build(), logic_error, "second build apres transfert des mondes : logic_error");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 3, 3).addMonde(0, 3, 3).setMondeCourant(1);
        Level l = b.build();
        verifie(l.getIdCourant() == 1, "setMondeCourant(1) est pris en compte par build");
    }
}

static void testAcces()
{
    Level l = construireNiveau();
    const Level& cl = l;
    ATTEND_EXCEPTION((void)l[2], out_of_range, "operator[](2) : out_of_range");
    ATTEND_EXCEPTION((void)l[-1], out_of_range, "operator[](-1) : out_of_range");
    ATTEND_EXCEPTION((void)cl[2], out_of_range, "operator[](2) const : out_of_range");
    verifie(&cl[1] == &l[1], "versions const et non const donnent le meme monde");
    verifie(&l.getMonde(1) == &l[1], "getMonde(1) == operator[](1)");
}

static void testEntrees()
{
    Level l = construireNiveau();

    verifie(l.getIdCourant() == 0, "depart dans le monde racine (0)");

    l.entrer(Position{3, 3}, 1);
    verifie(l.getIdCourant() == 1, "entrer dans la boite : monde courant = 1");

    l.setIdCourant(0);
    verifie(l.getIdCourant() == 0, "setIdCourant(0) : retour explicite au monde racine");
}

static void testCopieProfonde()
{
    Level l = construireNiveau();
    verifie(!l.estResolut(), "niveau de reference non resolu (cible vide)");

    Level copie(l);
    verifie(copie.size() == l.size(), "copie : meme nombre de mondes");
    verifie(copie.getIdCourant() == l.getIdCourant(), "copie : meme monde courant");
    verifie(&copie[0] != &l[0] && &copie[1] != &l[1], "copie : objets Monde distincts");
    verifie(copie[0].getId() == 0 && copie[1].getIdParent() == 0, "copie : ids et parents conserves");

    // independance des sols
    copie[0][Position{1, 3}].setSol(Sol::Mur);
    verifie(l[0][Position{1, 3}].getSol() == Sol::Vide, "copie : modifier un sol ne touche pas l'original");

    // independance des entites (copie PROFONDE)
    Entite* eo = l[0][Position{2, 2}].getEntite();
    Entite* ec = copie[0][Position{2, 2}].getEntite();
    verifie(eo != nullptr && ec != nullptr && eo != ec, "copie : les entites sont dupliquees, pas partagees");

    // les objectifs doivent etre copies
    verifie(copie.estResolut() == l.estResolut(), "copie : memes objectifs (estResolut identique)");

}

static void testAffectation()
{
    Level a = construireNiveau();
    a.setIdCourant(1);

    LevelBuilder b2;
    b2.addMonde(-1, 3, 3);
    Level c = b2.build();
    verifie(c.size() == 1, "niveau cible de l'affectation : 1 monde");

    c = a;
    verifie(c.size() == 2, "affectation : 2 mondes");
    verifie(c.getIdCourant() == 1, "affectation : monde courant copie");
    verifie(&c[0] != &a[0], "affectation : mondes distincts");

    verifie(c.getIdCourant() == 1, "affectation : monde courant copie");
    verifie(a.getIdCourant() == 1, "affectation : l'original est inchange");

    Level& ref = a;
    a = ref;   // auto-affectation
    verifie(a.size() == 2 && a.getIdCourant() == 1, "auto-affectation sans effet");
}

static void testResolution()
{
    {
        LevelBuilder b;
        b.addMonde(-1, 5, 5)
         .addCible(0, Position{2, 2}, TypeCible::Carre)
         .addCible(0, Position{3, 3}, TypeCible::Rond)
         .addBloc(0, Position{2, 2})
         .addBouleDeNeige(0, Position{3, 3}, TailleNeige::Moyenne);
        Level l = b.build();
        verifie(l.estResolut(), "2 cibles satisfaites (bloc sur Carre, boule sur Rond) : resolu");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 5, 5)
         .addCible(0, Position{2, 2}, TypeCible::Carre)
         .addBouleDeNeige(0, Position{2, 2}, TailleNeige::Petite);
        Level l = b.build();
        verifie(!l.estResolut(), "boule sur cible Carre : non resolu");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 5, 5).addCible(0, Position{2, 2}, TypeCible::Quelconque);
        Level l = b.build();
        verifie(!l.estResolut(), "cible vide : non resolu");
    }
    {
        // une cible dans le monde interieur reste non satisfaite alors que celle de la racine l'est
        LevelBuilder b;
        b.addMonde(-1, 5, 5)
         .addMonde(0, 5, 5)
         .addCible(0, Position{1, 1}, TypeCible::Carre)
         .addBloc(0, Position{1, 1})
         .addBoite(0, Position{3, 3}, 1)
         .addCible(1, Position{2, 2}, TypeCible::Rond);
        Level l = b.build();
        verifie(!l.estResolut(), "cible non satisfaite dans le monde interieur : non resolu");
    }
    {
        LevelBuilder b;
        b.addMonde(-1, 5, 5)
         .addMonde(0, 5, 5)
         .addCible(0, Position{1, 1}, TypeCible::Carre)
         .addBloc(0, Position{1, 1})
         .addBoite(0, Position{3, 3}, 1)
         .addCible(1, Position{2, 2}, TypeCible::Rond)
         .addBouleDeNeige(1, Position{2, 2}, TailleNeige::Grande);
        Level l = b.build();
        verifie(l.estResolut(), "cibles satisfaites dans les deux mondes : resolu");
    }
}

static void executer(const string& nom, void (*test)())
{
    cout << "\n=== " << nom << " ===" << endl;
    try {
        test();
    } catch (const exception& e) {
        verifie(false, string("exception inattendue : ") + e.what());
    }
}

int main()
{
    executer("1. Construction via LevelBuilder", testConstruction);
    executer("2. Erreurs du builder", testErreursBuilder);
    executer("3. Acces aux mondes", testAcces);
    executer("4. Entree dans un monde", testEntrees);
    executer("5. Copie profonde", testCopieProfonde);
    executer("6. Affectation", testAffectation);
    executer("7. Resolution du niveau", testResolution);

    cout << "\n" << (nbEchecs == 0 ? "Tous les tests passent." : "Des tests ont echoue.")
         << " (echecs : " << nbEchecs << ")" << endl;
    return nbEchecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
