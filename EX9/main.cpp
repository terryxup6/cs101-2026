#include <iostream>
#include <limits>
#include <string>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer; // 1 for 'X', 2 for 'O'

    void printBoard() const {
        const string block = "\xE2\x96\x88"; // '█' in UTF-8

        cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            int idx0 = row * 3;
            int idx1 = row * 3 + 1;
            int idx2 = row * 3 + 2;

            cout << "   " << block << "   " << block << "   \n";
            cout << " " << board[idx0] << " " << block
                 << " " << board[idx1] << " " << block
                 << " " << board[idx2] << " \n";
            cout << "   " << block << "   " << block << "   \n";

            if (row < 2) {
                for (int i = 0; i < 11; ++i) {
                    cout << block;
                }
                cout << "\n";
            }
        }
        cout << "\n";
    }

    bool isValidMove(int pos) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        char cell = board[pos - 1];
        return (cell != 'X' && cell != 'O');
    }

    int checkWinner() const {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
            {0, 4, 8}, {2, 4, 6}           // Diagonals
        };

        for (const auto& line : winLines) {
            char a = board[line[0]];
            char b = board[line[1]];
            char c = board[line[2]];
            if (a == b && b == c) {
                if (a == 'X') return 1;
                if (a == 'O') return 2;
            }
        }
        return 0;
    }

    bool isBoardFull() const {
        for (int i = 0; i < 9; ++i) {
            if (board[i] != 'X' && board[i] != 'O') {
                return false;
            }
        }
        return true;
    }

public:
    TicTacToe() : currentPlayer(1) {
        resetBoard();
    }

    void resetBoard() {
        currentPlayer = 1;
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
    }

    void play() {
        resetBoard();

        while (true) {
            printBoard();

            int move = 0;
            while (true) {
                cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字:";
                if (!(cin >> move)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "【請重新輸入下一步】\n";
                    continue;
                }

                if (!isValidMove(move)) {
                    cout << "【請重新輸入下一步】\n";
                    continue;
                }
                break;
            }

            board[move - 1] = (currentPlayer == 1) ? 'X' : 'O';

            int winner = checkWinner();
            if (winner != 0) {
                printBoard();
                cout << "==>Player " << winner << " win\n";
                break;
            }

            if (isBoardFull()) {
                printBoard();
                cout << "==>Game draw\n";
                break;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
