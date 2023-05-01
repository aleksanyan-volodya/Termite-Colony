#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#include <exception>
#include <iostream>
#include <string>
#include <array>

using namespace std;
#include "coord.hpp"
#include "grille.hpp"

// TESTS NE MARCHENT PLUS !!!!!!


TEST_CASE("Constructeur de la classe coord"){
	
	CHECK_THROWS_AS(Coord(0,TAILLE_GRILLE+1),invalid_argument);
	CHECK_THROWS_AS(Coord(TAILLE_GRILLE+1,0),invalid_argument);
	CHECK_THROWS_AS(Coord(-1,TAILLE_GRILLE-1),invalid_argument);
	CHECK_THROWS_AS(Coord(TAILLE_GRILLE-1,-1),invalid_argument);
	CHECK_THROWS_AS(Coord(TAILLE_GRILLE,-TAILLE_GRILLE),invalid_argument);
	
	for (int i=0;i<TAILLE_GRILLE; i++){
		for (int j=0;j<TAILLE_GRILLE; j++){
			bool test = (Coord{i,j}.getLig() == i) and (Coord{i,j}.getCol()==j);
			CHECK(test);
		}
	}
}


TEST_CASE("opérateur d'égalité"){
	CHECK_FALSE(Coord(0,TAILLE_GRILLE)==Coord(TAILLE_GRILLE,0));
	CHECK(Coord(TAILLE_GRILLE,TAILLE_GRILLE)==Coord(TAILLE_GRILLE, TAILLE_GRILLE));
	CHECK_FALSE(Coord(1,5)==Coord(3,2));
	CHECK(Coord(3,8)==Coord(3,8));
	
}

TEST_CASE("fonctions aGauche et aDroite"){
	for(int i=0; i<8; i++){
		CHECK(static_cast<int>(aGauche(static_cast<Direction>(i)))==static_cast<int>(Direction((i+7)%8)));
		CHECK(static_cast<int>(aDroite(static_cast<Direction>(i)))==static_cast<int>(Direction((i+1)%8)));
		CHECK(static_cast<int>(aGauche(aDroite(static_cast<Direction>(i))))==i);
		CHECK(static_cast<int>(aDroite(aGauche(static_cast<Direction>(i))))==i);
	}
}


//Effectue un demi-tour. Pour tests
Coord demi_tour(Coord c, Direction d);
Coord demi_tour(Coord c, Direction d){
	c=devantCoord(c,d);

	for (int i=0; i<4; i++){
		d=aDroite(d);
	}
	c=devantCoord(c,d);
	return c;
}


TEST_CASE("fonction devantCoord"){
	Direction d = Direction::nord;
	int lig;
	int col;
	CHECK(devantCoord(Coord(3,4), Direction::nord)==Coord(4,4));
	CHECK(devantCoord(Coord(2,7), Direction::nordEst)==Coord(3,8));
	CHECK(devantCoord(Coord(5,1), Direction::est)==Coord(5,2));
	CHECK(devantCoord(Coord(8,6), Direction::sudEst)==Coord(7,7));
	CHECK(devantCoord(Coord(3,4), Direction::sud)==Coord(2,4));
	CHECK(devantCoord(Coord(1,2), Direction::sudOuest)==Coord(0,1));
	CHECK(devantCoord(Coord(6,4), Direction::ouest)==Coord(6,3));
	CHECK(devantCoord(Coord(8,4), Direction::nordOuest)==Coord(9,3));
	CHECK_THROWS_AS(devantCoord(Coord(0,TAILLE_GRILLE), Direction::sudEst), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(TAILLE_GRILLE, 3), Direction::nord), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(TAILLE_GRILLE, TAILLE_GRILLE), Direction::nordEst), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(0, 3), Direction::sud), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(1, 0), Direction::ouest), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(0, 0), Direction::sudOuest), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord(TAILLE_GRILLE, 0), Direction::nordEst), invalid_argument);
	CHECK_THROWS_AS(devantCoord(Coord( 2, TAILLE_GRILLE), Direction::est), invalid_argument);

	for (int _=0; _<=30; _++){
		d=Direction(static_cast<Direction>(rand() % (8)));
		lig=rand() % (TAILLE_GRILLE - 2) + 1;
		col=rand() % (TAILLE_GRILLE - 2) + 1;
		CHECK(demi_tour(Coord(lig,col),d)==Coord(lig,col));
	}
}



int main(int argc, const char** argv)
{
	doctest::Context context(argc, argv);
	int res = context.run(); // run doctest
	context.setAsDefaultForAssertsOutOfTestCases();
	if (context.shouldExit()) return res;

	cout << "OK"<< endl;
	return 0;
}
