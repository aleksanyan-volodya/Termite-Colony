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
	bool estBrandille; // le contenu d'une case est {'T' : termite, '¤' : brandille, ' ' : vide}
	int numero_termite; // -1 si ce n'est pas un termite

	Case() estBrindille{false}, numero_termite{-1} : {};
	Case(bool brindille, int idT) {estBrindille{brindille}, numero_termite{idT} };
};


struct Grille
{
	// attribut
	array<array<Case, tailleGrille>, tailleGrille> Grid;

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

ostream &operator<<(ostream &out, Grille Grid);

#endif