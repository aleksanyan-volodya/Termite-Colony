CXX=g++
CXXFLAGS= -Wall -std=c++11 -g -O3
EXEC_FILES= main

all: main

# Regle generique
%.o: %.cpp
	$(CXX) -o $@ -c $< $(CXXFLAGS)

# fichier executable
main: coord.o grille.o main.o
	$(CXX) -o $@ $^ $(LDFLAGS)

# fichiers objets
main.o: main.cpp grille.hpp coord.hpp
grille.o: grille.hpp coord.hpp
coord.o: coord.hpp

#APRES  termite.o grille.o jeu.o
tests: test.o coord.o grille.o
	$(CXX) -o tests test.o coord.o

clean:
	rm -f *.o $(EXEC_FILES)
