#include <exception>
#include <iostream>
#include <string>
#include <array>

using namespace std;

#include "coord.hpp"
#include "grille.hpp"

int tailleGrille = 10; // Taille de la grille


class Coord
{
	int lig;
	int col;

	public:
		Coord(int ligne, int colonne);
		int getCol() const { return col; }
		int getLig() const { return lig; }
};

//Creer Coord
Coord::Coord(int ligne, int colonne) : col{colonne}, lig{ligne} {
   if ( !( (0 <= ligne and ligne <= tailleGrille) && (0 <= colonne and colonne <= tailleGrille) ))
       throw invalid_argument("/!\\ Coordonnée non valide");
}

//Afficher Coord sous forme (lig, col)
ostream &operator<<(ostream &out, Coord z) {
	out << "(" <<
	z.getLig()<<","<<z.getCol()
		<< ")";

	return out;
}

//Coord==Coord
bool operator==(Coord z, Coord w) {
	return (z.getCol()==w.getCol()) and (z.getLig()==w.getLig());
}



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
ostream &operator<<(ostream &out, Direction d){
	switch(d){
		case nordOuest: out<< "nordOuest" ;break;
		case nord: out << "nord"; break;
		case nordEst: out << "nordEst"; break;
		case est: out << "est"; break;
		case sudEst: out << "sudEst"; break;
		case sud: out << "sud"; break;
		case sudOuest: out << "sudOuest"; break;
		case ouest: out << "ouest"; break;
	}

	return out;
}



// Renvoie la direction juste gauche
Direction aGauche(Direction d){
	return Direction[(int(d)-1) %8]
} 

// Renvoie la direction juste droite
Direction aDroite(Direction d){
	return Direction[(int(d)+1) %8]
} 

// Ameliorer ?
Coord devantCoord(Coord coo, Direction d){
	switch(d){
		case nordOuest: Coord devant{coo.getLig + 1, coo.getCol - 1} ;break;
		case nord: 		Coord devant{coo.getLig + 1, coo.getCol    }; break;
		case nordEst: 	Coord devant{coo.getLig + 1, coo.getCol + 1}; break;
		case est: 		Coord devant{coo.getLig,     coo.getCol + 1}; break;
		case sudEst: 	Coord devant{coo.getLig - 1, coo.getCol + 1}; break;
		case sud: 		Coord devant{coo.getLig - 1, coo.getCol    }; break;
		case sudOuest: 	Coord devant{coo.getLig - 1, coo.getCol - 1}; break;
		case ouest: 	Coord devant{coo.getLig,     coo.getCol - 1}; break;
	}

	return devant;
}









