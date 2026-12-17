#include <iostream>
#include <limits>

class TicTacToe {
    char b[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int moves = 0;

public:
    void show() const {
        std::cout << "\033[2J\033[H"; 
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) - Player 2 (O)\n\n";
        for (int row = 0; row < 3; ++row) {
            std::cout << "     ██     ██     \n";
            std::cout << "  " << b[row * 3] << "  ██  "
                      << b[row * 3 + 1] << "  ██  "
                      << b[row * 3 + 2] << "  \n";
            std::cout << "     ██     ██     \n";
            if (row < 2)
                std::cout << "███████████████████\n";
        }
        std::cout << '\n';
    }

    bool place(int pos, char mark) {
        if (pos < 1 || pos > 9 || b[pos - 1] == 'X' || b[pos - 1] == 'O')
            return false;
        b[pos - 1] = mark;
        ++moves;
        return true;
    }

    bool win(char mark) const {
        const int lines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };
        for (const auto &line : lines)
            if (b[line[0]] == mark && b[line[1]] == mark &&
                b[line[2]] == mark)
                return true;
        return false;
    }

    bool full() const { return moves == 9; }
};

int main() {
    TicTacToe game;
    char mark = 'X';
    game.show();

    while (true) {
        int player = (mark == 'X') ? 1 : 2;
        std::cout << "Player " << player << " (" << mark << "), enter 1-9: ";
        int pos;
        if (!(std::cin >> pos)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input\n";
            continue;
        }
        if (!game.place(pos, mark)) {
            std::cout << "Invalid move\n";
            continue;
        }
        if (game.win(mark)) {
            game.show();
            std::cout << "==>Player " << player << " win\n";
            break;
        }
        if (game.full()) {
            game.show();
            std::cout << "==>Game draw\n";
            break;
        }
        mark = (mark == 'X') ? 'O' : 'X';
        game.show();
    }
    return 0;
}
