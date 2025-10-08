#include <iostream>
#include <vector>
#include <string>
#include <limits>

const int BOARD_SIZE = 3;
const char EMPTY_SPOT = ' ';

void displayBoard(const std::vector<std::vector<char>>& board) {
    std::cout << "\n   1   2   3" << std::endl;
    std::cout << "  -----------" << std::endl;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        std::cout << i + 1 << " | ";
        for (int j = 0; j < BOARD_SIZE; ++j) {
            std::cout << board[i][j] << " | ";
        }
        std::cout << "\n  -----------" << std::endl;
    }
    std::cout << std::endl;
}

bool checkWin(const std::vector<std::vector<char>>& board, char playerMark) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board[i][0] == playerMark && board[i][1] == playerMark && board[i][2] == playerMark) {
            return true;
        }
        if (board[0][i] == playerMark && board[1][i] == playerMark && board[2][i] == playerMark) {
            return true;
        }
    }
    if (board[0][0] == playerMark && board[1][1] == playerMark && board[2][2] == playerMark) {
        return true;
    }
    if (board[0][2] == playerMark && board[1][1] == playerMark && board[2][0] == playerMark) {
        return true;
    }

    return false;
}

bool checkDraw(const std::vector<std::vector<char>>& board) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == EMPTY_SPOT) {
                return false; 
            }
        }
    }
    return true; 
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::vector<std::vector<char>> board(BOARD_SIZE, std::vector<char>(BOARD_SIZE, EMPTY_SPOT));
    char currentPlayer = 'o';
    int row, col;
    bool gameOver = false;
    
    std::cout << "--- Tic-Tac-Toe Game Started ---" << std::endl;
    std::cout << "Player 1 is 'o', Player 2 is 'x'." << std::endl;
    
    while (!gameOver) {
        displayBoard(board);
        std::cout << "Player " << (currentPlayer == 'o' ? "1 ('o')" : "2 ('x')") << "'s turn." << std::endl;
        
        bool validMove = false;
        while (!validMove) {
            std::cout << "Enter row and column (e.g., 1 3 for top-right): ";
            if (!(std::cin >> row >> col)) {
                std::cout << "Invalid input. Please enter two numbers (row and column)." << std::endl;
                clearInput();
                continue;
            }

            if (row < 1 || row > BOARD_SIZE || col < 1 || col > BOARD_SIZE) {
                std::cout << "Invalid position. Row and column must be between 1 and " << BOARD_SIZE << "." << std::endl;
                clearInput();
                continue;
            }

            int r = row - 1;
            int c = col - 1;
            if (board[r][c] != EMPTY_SPOT) {
                std::cout << "That spot is already taken. Try again." << std::endl;
                clearInput();
                continue;
            }
            board[r][c] = currentPlayer;
            validMove = true;
        }

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            std::cout << "========================================" << std::endl;
            std::cout << "WINNER! Player " << (currentPlayer == 'o' ? "1 ('o')" : "2 ('x')") << " has won the game!" << std::endl;
            std::cout << "========================================" << std::endl;
            gameOver = true;
        } 

        else if (checkDraw(board)) {
            displayBoard(board);
            std::cout << "========================================" << std::endl;
            std::cout << "Game drawn! No more moves possible." << std::endl;
            std::cout << "========================================" << std::endl;
            gameOver = true;
        }

        else {
            currentPlayer = (currentPlayer == 'o' ? 'x' : 'o');
        }
    }

    std::cout << "\nGame finished. Thank you for playing." << std::endl;
    return 0;
}
