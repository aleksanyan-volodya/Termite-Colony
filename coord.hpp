#include <exception>
#include <iostream>

#ifndef COORD_HPP
#define COORD_HPP

class Coord{
	int col;
	int lig;

	public:
		Coord(int ligne, int colonne);  // Constructeur qui renvoie une erreur
		// Coord(int ligne, int colonne) : col{colonne} lig{ligne} {} //Constructeur qui accepte tout
		int getCol() const { return col; }
		int getLig() const { return lig; }};

//Afficher Coord sous forme (lig, col)
ostream &operator<<(ostream &out, Coord z);

//Coord==Coord
bool operator==(Coord z, Coord w);

enum class Direction{
	nordOuest, 
	nord, 
	nordEst,
	est, 
	sudEst, 
	sud, 
	sudOuest, 
	ouest};

// Affiche une direction
ostream &operator<<(ostream &out, Direction d);

// Renvoie la direction juste gauche
Direction aGauche(Direction d);

// Renvoie la direction juste droite
Direction aDroite(Direction d);

// Optimiser ?
Coord devantCoord(Coord coo, Direction d);

// Renvoie la direction inverse
Direction demi_tour(Direction d);

#endif