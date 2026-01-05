#include "checkers.h"
using namespace std;
/********************************************
 ** File: mytest.cpp
 ** Project: CMSC 341, Project 0 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 8/29/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file will be where I perform multiple
 ** tests for normal, edge and error cases to
 ** ensure that the Checkers game engine I
 ** created works properly.
 ********************************************/
// Name: createEmptyBoard()
// Description: Attempts to initialize an uncreated board.
// Preconditions: The tester attempts to create an empty board.
// Postconditions: Will return false, as nothing can be created.
class Tester{
    public:
    bool createEmptyBoard();
    
    bool createBoard(int rows, int columns);

    bool loadGameState(Checkers &checkers, CELL board[], const int boardSize);

    bool playerMove(Checkers &checkers, PLAYER player, char diskType, \
      char dir);
    
    void boardReset(Checkers &checkers, char diskType, bool isKing);

    bool jumpingTest(Checkers &checkers, char diskType, char jump);

    bool kingMe(Checkers &checkers, char diskType);

    private:
};

bool Tester::createEmptyBoard(){
    Checkers theBoard; // The board created from the space.
    return (theBoard.initBoard() and theBoard.initGame()); 
}

// Name: createBoard()
// Description: Attempts to initialize a board of select size.
// Preconditions: The tester attempts to create five boards.
// Postconditions: Only Boards will be created. 
//                 Should return false, true, true, false, false.
// Note: This function will be run five times.  
//   1 - 6x6 (Error Case) Returns false.
//   2 - 8x8 Board (Edge Case) Returns true.
//   3 - 10x10 Board (Normal Case) Returns true.
//   4 - 9x8 Board (Error Case) Returns false.
//   5 - 8x9 Board (Error Case) Returns false.
bool Tester::createBoard(int rows, int columns){
    Checkers theBoard(rows,columns); // The board created from the space.
    return (theBoard.initBoard() and theBoard.initGame());
}

// Name: loadGameState
// Description: Checks if the saveGamestate function works.
// Preconditions: A legal board of the right size is inputted.
// Postconditions: The board will be re-updated to match.
bool Tester::loadGameState(Checkers &checkers, CELL board[], \
  const int boardSize){
    return checkers.setGameState(board, boardSize, BPLAYER);
}

// Name: playerMove()
// Description: Decides if the Black player can only move applicable disks.
// Preconditions: A chosen player will move a disk of each color.
// Postconditions: Only one disk will move at most.
// Note: Will be used 10 times total.
// First, it will be used twice for each player to verify which disks
// that player can move.
//    1,2 - Black Player (True, False)
//    3,4 - White Player (False, True)
//    5,6 - None (False, False)
// Then, it will be used to check that only kings can move backwards.
//    7 - Black Disk (False)
//    8 - White Disk (False)
//    9 - Black King (True)
//    10 - White King (True)
bool Tester::playerMove(Checkers &checkers, PLAYER player, char diskType, \
  char dir){
    checkers.m_currPlayer = player;
    if (diskType == 'B'){
        // Black Disk/King
        if (dir == 'F'){
            // Forwards
            return checkers.play(pair<int,int>(2,3),pair<int,int>(1,4));
        } else if (dir == 'B'){
          // Backwards
          return checkers.play(pair<int,int>(2,3),pair<int,int>(3,2));
        }
    } else if (diskType == 'W') {
        // White Disk/King
        if (dir == 'F'){
            // Forwards
            return checkers.play(pair<int,int>(3,6), pair<int,int>(4, 5));
        } else if (dir == 'B') {
            // Backwards
            return checkers.play(pair<int,int>(3,6), pair<int,int>(2, 5));
        }
    }
    // Returns false if not used properly.
    return false;
}
    
