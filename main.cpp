// importing libraries i need
#include <iostream>
#include <cstdlib>
#include <string>

struct GameState {
    int playerPos = 0;
    int compPos = 0;
    bool playerTurn = true;  
    bool gameOver = false;
    const int END_BOARD = 40;
    
    void printBoard() {
        std::cout << "\nCurrent Board\n====================\n\n";
        for (int i = 0; i < END_BOARD; i++) {
            if (playerPos == i && compPos == i) std::cout << "🁫"; // Both Occupy
            if (playerPos == i && compPos != i) std::cout << "🁪"; // Player Occupies
            if (playerPos != i && compPos == i) std::cout << "🁤"; // Computer Occupies
            if (playerPos != i && compPos != i) std::cout << "🁣"; // Empty Space
        } // end loop
        std::cout << "\n\n====================\n\n";
    } // end printBoard
}; // end GameState

int rollDie() {
    return (rand() % 8) + 1;
} // end rollDie

std::pair<int,int> chooseDice(int d1, int d2, int d3) {
    int dice1, dice2;           // dice chosen for turn
    
    while (true) {
        std::cout << "Choose which dice you want to play!\n";
        std::cout << "Enter value rolled then press ENTER.\n";
        
        std::cout << "\tFirst dice: ";
        std::cin >> dice1;
        bool check1 = (dice1 != d1 && dice1 != d2 && dice1 != d3);

        std::cout << "\tSecond dice: ";
        std::cin >> dice2;
        bool check2 = (dice2 != d1 && dice2 != d2 && dice2 != d3);

        if (check1 || check2) {
            std::cout << "\nValues must be from rolled dice. Try again.\n\n";
            continue;
        }

        // can't pick same die that's not rolled twice
        if (dice1 == dice2) {
            int count = 0;
            if (d1 == dice1) count++;
            if (d2 == dice1) count++;
            if (d3 == dice1) count++;

            if (count == 1) {
                std::cout << "\nThis die was not rolled twice. Try again.\n\n";
                continue;
            }
        }
        break;
    }
    return {dice1, dice2}; // return both dice in a pair
} // end chooseDice

// player chooses operation used for turn
int chooseOperation(int d1, int d2) {       // use BITWISE operations
    char operation;

    while (true) {
        std::cout << "\nChoose operation to apply:\n";
        std::cout << "\tA) AND\n";
        std::cout << "\tO) OR\n";
        std::cout << "\tX) XOR\n";
        std::cout << "Enter choice: ";
        std::cin >> operation;

        switch (operation) {
            case 'a':
            case 'A':
                return d1 & d2;  // AND

            case 'o':
            case 'O':
                return d1 | d2;  // OR

            case 'x':
            case 'X':
                return d1 ^ d2;  // XOR

            default:
                std::cout << "Please select AND OR or XOR. Try again.\n";
        }
    }
}

// move user's piece on board
bool movePlayer(GameState &state, int moveAmount) {
    state.playerPos += moveAmount;

    // if we reach the end, we win
    if (state.playerPos >= state.END_BOARD) {
        std::cout << "\nYou win!\n";
        state.playerPos = state.END_BOARD;  // update to stop on last space
        state.gameOver = true;              // game over so collision doesn't happen
        return true;
    }

    // collision detection only if player moves from their spot
    if (moveAmount > 0 && state.playerPos == state.compPos) {
        std::cout << "\nI sense a collision! Sending CPU back to start.\n";
        state.compPos = 0;
    }
    return false; // return if game not over
}

// move computer's piece on board
bool moveComputer(GameState &state, int moveAmount) {
    state.compPos += moveAmount;
    
    // if comp reaches the end, we lose
    if (state.compPos >= state.END_BOARD) {
        std::cout << "\nCPU wins!\n";
        state.compPos = state.END_BOARD;    // update to stop on last space
        state.gameOver = true;              // game over so collision doesn't happen
        return true;
    }

    // collision detection only if player moves from their spot
    if (moveAmount > 0 && state.playerPos == state.compPos) {
        std::cout << "\nI sense a collision! Sending you back to start.\n";
        state.playerPos = 0;
    }
    return false; // return if game not over
}

