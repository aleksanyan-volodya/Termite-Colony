// Termite.cpp

#include <exception>
#include <iostream>

#include <random>
#include <vector>

using namespace std;

#include "Termite.hpp"
#include "grille.hpp"
#include "coord.hpp"

vector<Termite> liste_de_termites = {};


Termite::Termite(int id, Coord coord) : idT{id}, coordonnee{coord}{
	if (int(liste_de_termites.size()) != id ){
		throw runtime_error("Chaque termite doit être doté d'un id unique!");
	}

	if(coordonnee.getLig()<0 or coordonnee.getLig()>TAILLE_GRILLE or coordonnee.getCol()<0 or coordonnee.getCol()>TAILLE_GRILLE) {
		throw runtime_error("coordonnées non valides!");
	}
}


Termite::Termite(int id, Coord coord, Nids couleur) : idT{id}, coordonnee{coord}, nid{couleur} {
	if (int(liste_de_termites.size()) != id ){
		throw runtime_error("Chaque termite doit être doté d'un id unique!");
	}

	if(coordonnee.getLig()<0 or coordonnee.getLig()>TAILLE_GRILLE or coordonnee.getCol()<0 or coordonnee.getCol()>TAILLE_GRILLE) {
		throw runtime_error("coordonnées non valides!");
	}
}


ostream &operator<<(ostream &out, Termite termite) { //
    switch(termite.nidTermite()){
        case Nids::rouge: out << "\x1b[31m" << termite.directionTermite() << "\x1b[0m";  break;
        case Nids::jaune: out << "\x1b[32m" << termite.directionTermite() << "\x1b[0m";  break;
    }
    return out;
}


Nids Termite::nidTermite() const{
	return nid;
}

Direction Termite::directionTermite() const{
	//Donne la direction vers laquelle est orienté le termite
	return direction;
}

Coord Termite::devantTermite() const{
	//Donne les coordonnée de la case devant le termite.
	return devantCoord(coordonnee, direction);
}

bool Termite::porteBrindille() const{
	//Indique si le termite porte une brindille.
	return brindille;
}

void Termite::tourneADroite(){
	//Le termite effectue un 8e de tour sur sa droite.
	direction=aDroite(direction);}

void Termite::tourneAGauche(){
	//Le termite effectue un 8e de tour sur sa gauche.
	direction=aGauche(direction);}

void Termite::tourneAleat(){
	//Réoriente le termite de façon aléatoire.
	rand()%2 ? tourneAGauche() : tourneADroite();}

bool Termite::laVoieEstLibre(const Grille &g) {
	//indique si la case devantTermite est vide.
	try{
		tourneSurPlace = !g.estVide(devantTermite());
	}
	catch (runtime_error &e) {
		tourneSurPlace = true;
	}

	return !tourneSurPlace;}

bool Termite::brindilleEnFace(const Grille &g) const{
	//Indique si la case devantTermite contient une brindille.
	try {
		return g.contientBrindille(devantTermite());
	}
	catch (runtime_error &e) {
		return false;
	}
}

int Termite::nbVoisinsLibres(const Grille &g) {
	//Renvoie le nombre de cases vides autour du termite.
	int res = 0;
	for(int i=0;i<=7;i++){
		if(laVoieEstLibre(g)){
			res++;
		}
		tourneADroite();
	}
	return res;
}

bool Termite::enferme(const Grille &g){
	for (int i = 0; i <= 7; ++i)
	{
		if (laVoieEstLibre(g)) return false;
		tourneADroite();
	}
	return true;
}

void Termite::avanceTermite(Grille &g){
	try{
		g.enleveTermite(coordonnee);

		coordonnee = devantCoord(coordonnee, direction);

		g.poseTermite(coordonnee, idT);

		// ++probaPoserBrindille;
	}
	catch(runtime_error &e){return;}
}

void Termite::marcheAleatoire(Grille &g){
	// tourne aleatoirement si atteint les bords de la grille
	try{
		if (!enferme(g)){
			// le termite avance tout droit à {PROBA_AVANCER}% des cas
			if ((rand()%100)+1 <= PROBABILITE_AVANCER) avanceTermite(g);
			//Sinon il tourne aleatoirement
			else 								tourneAleat();
		}
	}catch(invalid_argument &e){
		tourneAleat();
	}
}

void Termite::chargeBrindille(Grille &g){
	//Charge le termite d'une brindille.
	//if (!brindille){
		try{
			g.enleveBrindille(devantTermite());
			brindille = true;
  			// probaPoserBrindille = 0;

			//avanceTermite(g);
		}
		catch(invalid_argument &e){return;}
	//}
}

bool Termite::caseMemeNid(Grille &g){
	bool oui = false;
	for(int i=0;i<=7;i++){
		try {
			if (g.couleurBrindille(devantTermite()) == 1+int(nid)) oui = true;
		}
		catch(invalid_argument &e){;}
		tourneADroite();
	}
	return oui;
}

void Termite::dechargeBrindille(Grille &g){
	// décharge le termite de sa brindille.
	//if (brindille){
		try{
			g.poseBrindille(devantTermite(), 1+int(nid));
			brindille = false;
				// probaPoserBrindille = 0;
			tourneSurPlace = true;

		 }
		 catch(invalid_argument &e){return;}
	//}
}

void Termite::chargeOuDechargeBrindille(Grille &g){

	// essaie de charger la brindille
	try {
		if ((rand()%100)<=PROBABILITE_PRENDRE_BRINDILLE)
		chargeBrindille(g);
	}
	catch(runtime_error &e){
		// Sinon essaie de decharger la decharger
		try{
			if ((rand()%100)<=PROBABILITE_POSER_BRINDILLE or
							caseMemeNid(g))
				dechargeBrindille(g);
			
		}
		catch ( runtime_error &e ){return;}
	
	}
}
