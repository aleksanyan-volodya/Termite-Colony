// main.cpp

#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include <stdlib.h>
#include <unistd.h>

using namespace std;

#include "coord.hpp"
#include "grille.hpp"
#include "Termite.hpp"
#include "Termite.cpp"



// Affichage de grille
ostream &operator<<(ostream &out, Grille grille){
    // debut premiere ligne
    system("clear");
    out<<"\033[H";

    //out<<"\033[47m";
    out<< " ";
    for (int i = 0; i < TAILLE_GRILLE; ++i) {
        out << "___";
    }
    out << endl;
    // fin premiere ligne

    // cases du grille
    for (int lig = 0; lig < TAILLE_GRILLE; ++lig) {
        
        out << "|"; // mur gauche

        if (lig + 1 != TAILLE_GRILLE){
            for (int col = 0; col < TAILLE_GRILLE; ++col) {

                out << " "; // on met un espace pour faire beau

                // termites
                if (grille.contientTermite({lig,col}) ){
                    out << liste_de_termites[grille.Grid[lig][col].numero_termite];
                }
                // brindilles
                else if (grille.contientBrindille({lig,col})){
                    out << grille.afficherBrindille({lig,col}); //
                }
                // vide
                else{
                    out << " ";
                }

                out << " "; // on met un espace pour faire beau
            }

        }else{ // derniere ligne
            for (int col = 0; col < TAILLE_GRILLE; ++col) {
                
                out << "_"; // mur d'en bas

                // termites
                if (grille.contientTermite({lig,col}) ){
                    out << liste_de_termites[grille.Grid[lig][col].numero_termite];
                }
                // brindilles
                else if (grille.contientBrindille({lig,col})){
                    out << grille.afficherBrindille({lig,col}); //
                }
                // vide
                else{
                    out << "_";
                }

                out << "_"; // mur d'en bas
            }
        }

        out << "||"<<endl; // mur de droite
    }
    //out << "\033[m";
    return out;
}

// Genere les termites
void generationTermites(Grille &grille){

  int col;
  int lig;
  
  //Trouve une case vide dans la grille
  for (int i = 0; i < NB_TERMITES; ++i){
    do {
      col = rand()%TAILLE_GRILLE;
      lig = rand()%TAILLE_GRILLE;
    } while(!grille.estVide({lig, col}));

    //Place le termite dans la bonne case
    grille.Grid[lig][col].numero_termite = i;

    // Stock le termite dans le vecteur
    liste_de_termites.push_back(Termite(i, {lig, col}));
    // à mettre non-random après
  }
}

// Genere les brandilles dans la grille
void generationBrindille(Grille &grille){

  int lig;
  int col;
  
  //Trouve une case vide dans la grille
  for (int i = 0; i < NB_BRINDILLE - 2; ++i){
    do {
      lig = rand()%TAILLE_GRILLE;
      col = rand()%TAILLE_GRILLE;
    } while(!grille.estVide({lig,col}));
    if (i == 0) grille.poseBrindille({lig,col}, 1);
    else if (i == 1) grille.poseBrindille({lig,col}, 2);
    else if (i == 2) grille.poseBrindille({lig,col}, 2);
    else grille.poseBrindille({lig,col}, 0);
  }
}

// Cette fonction a été trouvé sur internet
// Elle permet de sairir un inmput lors d'execution
bool controlleur(int &nbPas){

  string input;
  
  // Pour lire l'input
  getline (cin, input);

  // Le nombre de pas
  if (input == "1") nbPas *=2;
  else if (input == "2") nbPas /= 2;
  
  //Arrete le programme si "3" est saisi
  if (input == "3") return false;
  return true;
}


int main(int argc, char const *argv[]){

    srand (time(0));
	
    // initialisation de grille
    Grille grille;
    generationTermites(grille);
    generationBrindille(grille);


    int nbPas = 0;
    cout << "Saisir le nombre de pas: " ;
    cin >> nbPas;
	
    // la boucle du jeu
    //while(controlleur(nbPas)){
    while(true){

        // Les actions du jeu
        for (int i = 0; i < nbPas; ++i){
            for (int i = 0; i < NB_TERMITES; ++i){
                liste_de_termites[i].marcheAleatoire(grille);
                liste_de_termites[i].chargeOuDechargeBrindille(grille);
            }
        }
        usleep(1); // pour faire moins rapide
        cout << grille << endl;
    }

    // l'etat finale de la grille
	cout << grille << endl;
	
    return 0;
}
