/*
Header file for the MazeSolver class.
Note that the only ADT here is the vector class!
If you need any other ADTs you will have to use vector to implement them.
Do not modify this file.
*/
#ifndef _MAZESOLVER_HPP_
#define _MAZESOLVER_HPP_

#include "MapAsHex.hpp"
#include "MapAsAdjMatrix.hpp"

#include <iostream> //for printing the solution
#include <string> //for handling filenames
#include <vector> //for storage
using namespace std;

class MazeSolver {
    private:
        //stores the maze, provides some functionalities
        MapAsHex* theMazeAsHex;
        //stores the solution, indicated by cell number
        //how exactly it stores the solution is up to you
        short* theSolution;
    
    public:
        //default constructor, sets everything to nullptr first
        //already done for you
        MazeSolver() {
            theMazeAsHex = nullptr;
            theSolution = nullptr;
        }
        //destructor
        ~MazeSolver();
        //load the maze in using its filename (hint: use a method from MapAsHex)
        //calling it another time replaces the current maze with the one in the file
        //note: the method might throw an exception, catch it and throw it again
        void loadMaze(string filename);
        //return an adjacncey matrix object (MapAsAdjMatrix) based on the stored map
        // if no map is stored, throw a MapEmpty exception
        MapAsAdjMatrix* getAdjMatrix();
        //solve the maze (hint: create a MapAsAdjMatrix object here and use its methods),
        // then print the solution, from top-left (cell 0) to bottom-right (cell numOfRows*numOfColums-1)
        //if a maze has no solution (cannot reach from top-left to bottom-right), print:
        // There is no solution for this maze.
        //note: some methods might throw an exception, catch it and throw it again
        void solveAndPrintMaze();
};

#endif