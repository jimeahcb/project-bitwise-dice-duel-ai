// importing libraries i need
#include <iostream>
#include <cstdlib>
#include <string>

// global variables
int nodesVisited = 0;
int nodesPerDepth[6] = {0};

struct GameState {
    int playerPos = 0;
    int compPos = 0;
    bool playerTurn = true;  
    bool gameOver = false;
    int END_BOARD = 40;
    int lastRoll1, lastRoll2, lastRoll3;
    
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

// move player's piece on board
bool movePlayer(GameState &state, int moveAmount) {
    state.playerPos += moveAmount;

    // if we reach the end, we win
    if (state.playerPos >= state.END_BOARD) {
        std::cout << "\nYou win!\n";
        state.playerPos = state.END_BOARD;  // update to stop on last space
        state.gameOver = true;              // game over so collision doesn't happen
        return true;
    }

    // collision detection only if player actually moves from their spot
    if (moveAmount > 0 && state.playerPos == state.compPos) {
        std::cout << "\nI sense a collision! Sending CPU back to start.\n";
        state.compPos = 0;
    }
    return false; // return if game not over
}

// player's turn!
bool playerTurn(GameState &state) {
    // roll die for user turn and display results                
    int d1 = rollDie();         // stores first dice
    int d2 = rollDie();         // stores second dice
    int d3 = rollDie();         // stores third dice
    state.lastRoll1 = d1;
    state.lastRoll2 = d2;
    state.lastRoll3 = d3;

    std::cout << "\nYou rolled: " << d1 << " " << d2 << " " << d3 << "\n\n";
                
    // choose which die and what operation for player turn
    std::pair<int,int> move = chooseDice(d1, d2, d3);
    int dice1 = move.first;
    int dice2 = move.second;
                
    int spaces = chooseOperation(dice1, dice2);
    std::cout << "\nYou moved " << spaces << " spaces.\n";
                
    // move player's piece on board and print board to reflect current state
    if (movePlayer(state, spaces)) {
        state.printBoard();
        return true;
    }
    state.printBoard();
    return false; // if game not over
}






// ************ beginning of minimax implementation ************

/* Step 1: Generate Future Game Board */
void generateBoardCPU(GameState state, int moves[3], GameState nextStates[3]) {
    for (int i = 0; i < 3; i++) {
        nextStates[i] = state;                 // copy current state
        nextStates[i].compPos += moves[i];     
    }
}

void generateBoardPlayer(GameState state, GameState nextStates[3]) {
    int playerMoves[3] = {1, 5, 9};

    for (int i = 0; i < 3; i++) {
        nextStates[i] = state;
        nextStates[i].playerPos += playerMoves[i];
    }
}

// Step 2: Evaluate Terminal States
// Objective: Assign utility values to the terminal nodes of the game tree.
// Details: These values represent the outcome of the game (win, lose, or draw).

bool isTerminal(const GameState &state) {
    if (state.playerPos >= state.END_BOARD) {
        return true;
    }

    if (state.compPos >= state.END_BOARD) {
        return true;
    }

    return false;
}

int evaluate(const GameState &state) {
    if (state.compPos >= state.END_BOARD) {
        return 1000;  // odds in cpu favor
    }   else if (state.playerPos >= state.END_BOARD) {
        return -1000; // odds in player favor
    }   
    int score = 0;

    // reward being further ahead
    score += (state.compPos - state.playerPos);

    // consider collision, but not too risky
    if (state.compPos == state.playerPos) {
        score += 50;
    }   
    return score;
}

/* Step 3: Propagate Utility Values Upwards
Objective: Starting from the terminal nodes, propagate the utility values upwards through the tree.
Details: For each non-terminal node:
If it's the maximizing player's turn, select the maximum value from the child nodes.
If it's the minimizing player's turn, select the minimum value from the child nodes. */

int minimax(GameState state, int depth, bool maximizing, int trialMoves[3]) {
    // for node log
    nodesVisited++;
    nodesPerDepth[depth]++;
    // if we're at terminal state, stop game and evaluate board
    if (isTerminal(state) || depth == 0) {
        return evaluate(state);
    }   
    
    GameState next[3];

    // cpu maximizing
    if (maximizing) {
        generateBoardCPU(state, trialMoves, next);

        int best = -100000;
        int trialCPUMoves[3] = {1, 2, 3};

        for (int i = 0; i < 3; i++) {
            int value = minimax(next[i], depth - 1, false, trialCPUMoves);
            if (value > best) best = value;
        }
        return best;
    }
    // player minimizing
    else {
        GameState nextPlayer[3];
        generateBoardPlayer(state, nextPlayer);

        int best = 100000;
        int trialCPUMoves[3] = {1, 2, 3};

        for (int i = 0; i < 3; i++) {
            int value = minimax(nextPlayer[i], depth - 1, true, trialCPUMoves);
            if (value < best) best = value;
        }
        return best;
    }
}

// IMPLEMENT WITH OUR CURRENT CPU TURN FUNCTION
// Step 4: Select Optimal Move
// Objective: At the root of the game tree, the maximizing player selects the move that leads to the highest utility value. 
int chooseCompMove(GameState state, int moves[3]) {
    // reset node logs
    nodesVisited = 0;

    for (int i = 0; i < 10; i++) {
        nodesPerDepth[i] = 0;
    }

    GameState nextStates[3];
    generateBoardCPU(state, moves, nextStates);

    int bestScore = -100000;
    int bestMove = moves[0];

    for (int i = 0; i < 3; i++) {
        int score = minimax(nextStates[i], 2, false, moves);

        if (score > bestScore) {
            bestScore = score;
            bestMove = moves[i];
        }
    }
    
    // node count logs at different depths
    std::cout << "\n===== Minimax Analysis Log =====\n";
    std::cout << "Total nodes visited: " << nodesVisited << "\n";
    for (int d = 0; d < 5; d++) {
        if (nodesPerDepth[d] > 0) {
            std::cout << "Depth " << d << ": " << nodesPerDepth[d] << " nodes\n";
        }
    }
    std::cout << "====================\n";
    return bestMove;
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

// computer's turn!
bool cpuTurn (GameState &state) {
    // start of CPU's turn, plays without output except to show board after turn is complete
    int c1 = rollDie();         // stores first dice
    int c2 = rollDie();         // stores second dice
    int c3 = rollDie();         // stores third dice
    std::cout << "CPU rolled: " << c1 << " " << c2 << " " << c3 << "\n\n";
                
    // generate moves
    int moves[3];
    moves[0] = c1 & c2;
    moves[1] = c1 | c2;
    moves[2] = c1 ^ c2;

    // call minimax
    int spaces = chooseCompMove(state, moves);   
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
// ***************************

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