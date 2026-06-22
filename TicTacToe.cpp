#include <iostream>
using namespace std;

char board[3][3];

void initializeBoard() {
    char ch = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | "
             << board[i][1] << " | "
             << board[i][2] << "\n";

        if (i < 2)
            cout << "---|---|---\n";
    }
    cout << "\n";
}

bool placeMark(int pos, char mark) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = mark;
        return true;
    }
    return false;
}

bool checkWin(char mark) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == mark &&
            board[i][1] == mark &&
            board[i][2] == mark)
            return true;

        if (board[0][i] == mark &&
            board[1][i] == mark &&
            board[2][i] == mark)
            return true;
    }

    if (board[0][0] == mark &&
        board[1][1] == mark &&
        board[2][2] == mark)
        return true;

    if (board[0][2] == mark &&
        board[1][1] == mark &&
        board[2][0] == mark)
        return true;

    return false;
}

int main() {
    char replay;

    do {
        initializeBoard();
        char currentPlayer = 'X';
        int moves = 0;
        bool winner = false;

        while (moves < 9 && !winner) {
            displayBoard();

            int pos;
            cout << "Player " << currentPlayer
                 << ", enter position (1-9): ";
            cin >> pos;

            if (pos < 1 || pos > 9 ||
                !placeMark(pos, currentPlayer)) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            moves++;

            if (checkWin(currentPlayer)) {
                displayBoard();
                cout << "Player "
                     << currentPlayer
                     << " wins!\n";
                winner = true;
            } else {
                currentPlayer =
                    (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        if (!winner)
            cout << "It's a Draw!\n";

        cout << "Play again? (y/n): ";
        cin >> replay;

    } while (replay == 'y' || replay == 'Y');

    return 0;
}
