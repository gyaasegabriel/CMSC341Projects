// UMBC - CMSC 341 - Fall 2025 - Proj0
/********************************************
 ** File: checkers.cpp
 ** Project: CMSC 341, Project 0 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 8/29/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file contains the Checkers class,
 ** which allows the creation of the board
 ** and contributes to manage it.
 ********************************************/
#include "checkers.h"
// Name: Checkers()
// Description: Creates a checkers object.
// Preconditions: None.
// Postconditions: Creates an empty checkers object.
Checkers::Checkers(){
    // Blank Constructor for Checkerboard
    m_numRows = 0;
    m_numColumns = 0;
    // Find a new way to create the board.
    m_game = new CELL*[m_numRows];
    // Set m_game to a pointer array with dynamic memory.
    // Loop through that array to set each value as an array of cells.
    for (int i = 0; i < m_numRows; i++){
        m_game[i] = new CELL[m_numColumns];
    }
    for (int i = 0; i < m_numRows; i++){
        for (int j = 0; j < m_numColumns; j++){
            m_game[i][j] = WCELL;
        }
    }
    m_currPlayer = NONE;
    m_whiteDisks = 0;
    m_blackDisks = 0;
}

// Name: Checkers(int, int)
// Description: Creates a checkers object.
// Preconditions: None.
// Postconditions: Creates checkers object complete with rows and columns.
Checkers::Checkers(int rows, int columns){
    // Prevents the user from creating a board
    // that has less than eight columns or rows.
    m_numRows = rows;
    m_numColumns = columns;
    // Creates the data structure to hold the board.
    m_game = new CELL*[m_numRows];
    for (int i = 0; i < m_numRows; i++){
        m_game[i] = new CELL[m_numColumns];
    }
    for (int i = 0; i < m_numRows; i++){
        for (int j = 0; j < m_numColumns; j++){
        m_game[i][j] = ' ';
      }
    }
    // Assigns the starting player (in this case, Black.)
    m_currPlayer = BPLAYER;
    // Calculates the appropriate number of disks for the board size.
    m_whiteDisks = (3 * m_numColumns) / 2;
    m_blackDisks = (3 * m_numColumns) / 2;
}

// Name: ~Checkers()
// Description: Deletes Checkers object.
// Preconditions: A Checkers object exists.
// Postconditions: Deletes the Checkers object.
Checkers::~Checkers(){
    // Deallocates memory.
    clear();
    // Sets all remaining member variables to zero.
    m_numColumns = 0;
    m_numRows = 0;
    m_whiteDisks = 0;
    m_blackDisks = 0;
}

// Name: clear()
// Description: Deallocates all memory and reinitializes member variables.
// Preconditions: Checkers object exists.
// Postconditions: Checkers object becomes clear.
void Checkers::clear(){
    // Loops through and deallocates game grid.
    for (int i = 0; i < m_numRows; i++){
        for (int j = 0; j < m_numColumns; j++){
          // Clears individual cells of their values.
          m_game[i][j] = BCELL;
        }
      // Deallocates each row.
      delete[] m_game[i];
    }
    // Deallocates the entire table.
    delete[] m_game;
    // Reinitializes the player and disk count to default.
    m_currPlayer = NONE;
    m_whiteDisks = ((3 * m_numColumns) / 2); 
    m_blackDisks = ((3 * m_numColumns) / 2);
}

// Name: initBoard()
// Description: Adds the checkerboard so that it has numbered rows/columns 
//              and black and white spaces.
// Preconditions: None.
// Postconditions: A board is created without disks.
bool Checkers::initBoard(){
  // Prevents the creation of a unusable board.
    if ((m_numRows < 8) or (m_numColumns < 8)){
        return false;
    }
    if (((m_numRows % 2) == 1) or ((m_numColumns % 2) == 1)){
        return false;
    }
    int startNum = 0; // The first black/white space in the corresponding row.
    // Creates white spaces.
    for (int i = 0; i < m_numRows; i++){
        if (i % 2 == 0){
            startNum = 0;
        } else {
            startNum = 1;
        }
        for (int j = startNum; j < m_numColumns; j+=2){
            m_game[i][j] = WCELL;
        }
    }
    // Creates black spaces.
    for (int i = 0; i < m_numRows; i++){
        if (i % 2 == 0){
            startNum = 1;
        } else {
            startNum = 0;
        }
        for (int j = startNum; j < m_numColumns; j+=2){
            m_game[i][j] = BCELL;
        }
    }  
  return true;
}

// Name: reportLostDisks()
// Description: Displays the number of lost disks.
// Preconditions: A turn has been completed.
// Postconditions: The number of lost disks on both sides will be printed.
void Checkers::reportLostDisks(){
    cout << "White player lost disks: " << \
        (((3 * m_numColumns)/2) - m_whiteDisks) << endl;
    cout << "Black player lost disks: " << \
       (((3 * m_numColumns)/2) - m_blackDisks) << endl;
}

