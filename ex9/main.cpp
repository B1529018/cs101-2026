#include <iostream>
#include <limits>
class TicTacToe {
    char b[9] = {'1','2','3','4','5','6','7','8','9'};
    int moves = 0;
public:
    void show() const {
        for (int i = 0; i < 9; ++i) {
            std::cout << ' ' << b[i] << ' ';
            if (i % 3 != 2) std::cout << '|';
            else if (i != 8) std::cout << "\n---+---+---\n";
        }
        std::cout << '\n';
    }
    bool place(int pos, char mark) {
        if (pos < 1 || pos > 9 || b[pos-1] == 'X' || b[pos-1] == 'O')
            return false;
        b[pos-1] = mark; ++moves; return true;
    }
    bool win(char mark) const {
        const int lines[8][3] = {{0,1,2},{3,4,5},{6,7,8},
            {0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (const auto &line : lines)
            if (b[line[0]] == mark && b[line[1]] == mark &&
                b[line[2]] == mark) return true;
        return false;
    }
    bool full() const { return moves == 9; }
};
int main() {
    TicTacToe game;
    char mark = 'X';
    while (true) {
        game.show();
        std::cout << mark << " enter 1-9: ";
        int pos;
        if (!(std::cin >> pos)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input\n";
            continue;
        }
        if (!game.place(pos, mark)) {
            std::cout << "Invalid move\n"; continue;
        }
        if (game.win(mark)) {
            game.show(); std::cout << mark << " wins\n"; break;
        }
        if (game.full()) {
            game.show(); std::cout << "Draw\n"; break;
        }
        mark = mark == 'X' ? 'O' : 'X';
    }
    return 0;
}