// player's turn!
bool playerTurn(GameState &state) {
    // roll die for user turn and display results                
    int d1 = rollDie();         // stores first dice
    int d2 = rollDie();         // stores second dice
    int d3 = rollDie();         // stores third dice
    std::cout << "\nYou rolled: " << d1 << " " << d2 << " " << d3 << "\n\n";
                
    // choose which die and what operation for user turn
    std::pair<int,int> move = chooseDice(d1, d2, d3);
    int dice1 = move.first;
    int dice2 = move.second;
                
    int spaces = chooseOperation(dice1, dice2);
    std::cout << "\nYou moved " << spaces << " spaces.\n";
                
    // move player's piece on board and show board to reflect current state
    if (movePlayer(state, spaces)) {
        state.printBoard();
        return true;
    }
    state.printBoard();
    return false; // if game not over
}

// computer's turn!
bool cpuTurn (GameState &state) {
    // start of CPU's turn, plays without output except to show board after turn is complete
    int c1 = rollDie();         // stores first dice
    int c2 = rollDie();         // stores second dice
    int c3 = rollDie();         // stores third dice
    std::cout << "CPU rolled: " << c1 << " " << c2 << " " << c3 << "\n\n";
                
    // pick largest dice for CPU turn
    int largest = c1;
    if (c2 > largest) largest = c2;
    if (c3 > largest) largest = c3;

    // find the smallest dice for CPU turn
    int smallest = c1;
    if (c2 < smallest) smallest = c2;
    if (c3 < smallest) smallest = c3;

    // tries all 3 operations
    int andOp = largest & smallest;
    int orOp  = largest | smallest;
    int xorOp = largest ^ smallest;

    // picks the biggest move
    int spaces = orOp;
    if (andOp > spaces) spaces = andOp;
    if (xorOp > spaces) spaces = xorOp;   
    std::cout << "\nCPU moved " << spaces << " spaces.\n";
                
    // move computer's piece on board and show board to reflect current state
    if (moveComputer(state, spaces)) {
        state.printBoard();
        return true;
    }
    state.printBoard();
    return false;
}


// ************* helper menu functions **************

// clear screen code from instructions
void clearScreen() {    
#ifdef _WIN32
    system("cls");     
#else
    system("clear");   
#endif
}

// reset game option for user on menu
void resetGame(GameState &state) {
    state.playerPos = 0;
    state.compPos = 0;
    state.playerTurn = true;
}

int main() {
    srand(time(NULL));          // seed random so numbers aren't repeated each time
    char menu;
    GameState state;
    int d1, d2, d3;
    
    while (true) {
        std::cout << "\nWelcome to the Dice Duel!\n";
        std::cout << "Select:\n\tA to print the Board\n\tB to play a turn with the CPU\n\tC to clear the screen\n\tD to restart the game\n\tPress Q to quit.\n\n"; 
        std::cin >> menu;

        switch (menu) {

            case 'a':
            case 'A': {
                state.printBoard();
                break;
            }
            
            case 'b':
            case 'B': {   
                // player turn   
                if (playerTurn(state)) {
                    std::cout << "\n--- Restarting game ---\n";
                    resetGame(state);
                    break;    
                } 

                // CPU turn
                if (cpuTurn(state)) {
                    std::cout << "\n--- Restarting game ---\n";
                    resetGame(state);
                    break; 
                }
                break;
            }

            case 'c':
            case 'C': {
                clearScreen();
                break;
            }
                
            case 'd':
            case 'D': {
                clearScreen();
                resetGame(state);
                std::cout << "\n---- Restart Complete ----\n";
                break;
            }

            case 'q':
            case 'Q': {
                std::cout << "\nGoodbye!";
                return 0;
            }
            
            default: {
                std::cout << "\nPlease select an option from the menu. Try again.\n";
                break;
            }
        }
    }
}
