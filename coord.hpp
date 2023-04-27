#include <exception>
#include <iostream>
#include <string>
#include <array>

// using namespace std;

#ifndef COORD_HPP
#define COORD_HPP

/*
const float probaTourner = 0.1; // 10%
const int dureeSablier = 6;


*/

const int tailleGrille = 10; // Taille de la grille


class Coord
{
	int col;
	int lig;

	public:
		Coord(int ligne, int colonne);
		int getCol() const { return col; }
		int getLig() const { return lig; }
};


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
	ouest
};

// Affiche une direction
ostream &operator<<(ostream &out, Direction d);

// Renvoie la direction juste gauche
Direction aGauche(Direction d);

// Renvoie la direction juste droite
Direction aDroite(Direction d);

//Renvoie la direction inverse
Direction demi_tour(Direction d);

// Ameliorer ?
Coord devantCoord(Coord coo, Direction d);

//effectue un demi-tour
Coord demi_tour(Coord c, Direction d);


#endif