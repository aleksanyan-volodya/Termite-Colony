#include <exception>
#include <iostream>
#include <string>
#include <array>

using namespace std;

#include "grille.hpp"
#include "coord.hpp"



// pour avoir la direction d'un termite affiché de manière plus éstetique su terminale
// Optionelle
array<str> dir = {"↖", "↑", "↗", "→", "↘", "↓", "↙", "←"};

struct Case
{
	char contenu;
	int numero_termite;

	Case() {contenu{" "}, numero_termite{-1}};
	Case(char dans, int idT) {contenu{dans}, numero_termite{idT} };
};




struct Grille
{
	// attribut
	Case Grid [tailleGrille][tailleGrille];

	//Constructeurs
	//Optimser
	Grille();

	// methodes
	void Grille::poseBrindille(Coord c);
	void Grille::enleveBrindille(Coord c);
	bool Grille::contientBrindille(Coord c) const;
	void Grille::poseTermite(Coord c, int idT);
	void Grille::enleveTermite(Coord c);
	int Grille::numéroTermite(Coord c) const;
	bool Grille::estVide(Coord c) const;


};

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


// pose une brindille si la case est vide, sinon renvoies erreur
void Grille::poseBrindille(Coord c){
	if (Grid[c.getLig()][c.getCol()].contenu != " "){
		// throw runtime_error ("La case n'est pas vide"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].contenu = "¤";
}

// Enlève une brandille si la case contient un, sinon renvoie une erreur
void Grille::enleveBrindille(Coord c){
	if (Grid[c.getLig()][c.getCol()].contenu != "¤"){
		// throw runtime_error ("La case ne contient pas de brandille"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].contenu = " ";
}

// Renvoie s'il existe une brandille sur une coordonée donné
bool Grille::contientBrindille(Coord c) const{
	return Grid[c.getLig()][c.getCol()].contenu == "¤";
}

// Pose un termite si la case est vide, sinon renvoies une erreur
void Grille::poseTermite(Coord c, int idT){
	if (Grid[c.getLig()][c.getCol()].contenu != " "){
		// throw runtime_error ("La case n'est pas vide"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].contenu = "T";
	Grid[c.getLig()][c.getCol()].numero_termite = idT;
}

// Enlève un termite d'une case si la case en contien un, sinon renvoie une erreur
void Grille::enleveTermite(Coord c){
	if (Grid[c.getLig()][c.getCol()].contenu != "T"){
		// throw runtime_error ("La case ne contient pas de brandille"); // !!!!!
	}

	Grid[c.getLig()][c.getCol()].contenu = " ";
	Grid[c.getLig()][c.getCol()].numero_termite = -1;
}

// Renvoies l'id du termite sur une case s'il en existe, sinon -1
int Grille::numéroTermite(Coord c) const{
	return Grid[c.getLig()][c.getCol()].numero_termite;
}

// Renvoies si la case est vide
bool Grille::estVide(Coord c) const{
	return Grid[c.getLig()][c.getCol()].contenu == " ";
	
}


ostream &operator<<(ostream &out, Grille Grid){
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
				out << " " << Grid[lig][col] << " ";
			}

		}else{ // derniere ligne
			for (int col = 0; col < tailleGrille; ++col) {
				out << "_" << Grid[lig][col] << "_";
			}
		}
		out << "|"<<endl;
	}

	return out;
}