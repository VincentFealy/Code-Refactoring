/*
Refactored by Vincent Fealy
  Highlights for Refactoring
  Upon review of this code I have found many things that can be refactored for a more proficient implementation.
  The logic of the code performs the same but now the code is cleaner, easier to read and edit and wont break as easy
  Within the code I have provided some comments in places of where I will be refactoring.
  Removed Unused Variables: Removed string Gridboard[MAXROW][MAXCOL];, int lazarEnd = 0;, and string laser;.
  Used Logical NOT Operator: Replaced while (winner == false) with while (!winner).
  Created Helper Functions: Added handleLaserShot, handleGuess, and handlePrintCheater to handle repetitive logic.
  Replaced Magic Numbers: Used named constants LEFT_BOUND and RIGHT_BOUND instead of LEFT1 and RIGHT1.
  Avoided Global Variables: Passed necessary variables as function parameters.
  Enhanced Error Handling: provided better prompts for user inputs.
  Improved function names for clarity.
  Also cleaned the lines and placement of code overall for better editing and readability
  I've Refactored to reduce or eliminate the use of global variables like numLaserShot, numOfGuesses, and bafflesFound by passing them as function parameters where possible.
  I used a switch statement in the main for handling the different inputs more efficiently than a series of if-else statements. This refactor makes the main loop more readable and easier to maintain.
*/

#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

enum Direction { UP, DOWN, LEFT, RIGHT }; // Controlling the direction for the laser.
enum Grid { EMPTY, RIGHTBAFFLE, LEFTBAFFLE, LEFTFOUND, RIGHTFOUND }; // The grid for the baffles when they are called to be generated.
enum Level { BEGIN = 4, INTERMEDIATE = 7, ADVANCED = 10 }; // Levels for the user to choose.
Level gameLevel; // Global variable for the gameLevel that the user chooses.
enum Side { LEFT_BOUND, RIGHT_BOUND, TOP, BOTTOM }; // Controls the bounds of the grid.
const int MAXROW = 10; // Setting the max row to 10.
const int MAXCOL = 10; // Setting the max col to 10.

int numLaserShot = 0, numOfGuesses = 0, bafflesFound = 0, laserEnd, correctGuesses = 0; // Integers for the number of shots, guesses, baffles found, and the laser end.

void PrintBoard(Grid board[][MAXCOL], bool foundOnly); // Function for the board.
void setBoard(Grid board[][MAXCOL], Level); // Function for setting the board.
void printPrompts(); // Function for the prompts.
int TrackLaser(Grid board[][MAXCOL], int, int, Direction); // Function for tracking the laser.
int gridConverter(int x, Direction &dir); // Function for the grid converter.
int outBoundsConverter(int laserX, int laserY, Side side); // Function for the out-of-bounds converter.
void PrintScore(int numLaserShot, int numOfGuess); // Function to print the user's score.
void getInitialPosition(int &x, int &y, Direction dir); // Function to get the initial position.
bool MakeGuess(Grid board[][MAXCOL], int, int, char); // Function to make a guess.

Direction dir = DOWN;

void handleLaserShot(Grid board[][MAXCOL]);
void handleGuess(Grid board[][MAXCOL]);
void handlePrintCheater(Grid board[][MAXCOL]);

int main() {
  Grid board[MAXROW][MAXCOL];
  string type;
  char direction;
  int x, y;
  bool correctGuess, winner = false;

  cout << "Welcome to the baffle game. What difficulty would you like? Beginner, Intermediate, or Advanced" << endl;
  cin >> type;

  cout << "Please enter a B, I, or A" << endl;

  if (type == "B") {
    gameLevel = BEGIN;
  } else if (type == "I") {
    gameLevel = INTERMEDIATE;
  } else if (type == "A") {
    gameLevel = ADVANCED;
  }

    //REFACTORED I used a switch statement in the main for handling the different inputs more efficiently than a series of if-else statements. This refactor makes the main loop more readable and easier to maintain.
  setBoard(board, gameLevel); // Calling setBoard
  while (!winner) { //REFACTORED Using the logical NOT operator for better readability
    PrintBoard(board, true); // Calling printBoard for the empty board
    printPrompts(); // Calling the printPrompts function
    char input;
    cin >> input;
    cout << endl;
    switch (input) {
      case 'Z':
        printPrompts();
        break;
      case 'S':
        PrintScore(numLaserShot, numOfGuesses);
        break;
      case 'L':
        handleLaserShot(board);
        break;
      case 'G':
        handleGuess(board);
        break;
      case 'P':
        PrintBoard(board, true);
        break;
      case 'C':
        handlePrintCheater(board);
        break;
      case 'Q':
        cout << "Are you sure you want to quit? (y / n)" << endl;
        cin >> input;
        if (input == 'Y' || input == 'y') {
          PrintBoard(board, false);
          cout << endl << "Thank you for playing the Baffle Game!" << endl;
          return 0;
        } else {
          cout << "Continuing, please enter next input" << endl;
        }
        break;
      default:
        cout << "*** Illegal Command - Try Again ***" << endl;
        break;
    }
  }
}

