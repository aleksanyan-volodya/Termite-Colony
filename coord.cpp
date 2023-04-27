#include <exception>
#include <iostream>
#include <string>
#include <array>

using namespace std;

#include "coord.hpp"
#include "grille.hpp"


//Creer Coord
Coord::Coord(int ligne, int colonne) : col{colonne}, lig{ligne} {
   if ( !( (0 <= ligne and ligne <= tailleGrille) && (0 <= colonne and colonne <= tailleGrille) ))
       throw invalid_argument("/!\\ Coordonnée non valide");
}

//Afficher Coord sous forme (lig, col)
ostream &operator<<(ostream &out, Coord z) {
	out << "(" <<
	z.getLig()<<", "<<z.getCol()
		<< ")";

	return out;
}


//Coord==Coord
bool operator==(Coord z, Coord w) {
	return (z.getCol()==w.getCol()) and (z.getLig()==w.getLig());
}


// Affiche une direction
ostream &operator<<(ostream &out, Direction d){
	switch(d){
		case Direction::nordOuest: out << "nordOuest";	break;
		case Direction::nord: 		out << "nord"; 		break;
		case Direction::nordEst: 	out << "nordEst"; 	break;
		case Direction::est: 		out << "est"; 		break;
		case Direction::sudEst: 	out << "sudEst"; 	break;
		case Direction::sud: 		out << "sud"; 		break;
		case Direction::sudOuest: 	out << "sudOuest"; 	break;
		case Direction::ouest: 		out << "ouest"; 	break;
	}

	return out;
}



// Renvoie la direction juste à gauche
Direction aGauche(Direction d){
	return Direction((int(d)+7) %8); // meme chose que faire -1 % 8 en maths
} 

// Renvoie la direction juste à droite
Direction aDroite(Direction d){
	return Direction((int(d)+1) %8);
} 

// Ameliorer ?
Coord devantCoord(Coord coo, Direction d){
	switch(d){
		case Direction::nordOuest: 	return Coord{coo.getLig() + 1, coo.getCol() - 1};
		case Direction::nord: 			return Coord{coo.getLig() + 1, coo.getCol()    };
		case Direction::nordEst: 		return Coord{coo.getLig() + 1, coo.getCol() + 1};
		case Direction::est: 			return Coord{coo.getLig(),     coo.getCol() + 1};
		case Direction::sudEst: 		return Coord{coo.getLig() - 1, coo.getCol() + 1};
		case Direction::sud: 			return Coord{coo.getLig() - 1, coo.getCol()    };
		case Direction::sudOuest: 		return Coord{coo.getLig() - 1, coo.getCol() - 1};
		case Direction::ouest: 			return Coord{coo.getLig(),     coo.getCol() - 1};

		default: throw runtime_error("/!\\ Cette erreur ne doit pas avoir lieu"); // changer apres si besoin
	}
}

// Renvoie la direction inverse
Direction demi_tour(Direction d){
	return Direction((int(d)+4)%8);
}
// catch (invalid_argument &e) {return false;}