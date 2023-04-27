#include <exception>
#include <iostream>
#include <string>
#include <array>

using namespace std;

#include "grille.hpp"
#include "coord.hpp"



// pour avoir la direction d'un termite affiché de manière plus éstetique sur terminale. A voir
// Optionelle
// array<str> dir = {"↖", "↑", "↗", "→", "↘", "↓", "↙", "←"};


// Initialise Grille
// A teser !!!!!!
Grille::Grille(){

	for (int col = 0; col < tailleGrille; ++col)
	{
		for (int lig = 0; lig < tailleGrille; ++lig)
		{
			Grid[lig][col] = Case();
		}
	}
}

// Renvoie si la case contient un termite
bool Grille::contientTermite(Coord c) const{
	return (Grid[c.getLig()][c.getCol()].numero_termite != -1);
}

// Renvoie s'il existe une brandille sur une coordonée donné
bool Grille::contientBrindille(Coord c) const{
	return Grid[c.getLig()][c.getCol()].estBrindille;
}

// Renvoies si la case est vide
bool Grille::estVide(Coord c) const{
	return !contientBrindille(c) and !contientTermite(c);
}



// pose une brindille si la case est vide, sinon renvoies erreur
void Grille::poseBrindille(Coord c){
	if ( !estVide(c) ){
		throw runtime_error ("La case n'est pas vide"); // !!!!!
	}
	Grid[c.getLig()][c.getCol()].estBrindille = true;
}

// Enlève une brandille si la case contient un, sinon renvoie une erreur
void Grille::enleveBrindille(Coord c){
	if ( !contientBrindille(c) ){
		throw runtime_error ("La case ne contient pas de brandille"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].estBrindille = false;
}


// Pose un termite si la case est vide, sinon renvoies une erreur
void Grille::poseTermite(Coord c, int idT){
	if ( !estVide(c) ){
		throw runtime_error ("La case n'est pas vide"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].numero_termite = idT;
}

// Enlève un termite d'une case si la case en contien un, sinon renvoie une erreur
void Grille::enleveTermite(Coord c){
	if (!contientTermite(c)){
		throw runtime_error ("La case ne contient pas de termite"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].numero_termite = -1;
}


// Renvoies l'id du termite sur une case s'il en existe, sinon -1
int Grille::numeroTermite(Coord c) const{
	return Grid[c.getLig()][c.getCol()].numero_termite;
}


ostream &operator<<(ostream &out, Case C) {
	if (contientBrindille(C)){
		out << "¤";
	} 
	else if (contientTermite(C)) {
		out << "T"; 
	} 
	else{
		out << " ";
	}
	return out;
}


ostream &operator<<(ostream &out, Grille G){
	out<<" ";
	for (int i = 0; i < tailleGrille; ++i) {
		out << "___";
	}
	out << endl;

	// cases
	for (int lig = 0; lig < tailleGrille; ++lig) {
		out << "|";
		if (lig + 1 != tailleGrille){
			for (int col = 0; col < tailleGrille; ++col) {
				out << " " << G.Grid[lig][col] << " ";
			}

		}else{ // derniere ligne
			for (int col = 0; col < tailleGrille; ++col) {
				out << "_" << G.Grid[lig][col] << "_";
			}
		}
		out << "|"<<endl;
	}

	return out;
}