// Name: boardReset()
// Description: Helper function used to reset the board.
// Preconditions: None
// Postconditions: Board is reset, can be with two disks becoming kings.
void Tester::boardReset(Checkers &checkers, char diskType, bool isKing){
    CELL testBoard[64] = {"", BCELL, "", "", "", BCELL, "", "",
                          "", "", BDISK, "", BCELL, "", "", "",
                          "", "", "", "", "", BCELL, "", BDISK,
                          WDISK, "", BCELL, "", WDISK, "", WDISK, "",
                          "", WDISK, "", BDISK, "", BCELL, "", "",
                          BCELL, "", BCELL, "", BDISK, "", BCELL, "",
                          "", WDISK, "", "", "", "", "", "",
                          "", "", "", "", "", "", "", ""};
    
    // Resets the board using setGameState, and kings possible pieces. 
    if ((isKing == true) and (diskType == 'B')){
        checkers.setGameState(testBoard, 64, BPLAYER);
        checkers.m_game[2][3] = BKING;
    } else {
        checkers.setGameState(testBoard, 64, BPLAYER);
        checkers.m_game[2][3] = BDISK;
    }
    if ((isKing == true) and (diskType == 'W')){
        checkers.setGameState(testBoard, 64, WPLAYER);
        checkers.m_game[3][6] = WKING;
    } else {
        checkers.setGameState(testBoard, 64, WPLAYER);
        checkers.m_game[3][6] = WDISK;
    }
}

// Name: jumpingTest()
// Description: Attempts a jump for each disk.
// Preconditions: None.
// Postconditions: A disk will be moved two spaces diagonally.
//                 Should only return true if the disk jumps
//                 a disk of the opposite color.
bool Tester::jumpingTest(Checkers &checkers, char diskType, char jump){
    if (diskType == 'B'){
        // Black Disk...
        checkers.m_currPlayer = BPLAYER;
        if (jump == 'B'){
            // Over Black Disk (False)
            return checkers.play(pair<int,int>(5,4),pair<int,int>(3,2));
        } else if (jump == 'W'){
            // Over White Disk (True)
            return checkers.play(pair<int,int>(4,3),pair<int,int>(2,5));
        } else if (jump == 'N'){
            // Over No Disk (False)
            return checkers.play(pair<int,int>(2,3),pair<int,int>(0,5));
        }
    } else if (diskType == 'W') {
        // White Disk...
        checkers.m_currPlayer = WPLAYER;
        if (jump == 'B'){
            // Over Black Disk (True)
            return checkers.play(pair<int,int>(3,4),pair<int,int>(5,2));
        } else if (jump == 'W'){
            // Over White Disk (False)
            return checkers.play(pair<int,int>(3,0),pair<int,int>(5,2));
        } else if (jump == 'N'){
            // Over No Disk (False)
            return checkers.play(pair<int,int>(3,4),pair<int,int>(5,6));
        }
    }
    return false;
}

// Name: kingMe()
// Description: Attempts to king a disk after reaching the end.
// Preconditions: A disk reaches the other side.
// Postconditions: Both disks become kings. Should return true both times.
// Notes: Will be run twice, one for each player.
bool Tester::kingMe(Checkers &checkers, char diskType){
    if (diskType == 'B'){
        // Black Disk is Kinged
        checkers.m_currPlayer = BPLAYER;
        checkers.play(pair<int,int>(1,2),pair<int,int>(0,3));
        if (checkers.m_game[0][3] == BKING){
            return true;
        } else {
            return false;
        }
    } else if (diskType == 'W'){
        // White Disk is Kinged
        checkers.m_currPlayer = WPLAYER;
        checkers.play(pair<int,int>(6,1),pair<int,int>(7,0));
        if (checkers.m_game[7][0] == WKING){
            return true;
        } else {
            return false;
        }
    } else {
      return false;
    }
}



