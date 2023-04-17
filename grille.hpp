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
	// Case Grid [tailleGrille][tailleGrille];
	
	//Constructeurs
	//Optimser
	Grille();

	// methodes
	void poseBrindille(Coord c);
	void enleveBrindille(Coord c);
	bool contientBrindille(Coord c) const;
	void poseTermite(Coord c, int idT);
	void enleveTermite(Coord c);
	int numeroTermite(Coord c) const;
	bool estVide(Coord c) const;

};

ostream &operator<<(ostream &out, Grille Grid);

#endif