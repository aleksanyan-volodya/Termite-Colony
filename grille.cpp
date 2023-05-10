// grille.cpp

#include <exception>
#include <iostream>

using namespace std;


#include "grille.hpp"
#include "coord.hpp"


// Initialise Grille

Grille::Grille(){
	for (int lig = 0; lig < TAILLE_GRILLE; ++lig)
	{
		for (int col = 0; col < TAILLE_GRILLE; ++col)
		{
			Grid[lig][col] = Case();
		}
	}
}


bool Grille::contientTermite(Coord c) const{
	return (Grid[c.getLig()][c.getCol()].numero_termite != -1);
}

bool Grille::contientBrindille(Coord c) const{
	return Grid[c.getLig()][c.getCol()].estBrindille != -1;
}

bool Grille::estVide(Coord c) const{
	return !contientBrindille(c) and !contientTermite(c);
}


void Grille::poseBrindille(Coord c, int couleur){
	if ( !estVide(c) ){
		throw runtime_error ("La case n'est pas vide"); // !!!!!
	}
	Grid[c.getLig()][c.getCol()].estBrindille = couleur;
}

void Grille::enleveBrindille(Coord c){
	if ( !contientBrindille(c) ){
		throw runtime_error ("La case ne contient pas de brandille"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].estBrindille = -1;
}

void Grille::poseTermite(Coord c, int idT){
	if (idT < 0) {return;} // a voir

	if ( !estVide(c) ){
		throw runtime_error ("La case n'est pas vide"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].numero_termite = idT;
}

void Grille::enleveTermite(Coord c){
	if (!contientTermite(c)){
		throw runtime_error ("La case ne contient pas de termite"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].numero_termite = -1;
}


int Grille::numeroTermite(Coord c) const{
	return Grid[c.getLig()][c.getCol()].numero_termite;
}

int Grille::couleurBrindille(Coord c) const{
	return Grid[c.getLig()][c.getCol()].estBrindille;
}


