#ifndef TYPES_HPP
#define TYPES_HPP

// taille des boules de neige
enum class TailleNeige { Petite = 1, Moyenne = 2, Grande = 3 };

// forme attendue par une cible (extension, pour plus tard)
enum class TypeCible { Rond, Carre, Personne };
//c'est la forme d'un objet : jsuis carre, rond, le jouer
enum class FormeObjet {Carre, Rond,Personne};

enum class Sol {Vide, Mur, Neige,Chaud};
// extention on  a sol chaud(fait), les cibles ronde exige 


#endif