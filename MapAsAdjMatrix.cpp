/*
Laurent Nguyen
301539630

Question 1
*/

#include "MapAsAdjMatrix.hpp"
using namespace std; 


MapAsAdjMatrix::MapAsAdjMatrix(short nRow, short nCol) {
    numOfRows = nRow;
    numOfCols = nCol;
    unsigned long numOfCells = static_cast<unsigned long> (numOfRows * numOfCols);

    theMap = new bool*[numOfCells];

    for (unsigned long i = 0; i < numOfCells; i++) {
        theMap[i] = new bool[numOfCells];

        for (unsigned long j = 0; j < numOfCells; j++) {
            theMap[i][j] = false;
        }
    }
}

MapAsAdjMatrix::~MapAsAdjMatrix() {
    int numOfCells = numOfRows * numOfCols;
    for (int i = 0; i < numOfCells; i++) {
        delete [] theMap[i];
    }

    delete [] theMap;
    theMap = NULL;
}

void MapAsAdjMatrix::makeCellsReachable(short c1, short c2) {
    
    if (theMap[c1][c2] != true) {
        theMap[c1][c2] = true;
    }
    
    if (theMap[c2][c1] != true) {
        theMap[c2][c1] = true;
    }
}

void MapAsAdjMatrix::makeCellsUnreachable(short c1, short c2) {

    if (theMap[c1][c2] != false) {
        theMap[c1][c2] = false;
    }

    if (theMap[c2][c1] != false) {
        theMap[c2][c1] = false;
    }
}

// Check to see whether or not cells are reachable
bool MapAsAdjMatrix::checkCellsReachable(short c1, short c2) const{
    if ((theMap[c1][c2] == true) && (theMap[c2][c1] == true)) {
        return true;
    }

    else {
        return false;
    }
}

short MapAsAdjMatrix::getNumberOfRows() const {
    return numOfRows;
}

short MapAsAdjMatrix::getNumberOfColumns() const {
    return numOfCols;
}

ostream& operator<<(ostream& os, const MapAsAdjMatrix& maam) {
    int numOfCells = maam.numOfRows * maam.numOfCols;

    os << "Number of rows: " << maam.numOfRows << endl;
    os << "Number of columns: " << maam.numOfCols << endl;

    //Loop to print what cell reaches what
    for (int i = 0; i < numOfCells; i++) {
        bool cantReach = true;
        os << "Cell " << i << " can";
        for (int j = 0; j < numOfCells; j++) {
            if (maam.theMap[i][j] == true) {
                if (cantReach == true) {
                    cantReach = false;
                    os << " reach Cell(s):"; 
                }
                os << " " << j;
            }

            if (j == (numOfCells - 1)) {

                if (cantReach == true) {
                    os << "not reach any other cells." << endl;
                }

                else {
                    os << endl;
                }
            }
        }
    }

    return os;

}