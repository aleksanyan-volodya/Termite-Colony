#include <exception>
#include <iostream>
#include <string>
#include <array>

// using namespace std;
#ifndef GRILLE_HPP
#define GRILLE_HPP

#include "coord.hpp"


struct Case
{
	bool estBrindille; // le contenu d'une case est {'T' : termite, '¤' : brandille, ' ' : vide}
	int numero_termite; // -1 si ce n'est pas un termite

	Case() : estBrindille{false}, numero_termite{-1} {}
	Case(bool brindille, int idT) : estBrindille{brindille}, numero_termite{idT} {}
};
// affiche une cse
ostream &operator<<(ostream &out, Case C);



struct Grille
{
	// attribut
	array<array<Case, tailleGrille>, tailleGrille> Grid;
	
	//Constructeurs
	//Optimser
	Grille();

	// methodes
	bool contientBrindille(Coord c) const;
	bool contientTermite(Coord c) const;
	bool estVide(Coord c) const;
	
	int numeroTermite(Coord c) const;

	void poseBrindille(Coord c);
	void enleveBrindille(Coord c);
	
	void poseTermite(Coord c, int idT);
	void enleveTermite(Coord c);

};

ostream &operator<<(ostream &out, Grille Grid);

#endif