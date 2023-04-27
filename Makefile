CXX=g++
CXXFLAGS= -Wall -std=c++11 -g -O3
EXEC_FILES= main tests
SFML_BRR = -lsfml-graphics -lsfml-window -lsfml-system

all: main

# Regle generique
%.o: %.cpp
	$(CXX) -o $@ -c $< $(CXXFLAGS)

# fichier executable
main: coord.o grille.o main.o
	$(CXX) -o $@ $^ $(LDFLAGS)

# main: coord.o grille.o main.o
# 	$(CXX) -o $@ $^ $(SFML_BRR)

# fichiers objets
main.o: main.cpp grille.hpp coord.hpp
# main.o: main.cpp grille.hpp coord.hpp $(SFML_BRR)
grille.o: grille.hpp coord.hpp
coord.o: coord.hpp
test.o: test.cpp



#APRES  termite.o grille.o jeu.o
tests: test.o coord.o grille.o
	$(CXX) -o $@ $^ $(LDFLAGS)


clean:
	rm -f *.o $(EXEC_FILES)
