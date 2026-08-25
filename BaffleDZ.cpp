#include <iostream>
#include <cstdlib> //This libary is needed for rand() function.


using namespace std;

//constants that are used in the program.
const int MAXCOLUMN = 10;
const int MAXROW = 10;
//Enum declarations that are used to represent the four directions.
enum Direction { LEFT, RIGHT, UP, DOWN };
enum Level { BEGIN = 4, INTERMEDIATE = 7, ADVANCED = 10 };
enum Grid { LEFTBAFFLE, RIGHTBAFFLE, EMPTY, LEFTFOUND, RIGHTFOUND };

//Function prototypes that are used in my program.
void PrintBoard(Grid[][MAXCOLUMN], bool); //prints the game board.

void PrintScore(int, int);//prints the game score 

void SetBoard(Grid[][MAXCOLUMN], Level);//sets the board with baffles

int TrackLaser(Grid[][MAXCOLUMN], int, int, Direction);//tracks the laser though the board

bool MakeGuess(Grid[][MAXCOLUMN], int, int, Direction);//determines if the guess is correct
void getStartPosition(int laserID, int& row, int& column, Direction& direction);//gets the starting position of the laser.

void getExitPosition(int& laserID, int row, int column, Direction direction);//this function will get the exit position of the laser.

int main() {
    //Declare variables that are used in this program.
    int numLaserShot = 0;
    int numGuess = 0;
    int inputLevel = 0;
    int row = 0, column = 0;
    Level gameLevel;
    char userInput, direction;
    int exitNum = 0;
    int numLaser = 0;
    int counter = 0;
    int correctGuess = 0;

    //Create array for game board
    Grid board[MAXROW][MAXCOLUMN];
    //gives variable to enum title Direction.
  //enum is a user-defined data type used to define a set of named integral constants, also known as enumerators. Enums provide a way to create symbolic names for integer values, making code more readable and easier to maintain.
    Direction guessDirection;

    //these cout statements will prompt a user to enter a level
    cout << "Welcome to the Baffle Game!" << endl;
    cout << "Select difficulty (number): " << endl;
    cout << "1: BEGIN, 2: INTERMEDIATE, 3: ADVANCED" << endl;
    cin >> inputLevel;
    //Validate input is not a character
    while (!cin >> inputLevel) {
    //clears the error state of the input stream
    cin.clear();
    //this cin.ignore() function is used to clear the input buffer of any remaining characters, including the newline character.
    cin.ignore(100, '\n');
    cout << "Enter a valid level (1, 2, 3): " << endl;
    cin >> inputLevel;
    }
    //Validation loop
    while (inputLevel < 1 || inputLevel > 3) {
    cout << "Select a new number: " << endl;
    cout << "1: BEGIN, 2: INTERMEDIATE, 3: ADVANCED" << endl;
    cin >> inputLevel;
    //Validate input is not a character
    while (!cin >> inputLevel) {
            cin.clear();
            cin.ignore(100, '\n');
            cout << "Enter a valid level (1, 2, 3): " << endl;
            cin >> inputLevel;
        }
    }

//This switch statement is to set game level
//at the begining of the game a user will be prompted to select a level of difficulty.
    switch (inputLevel) {
        case 1: gameLevel = BEGIN;
            break;
        case 2: gameLevel = INTERMEDIATE;
            break;
        default:
            gameLevel = ADVANCED;
    }
    gameLevel = static_cast<Level>(gameLevel);
    //Calls function to set board
    SetBoard(board, static_cast<Level>(gameLevel));
    //Calls function to print board
    PrintBoard(board, true); //This print board function is used to print the board at the begining of the game.
//Passing true as the second argument indicates that the function should print only the baffles that have already been found.

    //A do while loop is user to continue game until the letter q is entered.
do{
//These cout statments print the command options
cout << endl;
cout << "Commands \t\t Description" << endl;
cout << "   L  \t\t\t Laser Shot - Enter a number to shoot from < 0-39 > " << endl; 
cout << "   G  \t\t\t Guess the location of one baffle- " << endl;
cout << "   S  \t\t\t Display the number of shots-, number" << endl << "\t\t\t\t of guesses made, and current score" << endl;
cout << "   P  \t\t\t Print the box-, showing the locations" << endl << "\t\t\t\t and directions of all the baffles that" << endl << "\t\t\t\t have already been found" << endl;
cout << "   Q  \t\t\t Quit the game-" << endl;
cout << "   C  \t\t\t (Print the box, showing the locations" << endl << "\t\t\t\t and directions of all the baffles but" << endl << "\t\t\t\t allow you to continue the game)" << endl;

//Asks a user to enter a command
cout << "Enter a command: " << endl;
cin >> userInput;

//This if statement is to determine what to do based on input
if (userInput == 'L' || userInput == 'l') {
    cin >> numLaserShot;
    numLaser++;
    //Validating user input
  //if the user enters a non integer value, cin will be in a failed state, and !cin will evaluate to true
    while (!cin >> numLaserShot) {
    cin.clear(); //This function clears the error state of cin to allow further input.
    cin.ignore(100, '\n');//ignores the remaining characters in the input buffer up to the next newline character \n.
//This prevents the program from entering an infinite loop if the user enters invalid input repeatedly.
    cout << "Enter a valid number < 0-39 >: " << endl;
    cin >> numLaserShot;
    }

    //this validation while loop prevents the user from entering a number greater than 39. t
    while (numLaserShot < 0 || numLaserShot > 39) {
    cout << "Enter a new number < 0-39 >: " << endl;
    cin >> numLaserShot;
    }
  
  //these if else statments are to determine the row and column numbers based on the user input.
    if (numLaserShot >= 0 && numLaserShot < 10) {
    guessDirection = RIGHT;
    row = (MAXROW - numLaserShot) - 1;
    column = 0;
    }
    else if (numLaserShot >= 10 && numLaserShot < 20) {
    guessDirection = DOWN;
    row = 0;
    column = numLaserShot - MAXCOLUMN;
    }
    else if (numLaserShot >= 20 && numLaserShot < 30) {
    guessDirection = LEFT;
    row = numLaserShot - (MAXROW * 2);
    column = MAXCOLUMN - 1;
    }
    else if (numLaserShot >= 30 && numLaserShot < 40) {
    guessDirection = UP;
    row = MAXROW - 1;
    column = MAXCOLUMN - (numLaserShot - (MAXCOLUMN * 3)) - 1;
    }
    else
    cout << "Invalid number" << endl;
    //Calling TrackLaser function
    exitNum = TrackLaser(board, row, column, guessDirection);
    //Output info on screen
    cout << "Laser shot #" << numLaser << " exited the box at " << exitNum << endl;
    }
else if (userInput == 'G' || userInput == 'g') {
//Users input
cin >> row >> column >> direction;
counter++;
//Validating input is not a character
while (!cin >> row) {
cin.clear();
cin.ignore(100, '\n');
cout << "Enter a valid row (0-9)(20-29): " << endl;
cin >> row;
}
            //Validating input is not a character
  while (!cin >> column) {
cin.clear();
cin.ignore(100, '\n');
cout << "Enter a valid column (10-19)(30-39): " << endl;
cin >> column;
}
//Validation loop to check if row is valid input
  while (!(row >= 0 && row < 10) && !(row >= 20 && row < 30)){
    cout << "Enter a valid row (0-9)(20-29): " << endl;
    cin >> row;
    //Validating input is not a character
    while (!cin >> row){
        cin.clear();
        cin.ignore(100, '\n');
        cout << "Enter a valid row (0-9)(20-29): " << endl;
        cin >> row;
                }

            }
            //Validation loop to check if column is valid input
            while (!(column >= 10 && column < 20) && !(column >= 30 && column < 40)) {
                cout << "Enter a valid column (10-19)(30-39): " << endl;
                cin >> column;
                //Validating input is not a character
                while (!cin >> column) {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << "Enter a valid column (10-19)(30-39): " << endl;
                    cin >> column;
                }
            }
            //Validation loop to check if direction is valid input
            while (!(direction == 'L' || direction == 'l' || direction == 'R' || direction == 'r')) {
                cout << "Enter a new direction: " << endl;
                cin >> direction;
            }
            //Setting direction based on user input
            if (direction == 'L' || direction == 'l') {
                guessDirection = LEFT;
            }
            else if (direction == 'R' || direction == 'r') {
                guessDirection = RIGHT;
            }
            //Converting row to correlate with 2D array
            if (row >= 0 && row < 10) {
                row = (MAXROW - row) - 1;
            }
            else if (row >= 20 && row < 30) {
                row = row - (MAXROW * 2);
            }
            //Converting column to correlate with 2D array
            if (column >= 10 && column < 20) {
                column = column - MAXCOLUMN;
            }
            else if (column >= 30 && column < 40) {
                column = MAXCOLUMN - (column - (MAXCOLUMN * 3)) - 1;
            }
            //This if statment is checking if baffle is already found
            if (board[row][column] == LEFTFOUND || board[row][column] == RIGHTFOUND){
                cout << "This is guess #" << counter << ". You have already found this                   baffle." << endl;
            }
            else{
            //Calling MakeGuess function
            numGuess = MakeGuess(board, row, column, guessDirection);
            //For loop to print correct information based on user input
            if (numGuess == true){
               correctGuess++;
                cout << "This is guess #" << counter << " Congratulations,  you have               now found " << correctGuess << " baffle(s)" << endl;
                }
                else if (numGuess == false) {
                    cout << "This is guess #" << counter << ". Sorry, better luck next                 time" << endl;
                }
                else {
                    cout << "*** Guess out of bounds - Try again ***" << endl;
                }
            }
            //Validate users guesses to see if you win
            if (correctGuess == gameLevel) {
                cout << "---------------------------------------------------" << endl;
                cout << "Congratulations, you have won the game and found all the                   baffles!" << endl;
                userInput = 'Q';
            }
        }
        else if (userInput == 'S' || userInput == 's') {
            //This will call the PrintScore function if a user inputs s
            PrintScore(numLaser, counter);
        }
        else if (userInput == 'P' || userInput == 'p') {
            //This will call the PrintBoard function
            PrintBoard(board, true);
        }
        else if (userInput == 'Q' || userInput == 'q') {
            //This statement is displayed if a user loses
            cout << "You have lost the game and didn't find all the baffles." << endl;

            cout << "Thank you for playing!" << endl;
        }
        else if (userInput == 'C' || userInput == 'c') {
            //Calling PrintBoard function
            PrintBoard(board, false);
        }
        else
            cout << "< Illegal Command * Try Again >" << endl;

    } while (userInput != 'Q' && userInput != 'q');
}

