#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
#include <climits>
using namespace std;

// Function to draw the game board
void drawBoard(const vector<char>& board) {
    cout << " 1" <<  " | 2" << " | 3    " << " " << board[0] << " | " << board[1] << " | " << board[2] << "\n";
    cout << "---+---+---   " << "---+---+---\n";
    cout << " 4" <<  " | 5" << " | 6    " << " " << board[3] << " | " << board[4] << " | " << board[5] << "\n";
    cout << "---+---+---   " << "---+---+---\n";
    cout << " 7" <<  " | 8" << " | 9    " << " " << board[6] << " | " << board[7] << " | " << board[8] << "\n";
}

int checkWin(const vector<char>& board) {
    for (int i = 0; i < 9; i += 3) {
        if (board[i] != ' ' && board[i] == board[i + 1] && board[i + 1] == board[i + 2])
            return board[i] == 'X' ? 1 : 2;
    }
    for (int i = 0; i < 3; ++i) {
        if (board[i] != ' ' && board[i] == board[i + 3] && board[i + 3] == board[i + 6])
            return board[i] == 'X' ? 1 : 2;
    }
    if (board[0] != ' ' && board[0] == board[4] && board[4] == board[8])
        return board[0] == 'X' ? 1 : 2;
    if (board[2] != ' ' && board[2] == board[4] && board[4] == board[6])
        return board[2] == 'X' ? 1 : 2;
    return 0;
}

bool checkDraw(const vector<char>& board) {
    for (char cell : board)
        if (cell == ' ') return false;
    return true;
}

int evaluate(const vector<char>& board) {
    if (checkWin(board) == 2) return 1;
    if (checkWin(board) == 1) return -1;
    return 0;
}

int minimax(vector<char>& board, int depth, int alpha, int beta, bool maximizingPlayer) {
    (void)depth;
    const int score = evaluate(board);
    if (score != 0) return score;
    if (checkDraw(board)) return 0;

    if (maximizingPlayer) {
        int maxEval = INT_MIN;
        for (int i = 0; i < 9; ++i) {
            if (board[i] == ' ') {
                board[i] = 'O';
                const int eval = minimax(board, depth + 1, alpha, beta, false);
                board[i] = ' ';
                maxEval = max(maxEval, eval);
                alpha = max(alpha, eval);
                if (beta <= alpha) break;
            }
        }
        return maxEval;
    }

    int minEval = INT_MAX;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            board[i] = 'X';
            const int eval = minimax(board, depth + 1, alpha, beta, true);
            board[i] = ' ';
            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (beta <= alpha) break;
        }
    }
    return minEval;
}

int findBestMove(vector<char>& board) {
    int bestEval = INT_MIN;
    int bestMove = -1;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            board[i] = 'O';
            const int eval = minimax(board, 0, INT_MIN, INT_MAX, false);
            board[i] = ' ';
            if (eval > bestEval) {
                bestEval = eval;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

bool readInteger(int& value) {
    if (cin >> value) return true;
    if (cin.eof()) return false;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

void playGame() {
    vector<char> board(9, ' ');
    int currentPlayer = 0;
    int game = 0;

    while (game != 1 && game != 2) {
        cout << "Enter 1 for single player and 2 for double player: ";
        if (!readInteger(game)) {
            if (cin.eof()) return;
            cout << "Please enter 1 or 2.\n";
        }
    }

    while (true) {
        drawBoard(board);
        cout << endl;
        if (currentPlayer == 0 || game == 2) {
            int position;
            cout << "Player " << currentPlayer + 1 << (currentPlayer == 0 ? " [X]" : " [O]")
                 << ", enter a position (1-9): ";
            if (!readInteger(position)) {
                if (cin.eof()) return;
                cout << "Please enter a number from 1 to 9.\n";
                continue;
            }
            --position;
            if (position < 0 || position >= 9 || board[position] != ' ') {
                cout << "Invalid move. Try again.\n";
                continue;
            }
            board[position] = currentPlayer == 0 ? 'X' : 'O';
        } else {
            const int move = findBestMove(board);
            if (move < 0) return;
            board[move] = 'O';
        }
        currentPlayer = 1 - currentPlayer;

        const int winner = checkWin(board);
        if (winner != 0) {
            drawBoard(board);
            cout << "Player " << winner << " won!\n";
            break;
        }
        if (checkDraw(board)) {
            drawBoard(board);
            cout << "It's a draw!\n";
            break;
        }
    }
}

int main() {
    cout << "   === TIC-TAC-TOE ===\n\n";
    playGame();
    return 0;
}
