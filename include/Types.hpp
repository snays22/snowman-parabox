#pragma once

// direction du joueur
enum Direction {UP, DOWN, LEFT, RIGHT};

//taille des boules de neige qui peut augmenter
enum SnowSize {SMALL =1, MEDIUM=2, LARGE=3};

// les différent type d'entité sur le plateau / dans le monde
enum EntityKind {WALL, PLAYER, BLOCK, BOX, SNOWBALL};
// pour les types de cibles attendu , rond pour une superposition de boules de neige
// carré pour le placement du joueur à unr position exacte
// Any : pour le recouvrement d'une zone par une boite quelconque
enum TargetType {ROUND, SQUARE, ANY};