// Name: initGame()
// Description: Creates a checkers object.
// Preconditions: Board and game is fully created.
// Postconditions: Board chips are added to the board, and the game starts.
bool Checkers::initGame(){
    // Prevents the creation of a unusable board.
    if ((m_numRows < 8) or (m_numColumns < 8)){
        return false;
    }
    if ((m_numColumns % 2) == 1){
       return false;
    }
    // Adds disks in initial positions
    int startNum; // The position of the first black disk space in each row.
    int revStartNum; // The y coordinate of the white disk space in each row.
    for (int i = 0; i < 3; i++){
        if (i % 2 == 0){
            startNum = 1;
            revStartNum = 0;
        } else {
            startNum = 0;
            revStartNum = 1;
        }
        for (int j = startNum; j < m_numColumns; j+=2){
            m_game[i][j] = WDISK;
            m_game[m_numRows-1-i][revStartNum] = BDISK;
            revStartNum += 2;
        } 
    }
    return true;
}

// Name: play()
// Description: Moves a selected chess piece to a possible place.
// Preconditions: A disk is selected.
// Postconditions: The disk is either moved if possible, or returned as false.
bool Checkers::play(pair<int,int> origin, pair<int,int> destination){
    int disk_x = origin.first; // The X coordinate of the moving disk.
    int disk_y = origin.second; // The Y coordinate of the moving disk.
    int dest_x = destination.first; // The X coordinate of the destination.
    int dest_y = destination.second; // The Y coordinate of the destination.
    int jump_x = (disk_x + dest_x) / 2; // The opponent's disk_x. For jumps.
    int jump_y = (disk_y + dest_y) / 2; // The opponent's disk_y. For jumps.
    CELL diskType = m_game[disk_x][disk_y]; // The type of disk
    // Cells are designed as m_game[Up<->Down][Left<->Right]

    // Removes all attempts to move a nonexistent disk.
    if ((diskType == BCELL) or (diskType == WCELL)){
        cout << "No disk in space." << endl;
        return false;
    }
    // Checks that the player is moving the right disk.
    if ((m_currPlayer != BPLAYER) and \
       ((diskType == BDISK) or (diskType == BKING))) {
        return false;
    }
    if ((m_currPlayer != WPLAYER) and \
       ((diskType == WDISK) or (diskType == WKING))) {
        return false;
    } 
    // Checks if the destination is in the same lane(s).
    if ((disk_x == dest_x) or (disk_y == dest_y)){
        return false;
    }
  // Prevents the user from moving the piece too far.
    if ((((disk_x - dest_x)  > 2) or ((dest_x - disk_x) > 2)) or \
       (((disk_y - dest_y)  > 2) or ((dest_y - disk_y) > 2))){
        return false;
    } else if ((((disk_x - dest_x) == 2) or ((dest_x - disk_x) == 2)) and \
              (((disk_y - dest_y ) == 2) or ((dest_y - disk_y) == 2))){
        if (diskType == WDISK){
            // White Disk
            // Checks if it's going the right direction (Up, in this case).
            if (dest_x < disk_x){
                return false;
            }
            // Decrements the black disks if there is a space that exists.
            // Returns false if the space isn't oppupied by a black disk.
            if ((m_game[jump_x][jump_y] == BDISK) or \
                (m_game[jump_x][jump_y] == BKING)){
                m_blackDisks--;
            } else {
                return false;
            }
        } else if (diskType == BDISK){
            // Black Disk
            // Checks if it's going the right direction (Down, in this case).
            if (dest_x > disk_x){
                return false;
            }
            // Decrements the white disks if there is a space that exists.
            // Returns false if the space isn't oppupied by a white disk.
            if ((m_game[jump_x][jump_y] == WDISK) or \
                (m_game[jump_x][jump_y] == WKING)){
                m_whiteDisks--;
            } else {
               return false;
            }
        } else if (diskType == WKING){
            // White King
            // No need to check direction.
            // Decrements the black disks if there is a space that exists.
            // Returns false if the space isn't oppupied by a black disk.
            if ((m_game[jump_x][jump_y] == BDISK) or \
                (m_game[jump_x][jump_y] == BKING)){
                m_blackDisks--;
            } else {
              return false;
            }
        } else if (diskType == BKING) {
            // Black King
            // No need to check direction.
            // Decrements the white disks if there is a space that exists.
            // Returns false if the space isn't oppupied by a white disk.
            if ((m_game[jump_x][jump_y] == WDISK) or \
                (m_game[jump_x][jump_y] == WKING)){
                m_whiteDisks--;
            } else {
                return false;
            }
        } else {
           // Returns false if the player tries to move a non-existent disk.
           return false;
        }
        // Sets the disks in the correct positions.
        m_game[jump_x][jump_y] = BCELL;
        m_game[disk_x][disk_y] = BCELL;
        m_game[dest_x][dest_y] = diskType;
        // Kings the current disk if they reach the other end.
        if ((diskType == BDISK) and (jump_x == 0)){
            m_game[dest_x][dest_y] = BKING;
        }
        if ((diskType == WDISK) and (jump_x == m_numColumns-1)){
           m_game[dest_x][dest_y] = WKING;
        }
        // Assigns the next turn's player.
        // Also prevents the NONE player from making any moves.
        if (m_currPlayer == BPLAYER){
            m_currPlayer = WPLAYER;
            return true;
        } else if (m_currPlayer == WPLAYER){
            m_currPlayer = BPLAYER;
            return true;
        } else {
            return false;
        }
    } else if ((((disk_x - dest_x ) == 1) or ((dest_x - disk_x) == 1)) and \
               (((disk_y - dest_y ) == 1) or ((dest_y - disk_y) == 1))){
        // Moves disk if it's a normal move after checking more issues.
        if ((diskType == WDISK) and (dest_x < disk_x)){
            return false;
        } else if ((diskType == BDISK) and (dest_x > disk_x)){
           return false;
        }
        // Assigns disks to their new positions.
        if (m_game[dest_x][dest_y] == BCELL){
            m_game[disk_x][disk_y] = BCELL;
            m_game[dest_x][dest_y] = diskType;
            // Kings disks if needed.
            if ((diskType == BDISK) and (dest_x == 0)){
                m_game[dest_x][dest_y] = BKING;
            } else if ((diskType == WDISK) and (dest_x == m_numColumns-1)){
	             m_game[dest_x][dest_y] = WKING;
            }
            // Assigns the next turn's player.
            // Also prevents the NONE player from making any moves.
            if (m_currPlayer == BPLAYER){
	              m_currPlayer = WPLAYER;
	              return true;
            } else if (m_currPlayer == WPLAYER){
	              m_currPlayer = BPLAYER;
	              return true;
            } else {
	              return false;
            }
        }
        return false;
    } 
    // If none of the conditionals are hit, automatically returns false.
    return false;
}