//This function will print the board.
void PrintBoard(Grid board[][MAXCOLUMN], bool foundOnly) {
    cout << "  ";
    //For loop to print the column numbers at the top
    for (int columnHeader = 0; columnHeader < MAXCOLUMN; columnHeader++) {
        cout << " " << columnHeader + 10;
    }
    //nested for loop to print board
    for (int r = 0; r < MAXROW; r++) {
        cout << endl;
        //to print the row numbers on left side
        cout << 9 - r << " ";
        for (int c = 0; c < MAXCOLUMN; c++) {
            //this if statement which contains a switch statment prints all baffles if false
            if (foundOnly == false) {
                switch (board[r][c]) {
                    case LEFTBAFFLE: cout << "-\\-";
                        break;
                    case RIGHTBAFFLE: cout << "-/-";
                        break;
                    case LEFTFOUND: cout << "-\\-";
                        break;
                    case RIGHTFOUND: cout << "-/-";
                        break;
                    default:
                        cout << "-+-";
                }
            }
            else {
                //this switch statement only print baffles user found
                switch (board[r][c]) {
                    case LEFTFOUND: cout << "-\\-";
                        break;
                    case RIGHTFOUND: cout << "-/-";
                        break;
                    default:
                        cout << "-•-";
                }
            }
        }
        //prints the row numbers on right side
        cout << " " << r + 20;
    }
    cout << endl << "  ";
    //For loop to print the column numbers at the bottom
    for (int columnHeader = 0; columnHeader < MAXCOLUMN; columnHeader++) {
        cout << " " << 39 - columnHeader;
    }
}

