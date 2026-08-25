#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

enum Direction { UP, DOWN, LEFT, RIGHT }; // Enum for controlling the direction of the laser.
enum Grid { EMPTY, RIGHTBAFFLE, LEFTBAFFLE, LEFTFOUND, RIGHTFOUND }; // Enum for the grid baffles.
enum Level { BEGIN = 4, INTERMEDIATE = 7, ADVANCED = 10 }; // Enum for game levels.
Level gameLevel; // Global variable for the game level.
enum Side { LEFT1, RIGHT1, TOP, BOTTOM }; // Enum for grid boundaries.
const int MAXROW = 10; // Max row size.
const int MAXCOL = 10; // Max column size.
int numLaserShot = 0, numOfGuesses = 0, bafflesFound = 0, laserEnd, correctGuesses = 0; // Game state variables.

void PrintBoard(Grid board[][MAXCOL], bool foundOnly); // Function prototype to print the board.
void setBoard(Grid board[][MAXCOL], Level); // Function prototype to set up the board.
void printPrompts(); // Function prototype to print prompts.
int TrackLaser(Grid board[][MAXCOL], int, int, Direction); // Function prototype to track the laser.
int gridConverter(int x, Direction &dir); // Function prototype to convert grid positions.
int outBoundsConverter(int laserX, int laserY, Side side); // Function prototype to handle out-of-bounds.
void PrintScore(int numLaserShot, int numOfGuess); // Function prototype to print the score.
void getInitialPosition(int &x, int &y, Direction dir); // Function prototype to get the initial position.
bool MakeGuess(Grid board[][MAXCOL], int, int, char); // Function prototype to make a guess.

Direction dir = DOWN;

int main() {
  Grid board[MAXROW][MAXCOL];
  string Gridboard[MAXROW][MAXCOL];
  string type;
  int lazarEnd = 0;
  char direction;
  int x,y;
  bool correctGuess, winner = false;
  string laser;

  cout << "Welcome to the baffle game what difficulty would you like to play (BEGIN, INTERMEDIATE, ADVANCED)? ";
  cin >> type;

  if(type == "BEGIN") {
    gameLevel = BEGIN;
  } else if(type == "INTERMEDIATE") {
    gameLevel = INTERMEDIATE;
  } else {
    gameLevel = ADVANCED;
  }

  setBoard(board, gameLevel);
  PrintBoard(board, false);
  printPrompts();

  while (!winner) {
    cin >> laser;
    laserEnd = TrackLaser(board, x, y, dir);
    cout << "Laser ended at: " << laserEnd << endl;
    numLaserShot++;

    if (MakeGuess(board, x, y, direction)) {
      correctGuesses++;
      if (bafflesFound == gameLevel) {
        winner = true;
        cout << "You have found all baffles. You win!" << endl;
      }
    }

    PrintScore(numLaserShot, numOfGuesses);
  }
  return 0;
}

// This function sets up the board.
void setBoard(Grid board[][MAXCOL], Level gameLevel) {
  // Initialize the board
  for (int i = 0; i < MAXROW; i++) {
    for (int j = 0; j < MAXCOL; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Place baffles based on the game level
  auto placeBaffles = [&](initializer_list<pair<int, int>> baffles) {
    for (auto &[r, c] : baffles) {
      board[r][c] = (r % 2 == 0) ? LEFTBAFFLE : RIGHTBAFFLE;
    }
  };

  if (gameLevel == BEGIN) {
    placeBaffles({{1, 2}, {2, 3}});
  } else if (gameLevel == INTERMEDIATE) {
    placeBaffles({{1, 2}, {2, 3}});
  } else {
    placeBaffles({{1, 2}, {2, 3}});
  }
}

// This function prints the board.
void PrintBoard(Grid board[][MAXCOL], bool foundOnly) {
  for (int i = 0; i < MAXROW; i++) {
    for (int j = 0; j < MAXCOL; j++) {
      if (board[i][j] == EMPTY) {
        cout << ". ";
      } else if (board[i][j] == RIGHTBAFFLE) {
        cout << "/ ";
      } else if (board[i][j] == LEFTBAFFLE) {
        cout << "\ ";
      } else if (board[i][j] == LEFTFOUND || board[i][j] == RIGHTFOUND) {
        cout << "X ";
      }
    }
    cout << endl;
  }
}

// This function handles the laser tracking.
int TrackLaser(Grid board[][MAXCOL], int x, int y, Direction dir) {
  while (x >= 0 && x < MAXROW && y >= 0 && y < MAXCOL) {
    if (board[x][y] == RIGHTBAFFLE) {
      dir = (Direction)((dir + 1) % 4); // Turn right
    } else if (board[x][y] == LEFTBAFFLE) {
      dir = (Direction)((dir + 3) % 4); // Turn left
    }
    
    if (dir == UP) x--;
    else if (dir == DOWN) x++;
    else if (dir == LEFT) y--;
    else if (dir == RIGHT) y++;
  }
  
  Side side;
  if (x < 0) side = TOP;
  else if (x >= MAXROW) side = BOTTOM;
  else if (y < 0) side = LEFT1;
  else side = RIGHT1;

  return outBoundsConverter(x, y, side);
}

// The grid converter.
int gridConverter(int x, Direction &dir) {
  if (x < 10) {
    dir = RIGHT;
  } else if (x < 20) {
    x = (x - 10);
    dir = DOWN;
  } else if (x < 30) {
    x = (x - 20);
    dir = LEFT;
  } else  {
    x = (39 - x);
    dir = UP;
  }
  return x;
}

// The out-of-bounds converter.
int outBoundsConverter(int laserX, int laserY, Side side) {
  if (side == BOTTOM) {
    return laserY + 30;
  } else if (side == TOP) {
    return laserY + 10;
  } else if (side == RIGHT1) {
    return laserX + 20;
  } else {
    return 9 - laserX;
  }
}

// This function prints the score.
void PrintScore(int numLaserShot, int numOfGuess) {
  cout << "Number of shots: " << numLaserShot << endl;
  cout << "Number of guesses: " << numOfGuess << endl;
}

// This function handles the guessing process.
bool MakeGuess(Grid board[][MAXCOL], int guessR, int guessC, char direction) {
  bool found = false;
  cout << "Enter your guess (row column side): ";
  cin >> guessR >> guessC >> direction;

  direction = toupper(direction);

  cout << "This is guess #" << ++numOfGuesses << ". ";

  guessR = gridConverter(guessR, dir);
  guessC = gridConverter(guessC, dir);

  if ((direction == 'L' && board[guessR][guessC] == LEFTBAFFLE) ||
      (direction == 'R' && board[guessR][guessC] == RIGHTBAFFLE)) {
    cout << "Congratulations, you have now found " << ++bafflesFound << " baffle(s)." << endl;
    board[guessR][guessC] = (direction == 'L' ? LEFTFOUND : RIGHTFOUND);
    found = true;
  } else if (board[guessR][guessC] == LEFTFOUND || board[guessR][guessC] == RIGHTFOUND) {
    cout << "You have already found this baffle." << endl;
  } else {
    cout << "Sorry, no baffle at this location." << endl;
  }
  return found;
}