// Name: setGameState()
// Description: Loads a saved game state, given the board, its length,
//              and the current turn player.
// Preconditions: A game state is uploaded.
// Postconditions: Creates a board with that game state.
bool Checkers::setGameState(CELL game[], int n, PLAYER player){
    int wDisks = 0; // Number of white disks found in game.
    int bDisks = 0; // Number of black disks found in game.
    int gameLength = 0; // Counts up to n to get its values.
    // Prevents any states of a different board shape to be loaded in.
    if (n != (m_numRows * m_numColumns)) {
        return false;
    }
    for (int i = 0; i < m_numRows; i++){
        for (int j = 0; j < m_numColumns; j++){
            if ((m_game[i][j] != game[gameLength]) and \
            (game[gameLength] != "")){
                // Assigns new characters
                if ((game[gameLength] == BDISK) or (game[gameLength] == BKING)\
                or (game[gameLength] == WDISK) or (game[gameLength] == WKING)\
                or (game[gameLength] == BCELL)){
                    if (m_game[i][j] != WCELL){ 
                        m_game[i][j] = game[gameLength];
                    }
                } else {
                    // Returns false for all not accepted characters
                    return false;
                }
             }
            gameLength++;
        }
    }
    // Checks if the game state for the current number of disks.
    for (int i = 0; i < m_numRows; i++){
        for (int j = 0; j < m_numColumns; j++){
            if ((m_game[i][j] == WDISK) or (m_game[i][j] == WKING)){
	              wDisks++;
            } else if ((m_game[i][j] == BDISK) or (m_game[i][j] == BKING)){
	              bDisks++;
            }
        }
    }
    // Checks if the board is empty or only one side has disks.
    if ((wDisks == 0) or (bDisks == 0)){
        return false;
    }
    // Checks if any side has more disks than allowed.
    if ((((wDisks > (3 * m_numColumns)/2)) or \
         (bDisks > (3 * m_numColumns)/2))){
        return false;
    } else {
        m_blackDisks = bDisks;
        m_whiteDisks = wDisks;
        m_currPlayer = player;
        return true;
    }
    // Returns false if nothing else already returns it.
    return false;
}

// Name: dumpGame()
// Description: Serves to assist with debugging.
// Preconditions: None.
// Postconditions: Dumps the current game.
void Checkers::dumpGame(){
    if (m_numRows > 0 && m_numColumns > 0 && m_game != nullptr){
        cout << "  ";
        for (int k=0;k<m_numColumns;k++){
            cout << k << " ";
        }
        cout << endl;
        for (int i=1;i <= m_numRows;i++){
            cout << i-1 << " ";
            for (int j=1;j<=m_numColumns;j++){
                cout << m_game[i-1][j-1];
            }
            cout << endl;
        }
        cout << endl;
    }
}
