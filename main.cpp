#include <exception>
#include <iostream>

using namespace std;

#include "coord.hpp"
#include "grille.hpp"

/*#include <SFML/Graphics.hpp>
sf::Color LiGreen(78, 193, 13);
sf::Color DeGreen(63,155,11);
int main(int argc, char const *argv[]){
    // SFML window
    sf::RenderWindow window(sf::VideoMode(800, 800), "10x10 Grid");
    // background color
    window.clear(sf::Color::White);
    // taille de carreaux
    float squareSize = 40.0f;
    // Dessine la grille
    for (int i = 0; i < tailleGrille; i++){
        for (int j = 0; j < tailleGrille; j++)
        {
            // carre
            sf::RectangleShape square(sf::Vector2f(squareSize, squareSize));

            // Position de carree
            square.setPosition(i * squareSize, j * squareSize);

            // couleur de carree
            if ((i+j)%2) square.setFillColor(DeGreen);
            else square.setFillColor(LiGreen);

            // Dessine carree
            window.draw(square);
        }}
    // affiche window
    window.display();
    // main loop
    while (window.isOpen()){
        // Process events
        sf::Event event;
        while (window.pollEvent(event))
        {
            // Close the window if the close button is pressed
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }
    }
    return 0;}*/

int main(int argc, char const *argv[])
{


	Grille g;
	int l;
	int c;
	int r;
	int id=0;
	for(int i =0; i<21; i++){
		l=rand()%(tailleGrille+1);
		c= rand()%(tailleGrille+1);
		r= rand()%2;
		if(g.estVide(Coord(l,c)) and r==1){
			g.poseTermite(Coord(l,c), id);
			id++;
		} else if (g.estVide(Coord(l,c)) and r==0){
			g.poseBrindille(Coord(l,c));
		}
	}
	cout << g << endl;
	return 0;
}