//this function will print all the scores
void PrintScore(int numLaserShot, int numGuess) {
    int totalScore = 0;
    //Calculate the total scoree
    totalScore = (numLaserShot * 1) + (numGuess * 2);

    cout << "Number of shots: " << numLaserShot << endl;
    cout << "Number of guesses: " << numGuess << endl;
    cout << "Current score: " << totalScore << endl;
}

//function to set the board up with baffles
void SetBoard(Grid board[][MAXCOLUMN], Level gameLevel) {
    //Ensure a random generation
    srand(time(0)); // When passed 0 as its argument, it returns the current time as a simple count of seconds since the epoch (00:00:00 UTC on January 1, 1970). This value is frequently used as a seed for generating pseudo-random numbers because it changes every second.
    //declare variable
    int loopCounter = 0;
    //Setting up the boardd with correct amount of baffles
    for (int r = 0; r < MAXROW; r++) {
        for (int c = 0; c < MAXCOLUMN; c++) {
            board[r][c] = EMPTY;
        }
    }
  //This do loop will run until the loop counter is equal to the amount of baffles.
    do {
        int rowRand = rand() % MAXROW;// this will generate a random number for the row between 0 and 9.
        int colRand = rand() % MAXCOLUMN;//generate a random number from 10 to 19
        int direction = rand();
        direction = direction % 2;
      //this if statement will determine if the baffle is going to be placed on the lefthand side of the righthand side 
        if (board[rowRand][colRand] == EMPTY) {
            if (direction == 0)
                board[rowRand][colRand] = LEFTBAFFLE;
            else
                board[rowRand][colRand] = RIGHTBAFFLE;
            loopCounter++;
        }
    } while (loopCounter < gameLevel);
}

