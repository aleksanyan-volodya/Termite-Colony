// Grille.hpp

#include <exception>
#include <iostream>
#include <string>



#ifndef GRILLE_HPP
#define GRILLE_HPP

#include "coord.hpp"

const int TAILLE_GRILLE = 10; // Taille de la grille
const int NB_BRINDILLE = 30;

struct Case{
	int estBrindille; // -1 vide, 0 :blanc, ... : nid
	int numero_termite; // -1 si ce n'est pas un termite

	// Constructeurs
	Case() : estBrindille{-1}, numero_termite{-1} {} // Creation d'une case vide
	Case(int brindille, int idT) : estBrindille{brindille}, numero_termite{idT} {}
};

struct Grille{
	// attribut
	Case Grid[TAILLE_GRILLE][TAILLE_GRILLE];
	
	//Constructeurs
	//Optimser
	Grille();

	// methodes
	// catch the exception and return if Coord is out of range (not finished)
	// bool outOfRange(Coord c) const;

	// Renvoie s'il existe une brandille sur une coordonée donné
	bool contientBrindille(Coord c) const;
	// Renvoie si la case contient un termite
	bool contientTermite(Coord c) const;
	// Renvoies si la case est vide
	bool estVide(Coord c) const;
	
	//void changerCouleur(Coord c, int couleur); // chnage la couleur de la brindille

	// Renvoies l'id du termite sur une case s'il en existe, sinon -1
	int numeroTermite(Coord c) const;

	// Renvoies l'id du termite sur une case s'il en existe, sinon -1
	int couleurBrindille(Coord c) const;
	// Enlève une brandille si la case contient un, sinon renvoie une erreur
	void enleveBrindille(Coord c);
	// pose une brindille en fonction de ca couleur si la case est vide, sinon renvoies erreur
	void poseBrindille(Coord c, int couleur);
	
	// Enlève un termite d'une case si la case en contien un, sinon renvoie une erreur
	void enleveTermite(Coord c);
	// Pose un termite si la case est vide, sinon renvoies une erreur
	void poseTermite(Coord c, int idT);
	string afficherBrindille(Coord c) const;

};





#endif