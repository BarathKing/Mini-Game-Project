
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────────
//  CONSTANTS & GLOBALS
// ─────────────────────────────────────────────
const char EMPTY = ' ';
const char X     = 'X';
const char O     = 'O';

char  board[3][3];          // 3x3 game board
int   scoreX    = 0;
int   scoreO    = 0;
int   scoreDraw = 0;

// ─────────────────────────────────────────────
//  UTILITY HELPERS
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char ch = '-', int w = 44) {
    cout << "  " << string(w, ch) << "\n";
}

// ─────────────────────────────────────────────
//  BOARD OPERATIONS
// ─────────────────────────────────────────────
void initBoard() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = EMPTY;
}

void displayBoard(const string& p1, const string& p2) {
    clearScreen();
    printLine('=');
    cout << "         TIC  TAC  TOE\n";
    printLine('=');

    // Score
    cout << "  " << p1 << " [X]: " << scoreX
         << "   Draw: " << scoreDraw
         << "   " << p2 << " [O]: " << scoreO << "\n\n";

    // Position guide on left, board on right
    cout << "   Positions :      Board :\n";
    cout << "   1 | 2 | 3        ";
    for (int c = 0; c < 3; c++) {
        cout << " " << board[0][c] << " ";
        if (c < 2) cout << "|";
    }
    cout << "\n";

    cout << "   ---------        ";
    cout << "-----------\n";

    cout << "   4 | 5 | 6        ";
    for (int c = 0; c < 3; c++) {
        cout << " " << board[1][c] << " ";
        if (c < 2) cout << "|";
    }
    cout << "\n";

    cout << "   ---------        ";
    cout << "-----------\n";

    cout << "   7 | 8 | 9        ";
    for (int c = 0; c < 3; c++) {
        cout << " " << board[2][c] << " ";
        if (c < 2) cout << "|";
    }
    cout << "\n\n";
    printLine();
}

// Convert position 1-9 to row/col
bool posToRC(int pos, int& row, int& col) {
    if (pos < 1 || pos > 9) return false;
    row = (pos - 1) / 3;
    col = (pos - 1) % 3;
    return true;
}

bool makeMove(int pos, char player) {
    int row, col;
    if (!posToRC(pos, row, col)) return false;
    if (board[row][col] != EMPTY) return false;
    board[row][col] = player;
    return true;
}

// ─────────────────────────────────────────────
//  WIN / DRAW DETECTION
// ─────────────────────────────────────────────
bool checkWin(char player) {
    // Rows & Columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    // Diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;
    return false;
}

bool checkDraw() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == EMPTY) return false;
    return true;
}

// ─────────────────────────────────────────────
//  AI — MINIMAX ALGORITHM
// ─────────────────────────────────────────────
int minimax(bool isMaximizing) {
    if (checkWin(O)) return  10;
    if (checkWin(X)) return -10;
    if (checkDraw()) return   0;

    if (isMaximizing) {
        int best = -1000;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == EMPTY) {
                    board[r][c] = O;
                    best = max(best, minimax(false));
                    board[r][c] = EMPTY;
                }
        return best;
    } else {
        int best = 1000;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == EMPTY) {
                    board[r][c] = X;
                    best = min(best, minimax(true));
                    board[r][c] = EMPTY;
                }
        return best;
    }
}

int getBestMove() {
    int bestVal = -1000, bestPos = -1;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == EMPTY) {
                board[r][c] = O;
                int moveVal = minimax(false);
                board[r][c] = EMPTY;
                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    bestPos = r * 3 + c + 1;  // 1-9
                }
            }
        }
    }
    return bestPos;
}

// ─────────────────────────────────────────────
//  GAME MODES
// ─────────────────────────────────────────────

