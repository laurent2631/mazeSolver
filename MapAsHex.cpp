/*
Laurent Nguyen
301539630

Question 1
*/

#include "MapAsHex.hpp"
using namespace std;

//Default constructor
MapAsHex::MapAsHex() {
    numOfRows = 0;
    numOfCols = 0;

    theMap = nullptr;
}

//Parameterized constructer that sets up by using readFromFile() method
MapAsHex::MapAsHex(string filename) {

    theMap = nullptr;

    readFromFile(filename);
}

MapAsHex::~MapAsHex() {
    
    delete [] theMap;
    theMap = NULL;
}

void MapAsHex::readFromFile(string filename) {
    ifstream fin;
    fin.open(filename, ifstream::in); 

    if (!fin) {
        throw CannotOpenMapFile();
    }
    
    fin >> numOfRows >> numOfCols;

    if (theMap != nullptr) {
        delete [] theMap;
    }

    theMap = new vector<char>[static_cast<unsigned long>(numOfRows)];

    // Loop to fill vector indexes with txt contents
    char f;
    for (int i = 0; i < numOfRows; i++) {
        for (int j = 0; j < numOfCols; j++) {
            fin >> f;
            theMap[i].push_back(f);
        }
    }

    fin.close();
}

void MapAsHex::writeToFile(string filename) {
    ofstream fout;
    fout.open(filename, ofstream::out);
    fout << numOfRows << endl;
    fout << numOfCols << endl;

    
    if (theMap == nullptr) {
        throw MapEmpty();
    }

    //Loop to write out map contents
    for (unsigned long i = 0; i < static_cast<unsigned long>(numOfRows); i++) {
        for (unsigned long j = 0; j < static_cast<unsigned long>(numOfCols); j++) {
            fout << theMap[i][j];
        }
        fout << endl;
    }

    fout.close();
}

MapAsAdjMatrix* MapAsHex::createAdjMatrix() {
    unsigned long numRows = static_cast<unsigned long>(numOfRows);
    unsigned long numCols = static_cast<unsigned long>(numOfCols);

    if (theMap == nullptr) {
        throw MapEmpty();
    }

    MapAsAdjMatrix* matrix = new MapAsAdjMatrix(numOfRows, numOfCols);

    short counter = 0;

    // Loop to check for left, top, right, and bottom wall to see if cell neighbors are reachable
    for (unsigned long i  = 0; i < (numRows); i++) {
        for (unsigned long j = 0; j < (numCols); j++) {
            if ((j != 0) && (theMap[i][j] == '0' || theMap[i][j] == '2' || theMap[i][j] == '4' || theMap[i][j] == '6' || theMap[i][j] == '8' || theMap[i][j] == 'A' || theMap[i][j] == 'C' || theMap[i][j] == 'E')) {
                matrix->makeCellsReachable(counter, (counter - 1));
            }

            if ((i != 0) && (theMap[i][j] == '0' || theMap[i][j] == '1' || theMap[i][j] == '4' || theMap[i][j] == '5' || theMap[i][j] == '8' || theMap[i][j] == '9' || theMap[i][j] == 'C' || theMap[i][j] == 'D')) {
                matrix->makeCellsReachable(counter, (counter - numOfCols));
            }

            if ((j != (numCols - 1)) && (theMap[i][j] == '0' || theMap[i][j] == '1' || theMap[i][j] == '2' || theMap[i][j] == '3' || theMap[i][j] == '8' || theMap[i][j] == '9' || theMap[i][j] == 'A' || theMap[i][j] == 'B')) {
                matrix->makeCellsReachable(counter, (counter + 1));
            } 

            if ((i != (numRows - 1)) && (theMap[i][j] == '0' || theMap[i][j] == '1' || theMap[i][j] == '2' || theMap[i][j] == '3' || theMap[i][j] == '4' || theMap[i][j] == '5' || theMap[i][j] == '6' || theMap[i][j] == '7')) {
                matrix->makeCellsReachable(counter, (counter + numOfCols));
            }

            counter++;
        }
    }

    return matrix;
}

int MapAsHex::getNumberOfInternalWalls() const {

    unsigned long numRows = static_cast<unsigned long>(numOfRows);
    unsigned long numCols = static_cast<unsigned long>(numOfCols);
    short counter = 0;

    //Loop to check if there are internal walls between cell neighbors
    for (unsigned long i  = 0; i < (numRows); i++) {
        for (unsigned long j = 0; j < (numCols); j++) {
            if ((j != 0) && (theMap[i][j] == '1' || theMap[i][j] == '3' || theMap[i][j] == '5' || theMap[i][j] == '7' || theMap[i][j] == '9' || theMap[i][j] == 'B' || theMap[i][j] == 'D' || theMap[i][j] == 'F')) {
                counter++;
            }

            if ((i != 0) && (theMap[i][j] == '2' || theMap[i][j] == '3' || theMap[i][j] == '6' || theMap[i][j] == '7' || theMap[i][j] == 'A' || theMap[i][j] == 'B' || theMap[i][j] == 'E' || theMap[i][j] == 'F')) {
               counter++;
            }

            if ((j != (numCols - 1)) && (theMap[i][j] == '4' || theMap[i][j] == '5' || theMap[i][j] == '6' || theMap[i][j] == '7' || theMap[i][j] == 'C' || theMap[i][j] == 'D' || theMap[i][j] == 'E' || theMap[i][j] == 'F')) {
                counter++;
            } 

            if ((i != (numRows - 1)) && (theMap[i][j] == '8' || theMap[i][j] == '9' || theMap[i][j] == 'A' || theMap[i][j] == 'B' || theMap[i][j] == 'C' || theMap[i][j] == 'D' || theMap[i][j] == 'E' || theMap[i][j] == 'F')) {
                counter++;
            }
        }
    }

    // Divided by two due to double counting
    return (counter / 2);
}

// Prints map information
ostream& operator<<(ostream& os, const MapAsHex& mah) {
    os << "Number of rows: " << mah.numOfRows << endl;
    os << "Number of columns: " << mah.numOfCols << endl;

    unsigned long numRows = static_cast<unsigned long>(mah.numOfRows);
    unsigned long numCols = static_cast<unsigned long>(mah.numOfCols);

    for (unsigned long i = 0; i < numRows; i++) {
        for (unsigned long j = 0; j < numCols; j++) {
            os << mah.theMap[i][j] << " ";
        }
        os << endl;
    }

    os << "Maze has " << mah.getNumberOfInternalWalls() << " internal walls.";
    return os;
}