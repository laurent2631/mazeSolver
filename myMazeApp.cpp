/*
Laurent Nguyen
301539630

Question 3
*/

#include "MapAsAdjMatrix.hpp"// To get adjmatrix
#include "MapAsHex.hpp" // To store the maze
#include "MazeSolver.hpp" // To solve and print the maze
#include <string> // To get reply from user
#include <iostream>// To print messages to user
using namespace std;



int main() {

    string reply; // stores users reply
    bool errorCaught; // tracks whether an error was caught or not
    MazeSolver ms; // the mazesolver object

    do {
        cout << "What is the name of the maze file (enter a filename, or q to quit)? ";

        cin >> reply;
        errorCaught = false;

        if (reply != "q") {

            try {
                ms.loadMaze(reply);
            } catch (CannotOpenMapFile& ex) {
                errorCaught = true;
                cout << "Cannot open map file. Check if the filename is correct." << endl;
            }

            if (errorCaught == false) {
                cout << "The following maze is loaded:" << endl;
                cout << *ms.getAdjMatrix();
                cout << "The solution to this maze is:" << endl;
                ms.solveAndPrintMaze();
                cout << endl;
            }
        }

    } while (reply != "q");

    cout << "Thank you for using the Maze Solver!" << endl;
}