// The printBoard function prints the board and the found baffles
void PrintBoard(Grid board[][MAXCOL], bool foundOnly) {
  cout << "  ";

  for (int top = 10; top <= 19; top++) {
    cout << " " << top;
  }

  cout << endl;
  for (int row = 0; row < MAXROW; row++) {
    cout << (9 - row) << " "; // prints left-hand numbers
    for (int col = 0; col < MAXCOL; col++) {
      if (foundOnly) {
        if (board[row][col] == LEFTFOUND) {
          cout << " L ";
        } else if (board[row][col] == RIGHTFOUND) {
          cout << " R ";
        } else {
          cout << " - ";
        }
      } else { // foundOnly is false
        if (board[row][col] == LEFTBAFFLE || board[row][col] == LEFTFOUND) {
          cout << " L ";
        } else if (board[row][col] == RIGHTBAFFLE || board[row][col] == RIGHTFOUND) {
          cout << " R ";
        } else {
          cout << " - ";
        }
      }
    }
    cout << (20 + row) << endl;
  }

  cout << "  ";
  for (int bottom = 39; bottom >= 30; bottom--) {
    cout << " " << bottom;
  }
}

// The setBoard function sets the board for the game. It sets the baffles to a random area on the grid and it also sets the found baffles to the correct area on the grid.
void setBoard(Grid board[][MAXCOL], Level gameLevel) {
  for (int i = 0; i < MAXROW; i++) {
    for (int j = 0; j < MAXCOL; j++) {
      board[i][j] = EMPTY;
    }
  }
  srand(static_cast<int>(time(0)));
  for (int i = 0; i < gameLevel; i++) {
    int row, col;
    row = rand() % MAXROW;
    col = rand() % MAXCOL;

    int Random = rand() % 2;
    if (Random == 0) {
      board[row][col] = LEFTBAFFLE;
    } else {
      board[row][col] = RIGHTBAFFLE;
    }
  }
  cout << "Board is set" << endl;
}

// The printPrompts function prints out the prompts for the user to enter input.
void printPrompts() {
  cout << endl;
  cout << "Here are the inputs: " << endl << endl;
  cout << "L: Shoot a laser from a particular box" << endl;
  cout << "G: Make a guess of where a baffle is: (row)(column)(L/R baffle)" << endl;
  cout << "S: Display the current score" << endl;
  cout << "P: Print the box, displaying only found baffles" << endl;
  cout << "C: Print the box, displaying all baffles. Note: This will mark you as a cheater" << endl;
  cout << "Q: Quit" << endl;
  cout << "Z: Print out this prompt message" << endl << endl;
}