int TrackLaser(Grid board[][MAXCOLUMN], int laserX, int laserY, Direction dir) {
    int exitNum;//enum for exit number, TrackLaser is invoked to determine where the laser beam exits the game board after being shot from a specific location with a given direction.  
  //Recursive function
    //Base case
  //The exit number is then returned.
    if (!(laserX >= 0 && laserX < MAXROW && laserY >= 0 && laserY < MAXCOLUMN)) {
        if (laserY < 0) {
            exitNum = (MAXROW - laserX) - 1;
            return exitNum;
        }
        else if (laserY >= MAXCOLUMN) {
            exitNum = laserX + (MAXROW * 2);
          //(MAXROW * 2) This term calculates the number of cells in two rows of the game board. Since each row consists of MAXCOLUMN cells and there are two rows, MAXROW * 2 gives the total number of cells in two rows.
            return exitNum;
        }
        else if (laserX < 0) {
            exitNum = laserY + MAXCOLUMN;
            return exitNum;
        }
        else if (laserX >= MAXROW) {
            exitNum = ((MAXCOLUMN - laserY) - 1) + (MAXCOLUMN * 3);
            return exitNum;
        }
    }
    else {
        //Changing directions when baffle is found
      //These if else statments are for when the laser is entering the baffle
      //left baffle
        if (board[laserX][laserY] == LEFTBAFFLE || board[laserX][laserY] == LEFTFOUND) {
            if (dir == LEFT) {
                dir = UP; //change direction up
            }
            else if (dir == RIGHT) {
                dir = DOWN; //change direction down
            }
            else if (dir == UP) {
                dir = LEFT; //change direction left
            }
            else
                dir = RIGHT; ////change direction right
        }
        //right baffle
        else if (board[laserX][laserY] == RIGHTBAFFLE || board[laserX][laserY] == RIGHTFOUND) {
            if (dir == LEFT) {
                dir = DOWN; //change direction down
            }
            else if (dir == RIGHT) {
                dir = UP; //change direction up
            }
            else if (dir == UP) {
                dir = RIGHT; //change direction right
            }
            else
                dir = LEFT; //change direction left
        }
        //This switch statement moves the laser in the right direction based on a users input
        switch (dir) {
            case LEFT: laserY -= 1;
                break;
            case RIGHT: laserY += 1;
                break;
            case UP: laserX -= 1;
                break;
            case DOWN: laserX += 1;
                break;
            default:
                cout << "Invalid direction" << endl;
        }
    }
    //Returns exitNum variable
 
    return TrackLaser(board, laserX, laserY, dir);

 //The TrackLaser function is called within the main function 
}

//Function to determine if users guess is correct
bool MakeGuess(Grid board[][MAXCOLUMN], int guessR, int guessC, Direction dir){
bool numGuess = false;
if (board[guessR][guessC] != EMPTY) {
// Changes baffle to found once guessed
if (dir == RIGHT && board[guessR][guessC]==RIGHTBAFFLE){
  board[guessR][guessC] = RIGHTFOUND;
  numGuess = true;
  }
  else if (dir == LEFT && board[guessR][guessC]==LEFTBAFFLE){
           board[guessR][guessC] =LEFTFOUND;
           numGuess = true;
        }
    }
    //Return numGuess variable
    return numGuess;
}

//Function to get the starting position of the laser
void getStartPosition(int laserID, int& row, int& column, Direction& direction) {
  //these if else statements are for when the laser is entering the baffle. 
  if (laserID >= 0 && laserID <=9) {
        direction = RIGHT;
        row = (MAXROW - laserID) - 1;
        column = 0;
    }
    else if (laserID >= 10 && laserID < 20) {
        direction = DOWN;
        row = 0;
        column = laserID - MAXCOLUMN;
    }
    else if (laserID >= 20 && laserID < 30) {
        direction = LEFT;
        row = laserID;

      laserID = row - (MAXROW * 2);

        column = MAXCOLUMN - 1;
    }
    else if (laserID >= 30 && laserID < 40) {
        direction = UP;
        row = MAXROW - 1;
        column = MAXCOLUMN - (laserID - (MAXCOLUMN * 3)) - 1;
    }
    else
        cout << "Invalid number" << endl;
}


//This function will return the exit position of the laser.
void getExitPosition(int& laserID, int row, int column, Direction direction) {
  //these if else statements are for when the laser is exiting the baffle.
  if (direction == RIGHT) {
        laserID = row + 10;
    }
    else if (direction == DOWN) {
        laserID = column + 20;
    }
    else if (direction == LEFT) {
        laserID = row + 30;
    }
    else if (direction == UP) {
        laserID = column + 40;
    }
    else
        cout << "Invalid direction" << endl;
}
