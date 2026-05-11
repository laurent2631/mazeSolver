/*
Header file for the MapAsAdjMatrix class.
Bascially the same as Assignment 2 except with the 3 additional methods:
checkCellsReachable that returns true/false indicating if 2 cells are reachable
getNumberOfRows that returns the number of rows of the map
getNumberOfColumns that returns the number of columns of the map
Do not modify this file.
*/
#ifndef _MAPASADJMATRIX_HPP_
#define _MAPASADJMATRIX_HPP_

#include <ostream> //for the operator<<
using namespace std;

/*
 Represents a maze as a graph in the form of an adjacency matrix.
 Labels the cells of the maze from top to bottom and left to right starting from 0.
 So a 3x5 maze will be labeled as:
 0  1  2  3  4
 5  6  7  8  9
 10 11 12 13 14
 Suppose cell 5 can be reached from cell 0, then there will be an edge from 0 to 5 and 5 to 0.
 Reachability is symmetrical, i.e., if cell i reaches cell j, cell j also reaches cell i.
*/
class MapAsAdjMatrix {
    private:
        short numOfRows; //number of rows in the maze
        short numOfCols; //number of columns in the maze
        //a 2D array of vectors representing the maze, pointer to memory
        bool **theMap;
    public:
        //paramaterized constructor, sets the # rows & # columns
        // results in a "fully bricked" maze
        // (request appropriate amount of memory, set all items to false)
        MapAsAdjMatrix(short nRow, short nCol);
        //descructor
        // should release memory used for the adjacency matrix here
        ~MapAsAdjMatrix();
        //add an edge in both directions
        // this means cell c2 is reachable from c1 (and vice versa)
        void makeCellsReachable(short c1, short c2);
        //remove an edge in both directions
        // this means cell c2 is not reachable from (has a wall between) c2 (and vice versa)
        void makeCellsUnreachable(short c1, short c2);

        //added in Assignment 4:
        //returns true if 2 cells are reachable (i.e., no walls between), false otherwise
        //also returns false if any of the cells are invalid (e.g., -ve, > # cells)
        bool checkCellsReachable(short c1, short c2) const;
        //returns number of rows of the map
        short getNumberOfRows() const;
        //returns number of columns of the map
        short getNumberOfColumns() const;

        friend ostream& operator<<(ostream& os, const MapAsAdjMatrix& maam); //print the map nicely
};

#endif