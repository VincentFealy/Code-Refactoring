/*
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
enum Direction { UP, DOWN, LEFT, RIGHT }; //Controliing the diredction for the laser.
enum Grid { EMPTY, RIGHTBAFFLE, LEFTBAFFLE, LEFTFOUND, RIGHTFOUND }; //The Grid for the baffles when theyare called to be generated.
enum Level { BEGIN = 4, INTERMEDIATE = 7, ADVANCED = 10 }; //This is the level that has the Level all pcied out for the user to choose.
Level gameLevel; //Global varialbe for the gameLevel that the userr chooses.
enum Side { LEFT1, RIGHT1, TOP, BOTTOM }; //Controls the bounds of the grid
const int MAXROW = 10; //Setting the max row to 10
const int MAXCOL = 10; //Setting the max col to 10
int numLaserShot = 0, numOfGuesses = 0, bafflesFound = 0, laserEnd, 
correctGuesses = 0; //the integers for the number of shots, guesses, baffles found, and the laser end.
void PrintBoard(Grid board[][MAXCOL], bool foundOnly); //This is the function for the board.
void setBoard(Grid board[][MAXCOL], Level); //This is the function for the set board.
void printPrompts(); //this is the function for the prompts.
int TrackLaser(Grid board[][MAXCOL], int , int , Direction ); //This is the function for the track laser.
int gridConverter(int x, Direction &dir); //This is the function for the grid converter.
int outBoundsConverter(int laserX, int laserY, Side side); //this is the function for the out bounds converter.
void PrintScore(int numLaserShot, int numOfGuess); //This prints the users score
void getInitialPosition(int &x, int &y, Direction dir); //This is the function for the get initial position.
bool MakeGuess(Grid board[][MAXCOL], int , int , char ); //This isd the function that makes the guess for the user.

Direction dir = DOWN;
int main() {
  Grid board[MAXROW][MAXCOL];
  string Gridboard[MAXROW][MAXCOL];//REFACTOR this variable 'Gridboard' is declared but never used I will remove it
  string type;
  int lazarEnd = 0;//REFACTOR this variable 'lazarEnd' is declared but never used It'll be removed
  char direction;
  int x,y;
  bool correctGuess, winner = false;
  string laser;//REFACTOR This variable 'laser' is declared but never used i will also remove that

  cout << "Welcome to the baffle game what difficulty would you like? Beginner "
          ", Intermediate, or Advance"
       << endl;
  cin >> type;

  cout << "Please enter an B, I, or A" << endl;

  if (type == "B") {
    gameLevel = BEGIN;
  } else if (type == "I") {
    gameLevel= INTERMEDIATE;
  } else if (type == "A") {
    gameLevel= ADVANCED;
  }
  
  //REFACTOR i will use a switch statement or handling the different inputs more efficiently than a series of if-else statements. This refactor makes the main loop more readable and easier to maintain.
  //REFACTOR here is one of the most repetitive pieces of code i will create separate helper functions.
  //This will make the code much better looking and easier to edit if needed the logic will still perform the same way.
   setBoard(board, gameLevel); //Calling set Board
  while (winner == false){//REFACTOR use the logical NOT operator for better readability

    PrintBoard(board, true); //Calling print board for the empoty board
    printPrompts(); //Calling the printPrompts function.
  char input;
  cin >> input;
  cout << endl;
  if (input == 'Z') {
    printPrompts();
  } else if (input == 'S') {
    PrintScore(numLaserShot, numOfGuesses);
  } else if (input == 'L') {
    int laserStart;
    cin >> laserStart;
    numLaserShot++;
    x = gridConverter(laserStart, dir);
    getInitialPosition(x,y, dir);
    laserEnd = TrackLaser(board, x, y, dir);
    cout << "Laser shot #" << numLaserShot << " exited the box at "
         << laserEnd << "." << endl;
  } else if (input == 'G') {
 correctGuess = MakeGuess(board, x, y, direction);
    if (correctGuess == true) {
      correctGuesses++;
      if (correctGuesses == gameLevel) {
        winner = true;
      }
    }
  } else if (input == 'P') {
    PrintBoard(board, true);
  } else if (input == 'C') {
    cout << "Are you sure? (y / n)" << endl;
    cin >> input;
    if (input == 'Y' || 'y') {
      PrintBoard(board, false);
    } else {
      cout << endl << "Only printing found baffles" << endl;
      PrintBoard(board, true);
    }
  } else if (input == 'Q') {
    cout << "Are you sure you want to quit? (y / n)" << endl;
    cin >> input;
    if (input == 'Y' || 'y') {
      PrintBoard(board, false);
      break;

      cout << endl << "Thank you for playing the Baffle Game!" << endl;
      return 0;
    } else
      cout << "Continuing, please enter next input" << endl;
  }

  else {
    cout << "*** Illegal Command - Try Again ***" << endl;
  }

  
}
}
    

  
        
           
    
  

//The print board function is used to print the board and the found baffles
  void PrintBoard(Grid board[][MAXCOL], bool foundOnly) {
    cout << "  ";

    for (int top = 10; top <= 19; top++) {
      cout << " " << top;
    }

    cout << endl;
    for (int row = 0; row < MAXROW; row++) {
      cout << (9 - row) << " "; // prints left-hand numbers
      for (int col = 0; col < MAXCOL; col++) {
        if (foundOnly == true) {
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
          } else if (board[row][col] == RIGHTBAFFLE ||
                     board[row][col] == RIGHTFOUND) {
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




//The set board function is used to set the board for the game it sets the bafflers to a random area on the grid and it also sets the found bafflers to the correct area on the grid
void setBoard(Grid board[][MAXCOL], Level gameLevel){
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

//This is the print prompts function and basically what it does is that it prints out the prompts for the user to enter in the input.
void printPrompts() {
  cout << endl;
  cout << "Here are the inputs: " << endl << endl;
  cout << "L: Shoot a laser from the particular box" << endl;
  cout << "G: Makes a guess of where a baffle is: (row)(column)(L/R "
          "baffle) "
       << endl;
  cout << "S : Display the current score" << endl;
  cout << "P : Print the box, displaying only found baffles" << endl;
  cout << "C : Print the box, displaying all baffles. Note: This will mark you "
          "as a cheater"
       << endl;
  cout << "Q : Quit" << endl;
  cout << "Z : Print out this prompt message" << endl << endl;
}
//The getInitialPosition function is used to get the initial position of the laser.
void getInitialPosition(int &x, int &y, Direction dir) {
  if (dir == UP) {
    y = x, x = MAXROW - 1;
  }
  if (dir == DOWN) {
    y = x, x = 0;
  }
  if (dir == RIGHT) {
    y = 0;
  }
  if (dir == LEFT) {
    y = MAXCOL - 1;
  }
}

//This is one of the most important functions in the program. It is the function that actually tracks the laser. It is called in the main function. It uses the direction of the laser and the starting position of the laser to determine where the laser will end. It returns the Ending point of where it ends.

int TrackLaser(Grid board[][MAXCOL], int laserX, int laserY, Direction dir) {
  // Checks if the current position contains a RIGHT or LEFT baffle and adjusts direction accordingly
  if (board[laserX][laserY] == RIGHTBAFFLE ||
      board[laserX][laserY] == RIGHTFOUND) {
    if (dir == UP) dir = RIGHT;
    else if (dir == DOWN) dir = LEFT;
    else if (dir == LEFT) dir = DOWN;
    else if (dir == RIGHT) dir = UP;
  } else if (board[laserX][laserY] == LEFTBAFFLE ||
             board[laserX][laserY] == LEFTFOUND) {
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
    if (laserX == MAXCOL - 1) return outBoundsConverter(laserX, laserY, BOTTOM); // Assuming MAXCOL for bottom boundary
    else laserX++;
  } else if (dir == LEFT) {
    if (laserY == 0) return outBoundsConverter(laserX, laserY, LEFT1);
    else laserY--;
  } else if (dir == RIGHT) {
    if (laserY == MAXCOL - 1) return outBoundsConverter(laserX, laserY, RIGHT1); // Assuming MAXCOL for right boundary
    else laserY++;
  }

  // Recursively calls itself with the new position and direction until an exit condition is met
  return TrackLaser(board, laserX, laserY, dir);
}



//This program will convert the grid to a box subscript and it makes sure the numbers are in bounds iy also converts the direction to the enum grid direction.
int gridConverter(int x, Direction &dir) {
    bool invalidInput = true;

    if (x > 39 || x < 0) {
        while (invalidInput == true) {
            cout << "*** Wrong input" << endl;
            cin >> x;
            x = static_cast<int>(x); // converting to int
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
    } else  {
        x = (39 - x);
        dir = UP;
    }

    return x;
}

//The out of bounds converter is used to convert the out of bounds to the correct grid.
int outBoundsConverter(int laserX, int laserY, Side side) {
       if (side == BOTTOM) { // laser exiting out the bottom
           return laserY + 30;
       } else if (side == TOP) { // laser exiting out the top
           return laserY + 10;
       } else if (side == RIGHT1) { // laser exiting out the right
           return laserX + 20;
       } else { // laser exiting out the left
           return 9 - laserX;
       }
   }




void PrintScore(int numLaserShot, int numOfGuess){
  cout << "Number of shots: " << numLaserShot << endl;
  cout << "Number of guesses: " << numOfGuess << endl;
}
//This function below is the guesser for when the user presses the G button and it lets the user guess where the baffle is.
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

//REFACTOR here i will input the 3 new helper functions to eliminate repetitive tasks done in the main
//As it is already very crowded