// ── MODE 1: 2-Player ──
void twoPlayerGame() {
    string p1, p2;
    cout << "\n  Enter Player 1 Name (X) : "; cin.ignore(); getline(cin, p1);
    cout << "  Enter Player 2 Name (O) : "; getline(cin, p2);

    char replay = 'y';
    while (tolower(replay) == 'y') {
        initBoard();
        char currentPlayer = X;
        string currentName = p1;
        bool gameOver = false;

        while (!gameOver) {
            displayBoard(p1, p2);
            cout << "  " << currentName << "'s turn [" << currentPlayer << "]\n";
            cout << "  Enter position (1-9) : ";

            int pos;
            while (!(cin >> pos) || !makeMove(pos, currentPlayer)) {
                cout << "  [!] Invalid move. Enter a free position (1-9) : ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (checkWin(currentPlayer)) {
                displayBoard(p1, p2);
                printLine('*');
                cout << "  🏆  " << currentName << " WINS! Congratulations!\n";
                printLine('*');
                (currentPlayer == X) ? scoreX++ : scoreO++;
                gameOver = true;
            } else if (checkDraw()) {
                displayBoard(p1, p2);
                printLine('*');
                cout << "  🤝  It's a DRAW! Well played both!\n";
                printLine('*');
                scoreDraw++;
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == X) ? O : X;
                currentName   = (currentPlayer == X) ? p1 : p2;
            }
        }

        cout << "\n  Play again? (y/n) : ";
        cin >> replay;
    }
}

// ── MODE 2: vs AI ──
void vsAIGame() {
    string playerName;
    cout << "\n  Enter Your Name (X) : "; cin.ignore(); getline(cin, playerName);
    string aiName = "AI";

    char replay = 'y';
    while (tolower(replay) == 'y') {
        initBoard();
        bool gameOver = false;
        char currentPlayer = X;

        while (!gameOver) {
            displayBoard(playerName, aiName);

            if (currentPlayer == X) {
                // Human turn
                cout << "  Your turn [X]\n";
                cout << "  Enter position (1-9) : ";
                int pos;
                while (!(cin >> pos) || !makeMove(pos, X)) {
                    cout << "  [!] Invalid. Enter a free position (1-9) : ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            } else {
                // AI turn
                cout << "  AI is thinking...\n";
                int aiPos = getBestMove();
                makeMove(aiPos, O);
                cout << "  AI chose position " << aiPos << "\n";
            }

            if (checkWin(currentPlayer)) {
                displayBoard(playerName, aiName);
                printLine('*');
                if (currentPlayer == X) {
                    cout << "  🏆  " << playerName << " WINS! You beat the AI!\n";
                    scoreX++;
                } else {
                    cout << "  🤖  AI WINS! Better luck next time!\n";
                    scoreO++;
                }
                printLine('*');
                gameOver = true;
            } else if (checkDraw()) {
                displayBoard(playerName, aiName);
                printLine('*');
                cout << "  🤝  It's a DRAW! Great game!\n";
                printLine('*');
                scoreDraw++;
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == X) ? O : X;
            }
        }

        cout << "\n  Play again? (y/n) : ";
        cin >> replay;
    }
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void showMenu() {
    clearScreen();
    printLine('=');
    cout << "         TIC  TAC  TOE\n";
    printLine('=');
    cout << "\n"
         << "   1.  2-Player Mode\n"
         << "   2.  Play vs AI\n"
         << "   3.  Exit\n\n";
    printLine();
    cout << "  Enter choice (1-3) : ";
}

// ─────────────────────────────────────────────
//  ENTRY POINT
// ─────────────────────────────────────────────
int main() {
    srand((unsigned int)time(0));
    int choice;

    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1:
                scoreX = scoreO = scoreDraw = 0;
                twoPlayerGame();
                break;
            case 2:
                scoreX = scoreO = scoreDraw = 0;
                vsAIGame();
                break;
            case 3:
                clearScreen();
                printLine('=');
                cout << "  Thanks for playing Tic Tac Toe! See you again!\n";
                printLine('=');
                return 0;
            default:
                cout << "\n  [!] Invalid choice. Enter 1, 2, or 3.\n";
                pauseScreen();
        }
    }
}
