// importing libraries i need
#include <iostream>
#include <cstdlib>
#include <string>

struct GameState {
    int playerPos = 0;
    int compPos = 0;
    bool playerTurn = true;  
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

        if (!check1 && !check2) {
            break;
        }

        std::cout << "Values must be from rolled dice. Try again.\n\n";
    }
    return {dice1, dice2}; // return both dice in a pair
} // end chooseDice

void clearScreen() {    // clear screen code from instructions
#ifdef _WIN32
    system("cls");     
#else
    system("clear");   
#endif
}

void resetGame(GameState &state, int &d1, int &d2, int &d3) {
    state.playerPos = 0;
    state.compPos = 0;
    state.playerTurn = true;
    d1 = 0;
    d2 = 0;
    d3 = 0;
}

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

// move for user
void movePlayer(GameState &state, int moveAmount) {
    state.playerPos += moveAmount;

    // if we reach the end, we win
    if (state.playerPos >= state.END_BOARD) {
    std::cout << "\nYou win!\n";
    state.playerPos = state.END_BOARD; // update to stop on last space
}

    // collision detection
    if (state.playerPos == state.compPos) {
        std::cout << "\nI sense a collision! Sending CPU back to start.\n";
        state.compPos = 0;
    }
}

void moveComputer(GameState &state, int moveAmount) {
    state.compPos += moveAmount;
    
    // if comp reaches the end, we lose
    if (state.playerPos >= state.END_BOARD) {
    std::cout << "\nCPU wins!\n";
    state.compPos = state.END_BOARD; // update to stop on last space
}

    // collision detection
    if (state.compPos == state.playerPos) {
        std::cout << "\nI sense a collision! Sending you back to start.\n";
        state.playerPos = 0;
    }
}

int main() {
    srand(time(NULL));          // seed random so numbers aren't repeated each time
    char menu;
    GameState state;
    int d1, d2, d3;
    
    while (true) {
        std::cout << "\nWelcome to the Dice Duel!\n";
        std::cout << "Select:\n\tA to print the Board\n\tB to roll for your turn\n\tC to clear the screen\n\tD to restart the game\n\tPress Q to quit.\n\n"; 
        std::cin >> menu;

        switch (menu) {

            case 'a':
            case 'A': {
                state.printBoard();
                break;
            }
            
            case 'b':
            case 'B': {      
                // roll die for user turn and display results                
                d1 = rollDie();         // stores first dice
                d2 = rollDie();         // stores second dice
                d3 = rollDie();         // stores third dice
                std::cout << d1 << " " << d2 << " " << d3 << "\n\n";
                
                // choose which die and what operation for user turn
                std::pair<int,int> move = chooseDice(d1, d2, d3);
                int dice1 = move.first;
                int dice2 = move.second;
                
                int moveAmount = chooseOperation(dice1, dice2);
                std::cout << "\nYour move amount is: " << moveAmount << "\n";
                
                // move player's piece on board and show board to reflect current state
                movePlayer(state, moveAmount); 
                state.printBoard();                   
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
                resetGame(state, d1, d2, d3);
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