// The getInitialPosition function gets the initial position of the laser.
void getInitialPosition(int &x, int &y, Direction dir) {
  if (dir == UP) {
    y = x; x = MAXROW - 1;
  } else if (dir == DOWN) {
    y = x; x = 0;
  } else if (dir == RIGHT) {
    y = 0;
  } else if (dir == LEFT) {
    y = MAXCOL - 1;
  }
}
//This is one of the most important functions in the program. It is the function that actually tracks the laser. It is called in the main function. It uses the direction of the laser and the starting position of the laser to determine where the laser will end. It returns the Ending point of where it ends.
// The TrackLaser function tracks the laser and returns the ending point where it ends.
int TrackLaser(Grid board[][MAXCOL], int laserX, int laserY, Direction dir) {
  if (board[laserX][laserY] == RIGHTBAFFLE || board[laserX][laserY] == RIGHTFOUND) {
    if (dir == UP) dir = RIGHT;
    else if (dir == DOWN) dir = LEFT;
    else if (dir == LEFT) dir = DOWN;
    else if (dir == RIGHT) dir = UP;
  } else if (board[laserX][laserY] == LEFTBAFFLE || board[laserX][laserY] == LEFTFOUND) {
    if (dir == UP) dir = LEFT;
    else if (dir == DOWN) dir = RIGHT;
    else if (dir == LEFT) dir = UP;
    else if (dir == RIGHT) dir = DOWN;
  }
    // Adjusts the laser position based on the (potentially new) direction
  if (dir == UP) {
    if (laserX == 0) return outBoundsConverter(laserX, laserY, TOP);
    else laserX--;
  } else if (dir == DOWN) {
    if (laserX == MAXROW - 1) return outBoundsConverter(laserX, laserY, BOTTOM); //REFACTORED to use MAXROW
    else laserX++;
  } else if (dir == LEFT) {
    if (laserY == 0) return outBoundsConverter(laserX, laserY, LEFT_BOUND);
    else laserY--;
  } else if (dir == RIGHT) {
    if (laserY == MAXCOL - 1) return outBoundsConverter(laserX, laserY, RIGHT_BOUND); //REFACTORED to use MAXCOL
    else laserY++;
  }

  return TrackLaser(board, laserX, laserY, dir); // Recursively calls itself until an exit condition is met.
}

// The gridConverter function converts the grid to a box subscript and ensures the numbers are in bounds. It also converts the direction to the enum grid direction.
int gridConverter(int x, Direction &dir) {
  bool invalidInput = true;

  if (x > 39 || x < 0) {
    while (invalidInput) {
      cout << "*** Wrong input" << endl;
      cin >> x;
      x = static_cast<int>(x); // Converting to int
      if (x < 40 && x >= 0) {
        invalidInput = false;
      }
    }
  } else if (x < 10) {
    x = (9 - x);
    dir = RIGHT;
  } else if (x < 20) {
    x = (x - 10);
    dir = DOWN;
  } else if (x < 30) {
    x = (x - 20);
    dir = LEFT;
  } else {
    x = (39 - x);
    dir = UP;
  }

  return x;
}

// The outBoundsConverter function converts the out-of-bounds coordinates to the correct grid.
int outBoundsConverter(int laserX, int laserY, Side side) {
  if (side == BOTTOM) { // Laser exiting out the bottom
    return laserY + 30;
  } else if (side == TOP) { // Laser exiting out the top
    return laserY + 10;
  } else if (side == RIGHT_BOUND) { // Laser exiting out the right
    return laserX + 20;
  } else { // Laser exiting out the left
    return 9 - laserX;
  }
}

// Function to print the user's score
void PrintScore(int numLaserShot, int numOfGuess) {
  cout << "Number of shots: " << numLaserShot << endl;
  cout << "Number of guesses: " << numOfGuess << endl;
}

// The MakeGuess function handles the user's guess input and checks for the presence of a baffle.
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

//Here are my new helper functions to elimate repetitve tasks done in the code
void handleLaserShot(Grid board[][MAXCOL]) {
  int laserStart;
  cout << "Enter laser start position: ";
  cin >> laserStart;
  numLaserShot++;
  int x = gridConverter(laserStart, dir);
  int y;
  getInitialPosition(x, y, dir);
  laserEnd = TrackLaser(board, x, y, dir);
  cout << "Laser shot #" << numLaserShot << " exited the box at " << laserEnd << "." << endl;
}

void handleGuess(Grid board[][MAXCOL]) {
  int x, y;
  char direction;
  bool correctGuess = MakeGuess(board, x, y, direction);
  if (correctGuess) {
    correctGuesses++;
    if (correctGuesses == gameLevel) {
      cout << "Congratulations! You've won the game!" << endl;
    }
  }
}

void handlePrintCheater(Grid board[][MAXCOL]) {
  char input;
  cout << "Are you sure? (y / n)" << endl;
  cin >> input;
  if (input == 'Y' || input == 'y') {
    PrintBoard(board, false);
  } else {
    cout << endl << "Only printing found baffles" << endl;
    PrintBoard(board, true);
  }
}
