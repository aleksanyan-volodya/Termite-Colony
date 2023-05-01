// Termite.hpp

#include <exception>
#include <iostream>
#include <random>
#include <vector>

#ifndef TERMITE_HPP
#define TERMITE_HPP

#include "grille.hpp"
#include "coord.hpp"


const int NB_TERMITES = 10;	// nb de termites
const int NB_DEPLACEMENTS = 6;	// nb de déplacements avant de poser/deposer une brindille
const int PROBABILITE_AVANCER = 10;	// probabilite (en %) que le termite avance


class Termite{

	//attributs
	int idT;
	Coord coordonnee;
	Direction direction = (Direction)(rand() % 8);	// changer si lors des tests
	bool brindille = false;
	int probaPoserBrindille = 0; // ce n'est pas vraiment un proba mais je ne sais comment nommer

	bool tourneSurPlace = false; // Pas vraiment utilie pou l'instant
	
	public:
		//Constructeur
		Termite(int id, Coord coord);

		//méthodes
		Direction directionTermite() const; //Donne la direction vers laquelle est orienté le termite
		Coord devantTermite () const; //Donne les coordonnée de la case devant le termite.
		
		bool porteBrindille () const; //Indique si le termite porte une brindille.
		
		void tourneADroite ();	//Le termite effectue un 8e de tour sur sa droite.
		void tourneAGauche ();	//Le termite effectue un 8e de tour sur sa gauche.
		void tourneAleat   ();	//Réoriente le termite de façon aléatoire.
		
		bool brindilleEnFace (const Grille &g) const; //Indique si la case devant contient une brindille.
		bool laVoieEstLibre  (const Grille &g) ; //indique si la case devant est vide.
		int  nbVoisinsLibres (const Grille &g) ; //Renvoie le nombre de cases vides autour du termite
		bool enferme 	 	 (const Grille &g) ; //Renvoie si le termite est enferme, sinon le termite est placé sur le bon chemin
				
		void avanceTermite(Grille &g); //Avance d'une case comme sur une grille normale

		//void avanceTore  (Grille &g); //Avance d'une case comme sur un tore

		void marcheAleatoire (Grille &g);	// Avance d'une case dans une direction aléatoire.
		void chargeBrindille   (Grille &g);	// Charge le termite d'une brindille.
		void dechargeBrindille (Grille &g);	// décharge le termite de sa brindille.

		void chargeOuDechargeBrindille (Grille &g); // Charge/Decharge une bridille};

vector<Termite> liste_de_termites = {};

/*struct Nids{
	vector<Termite> liste_de_termites = {};};*/

#endif