int main(){
    Tester tester; // The object that interacts with the Checkers object.
    Checkers testingBoard(8, 8); // The Checkers object used for most testing.
    // Initializes testingBoard.
    const int boardSize = 64; // The size of the board (8 * 8).
    CELL testBoard[boardSize] = {"", BCELL, "", "", "", BCELL, "", "",
			                           "", "", BDISK, "", BCELL, "", "", "",
			                           "", "", "", BCELL, "", BCELL, "", BDISK,
			                           WDISK, "", BCELL, "", WDISK, "", WDISK, "",
			                           "", WDISK, "", BDISK, "", BCELL, "", "",
			                           BCELL, "", BCELL, "", BDISK, "", BCELL, "",
			                           "", WDISK, "", "", "", "", "", "",
			                           "", "", "", "", "", "", "", ""};
                                 // Sample Board for testing.
    testingBoard.initBoard();

    // Board Creation Cases
    cout << "The first group of tests we will do is creating boards." << endl;
    // Normal Board Cases
    // Nonexistent Board (Error Case)
    cout << "First is attempting to initialize an empty Checkers object." <<\
    " This should return as false." << endl;
    if (tester.createEmptyBoard() == true){  
        cout << "\n\tThe empty board test has returned as true." << endl;
    } else {
        cout << "\n\tThe empty board test has returned as false." << endl;
    }
    // 6x6 Board (Error Case)
    cout << "\nNext is a 6x6 board. This should return as false." << endl;
        if (tester.createBoard(6,6) == true){  
            cout << "\n\tThe 6x6 board test has returned as true." << endl;
        } else {
            cout << "\n\tThe 6x6 board test has returned as false." << endl;
        }
    // 8x8 Board (Edge Case)
    cout << "\nNext is creating an 8x8 board. " << \
            "This should return as true." << endl;
    if (tester.createBoard(8,8) == true){
        cout << "\n\tThe 8x8 board test has returned as true." << endl;
    } else {
        cout << "\n\tThe 8x8 board test has returned as false." << endl;
    }
    // 10x10 Board (Normal Case)
    cout << "\nThird is creating a 10x10 board. " << \
            "This should return as true." << endl;
    if (tester.createBoard(10,10) == true){
        cout << "\n\tThe 10x10 board test has returned as true." << endl;
    } else {
        cout << "\n\tThe 10x10 board test has returned as false." << endl;
    }
    // Odd Board Cases
    cout << "\nThese next board cases are for irreglar boards shapes." << endl;
    // 9x8 Board (Normal/Edge Case)
    cout << "First is a 9x8 board. This should return as false." << endl;
    if (tester.createBoard(9,8) == true){
        cout << "\tThe 9x8 board test has returned as true." << endl;
    } else {
        cout << "\n\tThe 9x8 board test has returned as false." << endl;
    }
    // 8x9 Board (Error Case)
    cout << "\nThe final board test is a 8x9 board, " <<
            "which should return false." << endl;
    if (tester.createBoard(8,9) == true){
        cout << "\n\tThe 8x9 board test has returned as true." << endl;
    } else {
        cout << "\n\tThe 8x9 board test has returned as false." << endl;
    }
  
    // Loading Game State Tests
    cout << "\n\nThe next group of tests focus on loading game states." \
    << endl;
    // Uploads Regular Board (Normal Case)
    cout << "First is a regular board. It should return true." << endl;
    if (tester.loadGameState(testingBoard, testBoard, boardSize) == true){
        cout << "\n\tThe regular load game test has returned as true." << endl;
    } else {
       cout << "\n\tThe regular load game test has returned as false."\
       << endl;
    }
    
    // Uploads A Board With A Character That Isn't A Disk (Error Case)
    // The error replaces a BCELL with a WCELL.
    testBoard[46] = WCELL;
    cout << "\nThe next test will be a cell being uploaded with a character " \
         << "that isn't a disk. It should return false." << endl;
    if (tester.loadGameState(testingBoard, testBoard, boardSize) == true){
        cout << "\n\tThe wrong character load game test has returned as true."\
         << endl;
    } else {
       cout << "\n\tThe wrong character load game test has returned as false."\
        << endl;
    }
    // Restores Board to Previous State
    testBoard[46] = BCELL;

    tester.boardReset(testingBoard, 'B', false);

    
    // Uploads Board of An Incorrect Size (Error Case) 
    // The error is that the column is the wrong size.
    CELL wrongTestBoard[boardSize-8] = {"", "", "", "", "", "", "", "",
                                    "", "", "", "", "", "", "", "",
                                    "", BCELL, "", BDISK, "", BCELL, "", BDISK,
                                     WDISK, "", "", "", WDISK, "", WDISK, "",
                                    "", WDISK, "", BDISK, "", BCELL, "", "",
                                    BCELL, "", BDISK, "", BDISK, "", BCELL, "",
                                    "", "", "", "", "", "", "", ""};
    cout << "\nThe final test is uploading a board of the wrong size. " << \
    "It should return false." << endl;
    if (tester.loadGameState(testingBoard, testBoard, (boardSize-8)) == true){
      cout << "\n\tThe wrong size load game test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe wrong size load game test has returned as false."\
      << endl;
    }
    
    // Player Moving Tests
    cout << "\n\nThis group of tests verify who is able to move which disks."\
     << endl;
    // Black Player
    cout << "The first set of tests is how black player is able to move." \
    << endl;
    cout << "\nThe first case is moving a black disk. It should return true." \
         << endl;
    if (tester.playerMove(testingBoard, BPLAYER, 'B', 'F') == true){
        cout << \
        "\n\tThe black player, black disk move test has returned as true." \
        << endl;
    } else {
        cout << \
        "\n\tThe black player, black disk move test has returned as false." \
        << endl;
    }
    tester.boardReset(testingBoard, 'B', false);        
    cout << \
    "\nThe second case is moving a white disk. It should return false."\
    << endl;
    if (tester.playerMove(testingBoard, BPLAYER, 'W', 'F') == true){
        cout << \
        "\n\tThe black player, white disk move test has returned as true."\
        << endl;
    } else {
        cout << \
        "\n\tThe black player, white disk move test has returned as false."\
         << endl;
    }
    // Moves black disk back to original position
    tester.boardReset(testingBoard, 'B', false);
    // White Player
    cout << \
    "\nThe next set of tests will see which pieces the white player can move."\
     << endl;
    cout << "\nThe first case is moving a black disk. It should return false."\
    << endl;
    if (tester.playerMove(testingBoard, WPLAYER, 'B', 'F') == true){
      cout << \
      "\n\tThe white player, black disk move test has returned as true."\
      << endl;
    } else {
      cout << \
      "\n\tThe white player, black disk move test has returned as false." \
      << endl;
    }
    cout << "\nThe second case is moving a white disk. It should return true."\
     << endl;
    if (tester.playerMove(testingBoard, WPLAYER, 'W', 'F') == true){
      cout << \
      "\n\tThe white player, white disk move test has returned as true."\
      << endl;
    } else {
      cout << \
      "\n\tThe white player, white disk move test has returned as false."\
      << endl;
    }
    tester.boardReset(testingBoard, 'W', false);
    // NONE Player
    cout << \
    "\nThe final set will see which pieces the None player is able to move." \
    << endl;
    cout << \
    "The first case is moving a black disk. It should return false." << endl;
    if (tester.playerMove(testingBoard, NONE, 'B', 'F') == true){
      cout << \
      "\n\tThe None player, black disk move test has returned as true." \
      << endl;
    } else {
      cout << \
      "\n\tThe None player, black disk move test has returned as false." \
      << endl;
    }
    cout << \
    "\nThe second case is moving a white disk. It should return false."\
    << endl;
    if (tester.playerMove(testingBoard, NONE, 'W', 'F') == true){
      cout << \
      "\n\tThe None player, white disk move test has returned as true."\
      << endl;
    } else {
      cout << \
      "\n\tThe None player, white disk move test has returned as false."\
      << endl;
    }
    
    // Moving Disk Tests
    tester.boardReset(testingBoard, 'B', false);
    tester.boardReset(testingBoard, 'W', false);
    cout << "\nAs shown in the previous set of testing, " << \
            "the white and black disks can move forward." << endl;
    cout << \
    "This next tests will verify which disk can move forwards and backwards."\
    << endl;
    // Black Disk (Forward Only, Backwards Error)
    cout << \
    "\nFirst is a normal black disk moving backwards. It should return false."\
     << endl;
    if (tester.playerMove(testingBoard, BPLAYER, 'B', 'B') == true){
      cout << "\n\tThe black disk backwards move test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe black disk backwards move test has returned as false." \
      << endl;
    }
    // White Disk (Forward Only, Backwards Error)
    cout << \
    "\nNext is a normal white disk moving backwards. It should return false."\
    << endl;
    if (tester.playerMove(testingBoard, WPLAYER, 'W', 'B') == true){
      cout << "\n\tThe white disk backwards move test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white disk backwards move test has returned as false." \
      << endl;
    }

    // Changes disks to king disks
    tester.boardReset(testingBoard, 'B', true);
    // Black King (Forward and Backward)
    cout << "\nNext is a black king moving forwards and backwards. " \
         << "It should return true both times." << endl;
    if (tester.playerMove(testingBoard, BPLAYER, 'B', 'F') == true){
      cout << "\n\tThe black king forwards move test has returned as true."\
       << endl;
    } else {
      cout << "\n\tThe black king forwards move test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'B', true);
    if (tester.playerMove(testingBoard, BPLAYER, 'B', 'B') == true){
      cout << "\n\tThe black king backwards move test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe black king backwards move test has returned as false." \
      << endl;
    }
    // White King (Forward and Backward)
    tester.boardReset(testingBoard, 'W', true);
    cout << "\nFinally is a white king moving forwards and backwards." << \
            " It should return true both times." << endl;
    if (tester.playerMove(testingBoard, WPLAYER, 'W', 'F') == true){
      cout << "\n\tThe white king forwards move test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white king forwards move test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'W', true);
    if (tester.playerMove(testingBoard, WPLAYER, 'W', 'B') == true){
      cout << "\n\tThe white king backwards move test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white king backwards move test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'W', false);
    // Jumping Disk Tests
    cout << "\n\nThis group of tests verify when disk is allowed to jump. "\
        << "These tests will be performed with both disks." << endl;
    // Jump over opposite disk (Normal Case)
    cout << "First is if a disk can jump over a disk of the opposite side. "\
    << "Both should return true." << endl;
    if (tester.jumpingTest(testingBoard, 'B', 'W') == true){
      cout << "\n\tThe black disk opposite jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe black disk opposite jump test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'B', false);
    if (tester.jumpingTest(testingBoard, 'W', 'B') == true){
      cout << "\n\tThe white disk opposite jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white disk opposite test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'W', false);
    // Jump over own disk (Error Case)
    cout << "\nNext is if a disk can jump over a disk of the same side." << \
    " Both should return false." << endl;
    if (tester.jumpingTest(testingBoard, 'B', 'B') == true){
      cout << "\n\tThe black disk same side jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe black disk same side jump test has returned as false."\
       << endl;
    }
    tester.boardReset(testingBoard, 'B', false);
    if (tester.jumpingTest(testingBoard, 'W', 'W') == true){
      cout << "\n\tThe white disk same side jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white disk same side test has returned as false." \
      << endl;
    }
    tester.boardReset(testingBoard, 'W', false);
    // Jump over nothing (Error Case)
    cout << "\nLast is if a disk can jump without a disk in between. "\
         << "Both should return false." << endl;
    if (tester.jumpingTest(testingBoard, 'B', 'N') == true){
      cout << "\n\tThe black disk blank jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe black disk blank jump test has returned as false." \
      << endl;
    }
    // Resets board.
    tester.boardReset(testingBoard, 'B', false);
    if (tester.jumpingTest(testingBoard, 'W', 'N') == true){
      cout << "\n\tThe white disk blank jump test has returned as true." \
      << endl;
    } else {
      cout << "\n\tThe white disk blank jump test has returned as false." \
      << endl;
    }
    // Resets board.
    tester.boardReset(testingBoard, 'W', false);

    // King Disk Tests
    cout << "\n\nThe final group of tests verifies if disks will become"<<\
    " kings if they reach the other side." << endl;
    // White Disk reaches end
    cout << "First is if a white disk becomes a white king. " <<\
    "It should return true." << endl;
    if (tester.kingMe(testingBoard, 'W') == true){
      cout << "\n\tThe white disk king test has returned as true." << endl;
    } else {
      cout << "\n\tThe white disk king test has returned as false." << endl;
    }
    // Resets board.
    tester.boardReset(testingBoard, 'W', false);
    // Black Disk reaches end
    cout << "\nThe final test is if a black disk becomes a black king." <<\
    " It should return true." << endl;
    if (tester.kingMe(testingBoard, 'B') == true){
      cout << "\n\tThe black disk king test has returned as true." << endl;
    } else {
      cout << "\n\tThe black disk king test has returned as false." << endl;
    }
    tester.boardReset(testingBoard, 'B', false);
    cout << "\n\nThis concludes the testing.\n" << endl;

    return 0;
}