/*
Laurent Nguyen
301539630

Question 2
*/

#include "MazeSolver.hpp" // To solve and print maze
using namespace std;

MazeSolver::~MazeSolver() {
  delete theMazeAsHex;
  theMazeAsHex = NULL;
}

void MazeSolver::loadMaze(string filename) {
  if (theMazeAsHex == nullptr) {
    theMazeAsHex = new MapAsHex(filename);
  }

  else {
    theMazeAsHex->readFromFile(filename);
  }
}
// returns an adjancy matrix
MapAsAdjMatrix *MazeSolver::getAdjMatrix() {
  return theMazeAsHex->createAdjMatrix();
}

// Solves and prints the maze
void MazeSolver::solveAndPrintMaze() {
  MapAsAdjMatrix *adjMatrix = this->getAdjMatrix();
  unsigned long numOfCells =
      static_cast<unsigned long>(adjMatrix->getNumberOfRows()) * static_cast<unsigned long>(adjMatrix->getNumberOfColumns());

  vector<bool> visited(numOfCells, false); // holds visited or unvisited vertices

  vector<short> parent(numOfCells, 0); // holds parents of vertices

  vector<short> queue; // queue of vertices

  short start = 0; // Node 0
  short v; // cell v
  short u; // neighbors of cell v
  int i = 0; // To see which row the cell is in
  int j = 0;// to see which column the cell is in

  queue.push_back(start);
  visited[static_cast<unsigned long>(start)] = true;

  // Loop while queue != 0
  while (queue.size() != 0) {
    v = *queue.begin();
    queue.erase(queue.begin());

    // if upper neighbor is reachable, push to queue, mark as visited, and designate v as its parent
    if (i != 0 && adjMatrix->checkCellsReachable(v, (v - adjMatrix->getNumberOfColumns()))) {
        u = v - adjMatrix->getNumberOfColumns();
        if (visited[static_cast<unsigned long>(u)] == false) {
            queue.push_back(u);
            visited[static_cast<unsigned long>(u)] = true;
            parent[static_cast<unsigned long>(u)] = v;
            i--;
        }
    }

    // if lower neighbor is reachable, push to queue, mark as visited, and designate v as its parent
    if (i != (adjMatrix->getNumberOfRows() - 1) && adjMatrix->checkCellsReachable(v,(v + adjMatrix->getNumberOfColumns()))) {
        u = v + adjMatrix->getNumberOfColumns();
        if (visited[static_cast<unsigned long>(u)] == false) {
            queue.push_back(u);
            visited[static_cast<unsigned long>(u)] = true;
            parent[static_cast<unsigned long>(u)] = v;
            i++;
        }
    }

    // if left neighbor is reachable, push to queue, mark as visited, and designate v as its parent
    if (j != 0 && adjMatrix->checkCellsReachable(v, (v - 1))) {
        u = v - 1;
        if (visited[static_cast<unsigned long>(u)] == false) {
            queue.push_back(u);
            visited[static_cast<unsigned long>(u)] = true;
            parent[static_cast<unsigned long>(u)] = v;
            j--;
        }
    }

    // if right neighbor is reachable, push to queue, mark as visited, and designate v as its parent
    if ((j != (adjMatrix->getNumberOfColumns() - 1)) && adjMatrix->checkCellsReachable(v, (v + 1))) {
        u = v + 1;
        if (visited[static_cast<unsigned long>(u)] == false) {
            queue.push_back(u);
            visited[static_cast<unsigned long>(u)] = true;
            parent[static_cast<unsigned long>(u)] = v;
            j++;
        }
    }
  }

  if (visited[numOfCells - 1] == false) {
    cout << "There is no solution for this maze.";
  }

  else {
    int counter = 0; // Increments through the indexes of theSolution array
    theSolution = new short[numOfCells]; // Array that holds the route in reverse order
    theSolution[counter] = static_cast<short>(numOfCells - 1);
    short current = parent[numOfCells - 1];// backtracks through the parent array
    counter++;

    // backtrack through parent array and stuff vertices into theSolution array
    while (current != 0) {
      theSolution[counter] = current;
      current = parent[static_cast<unsigned long>(current)];
      counter++;
    }

    cout << "0";

    // prints solution which hold the vertices in reverse order
    for (unsigned long x = (numOfCells - 1); x >= 0; x--) {
      if (theSolution[x] != 0) {
        cout << " > " << theSolution[x];
      }
    }
  }
}