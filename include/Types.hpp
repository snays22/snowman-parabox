#ifndef TYPES_HPP
#define TYPES_HPP

// taille des boules de neige
enum class TailleNeige { Petite = 1, Moyenne = 2, Grande = 3 };

// type concret d'une entité
enum class TypeEntite { Joueur, Bloc, Boite, Boule };

// forme attendue par une cible (extension, pour plus tard)
enum class TypeCible { Rond, Carre, Quelconque };

enum class Sol {Vide, Mur, Cible, Neige};


#endif