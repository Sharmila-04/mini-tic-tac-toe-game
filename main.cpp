#include <iostream>
#include <iomanip>
using namespace std;

class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;

public:
    TicTacToe() {
        resetBoard();
        currentPlayer = 'X';
    }

    void resetBoard() {
        char position = '1';
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = position++;
            }
        }
    }

    void displayBoard() {
        cout << "\n";
        cout << "-------------\n";
        for (int i = 0; i < 3; i++) {
            cout << "| ";
            for (int j = 0; j < 3; j++) {
                cout << board[i][j] << " | ";
            }
            cout << "\n-------------\n";
        }
        cout << endl;
    }

    bool makeMove(int position) {
        if (position < 1 || position > 9)
            return false;

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O')
            return false;

        board[row][col] = currentPlayer;
        return true;
    }

    bool checkWin() {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] &&
                board[i][1] == board[i][2])
                return true;
        }

        for (int i = 0; i < 3; i++) {
            if (board[0][i] == board[1][i] &&
                board[1][i] == board[2][i])
                return true;
        }

        if (board[0][0] == board[1][1] &&
            board[1][1] == board[2][2])
            return true;

        if (board[0][2] == board[1][1] &&
            board[1][1] == board[2][0])
            return true;

        return false;
    }

    bool checkDraw() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' &&
                    board[i][j] != 'O')
                    return false;
            }
        }
        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    char getCurrentPlayer() {
        return currentPlayer;
    }

    void playGame() {
        int choice;

        while (true) {
            displayBoard();

            cout << "Player " << currentPlayer
                 << ", enter position (1-9): ";
            cin >> choice;

            if (!makeMove(choice)) {
                cout << "\nInvalid move! Please try again.\n";
                continue;
            }

            if (checkWin()) {
                displayBoard();
                cout << "🎉 Player "
                     << currentPlayer
                     << " Wins!\n";
                break;
            }

            if (checkDraw()) {
                displayBoard();
                cout << "🤝 Match Draw!\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    char replay;

    cout << "=================================\n";
    cout << "      TIC TAC TOE GAME\n";
    cout << "=================================\n";

    do {
        TicTacToe game;
        game.playGame();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}
