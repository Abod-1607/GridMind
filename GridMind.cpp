#include <algorithm>
#include <array>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

class Board {
private:
    std::array<char, 9> cells;

public:
    Board() {
        cells.fill(' ');
    }

    bool place(int row, int col, char symbol) {
        if (row < 0 || row > 2 || col < 0 || col > 2) return false;
        if (cells[row * 3 + col] != ' ') return false;
        cells[row * 3 + col] = symbol;
        return true;
    }

    bool undo(int row, int col) {
        if (row < 0 || row > 2 || col < 0 || col > 2) return false;
        cells[row * 3 + col] = ' ';
        return true;
    }

    bool isWin(char symbol) const {
        for (int i = 0; i < 3; ++i) {
            if (cells[i * 3] == symbol && cells[i * 3 + 1] == symbol && cells[i * 3 + 2] == symbol) return true;
            if (cells[i] == symbol && cells[3 + i] == symbol && cells[6 + i] == symbol) return true;
        }
        if (cells[0] == symbol && cells[4] == symbol && cells[8] == symbol) return true;
        if (cells[2] == symbol && cells[4] == symbol && cells[6] == symbol) return true;
        return false;
    }

    bool isFull() const {
        for (char c : cells) {
            if (c == ' ') return false;
        }
        return true;
    }

    bool isDraw() const {
        return isFull() && !isWin('X') && !isWin('O');
    }

    std::vector<std::pair<int, int>> availableMoves() const {
        std::vector<std::pair<int, int>> moves;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (cells[r * 3 + c] == ' ') moves.push_back({r, c});
            }
        }
        return moves;
    }

    char at(int row, int col) const {
        if (row < 0 || row > 2 || col < 0 || col > 2) return '?';
        return cells[row * 3 + col];
    }

    void display() const {
        std::cout << '\n';
        for (int r = 0; r < 3; ++r) {
            std::cout << ' ' << cells[r * 3] << " | " << cells[r * 3 + 1] << " | " << cells[r * 3 + 2] << " \n";
            if (r < 2) std::cout << "---+---+---\n";
        }
        std::cout << '\n';
    }
};

class Player {
protected:
    char symbol;
    std::string name;

public:
    Player(char s, const std::string& n) : symbol(s), name(n) {}
    virtual ~Player() = default;
    virtual std::pair<int, int> chooseMove(const Board& board) = 0;
    char getSymbol() const { return symbol; }
    std::string getName() const { return name; }
};

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::pair<int, int> chooseMove(const Board& board, char symbol, char opponent) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(char s, const std::string& n) : Player(s, n) {}

    std::pair<int, int> chooseMove(const Board& board) override {
        int row = 0;
        int col = 0;
        while (true) {
            std::cout << name << " (" << symbol << "), enter row and column (1-3): ";
            if (!(std::cin >> row >> col)) {
                if (std::cin.eof()) {
                    std::cout << "\nExiting.\n";
                    std::exit(0);
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter two numbers.\n";
                continue;
            }
            if (row < 1 || row > 3 || col < 1 || col > 3) {
                std::cout << "Coordinates out of range. Enter values from 1 to 3.\n";
                continue;
            }
            if (board.at(row - 1, col - 1) != ' ') {
                std::cout << "That cell is already occupied. Try again.\n";
                continue;
            }
            return {row - 1, col - 1};
        }
    }
};

class RandomStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, char, char) override {
        std::vector<std::pair<int, int>> moves = board.availableMoves();
        static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
        std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
        return moves[dist(rng)];
    }
};

class MediumStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, char symbol, char opponent) override {
        std::vector<std::pair<int, int>> moves = board.availableMoves();
        for (const auto& m : moves) {
            Board copy = board;
            copy.place(m.first, m.second, symbol);
            if (copy.isWin(symbol)) return m;
        }
        for (const auto& m : moves) {
            Board copy = board;
            copy.place(m.first, m.second, opponent);
            if (copy.isWin(opponent)) return m;
        }
        for (const auto& m : moves) {
            if (m.first == 1 && m.second == 1) return m;
        }
        static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
        std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
        return moves[dist(rng)];
    }
};

class MinimaxStrategy : public Strategy {
private:
    int minimax(Board board, char symbol, char opponent, bool maximizing) const {
        if (board.isWin(symbol)) return 1;
        if (board.isWin(opponent)) return -1;
        if (board.isDraw()) return 0;
        if (maximizing) {
            int best = -2;
            for (const auto& m : board.availableMoves()) {
                board.place(m.first, m.second, symbol);
                best = std::max(best, minimax(board, symbol, opponent, false));
                board.undo(m.first, m.second);
            }
            return best;
        }
        int best = 2;
        for (const auto& m : board.availableMoves()) {
            board.place(m.first, m.second, opponent);
            best = std::min(best, minimax(board, symbol, opponent, true));
            board.undo(m.first, m.second);
        }
        return best;
    }

public:
    std::pair<int, int> chooseMove(const Board& board, char symbol, char opponent) override {
        int bestScore = -2;
        std::pair<int, int> bestMove = {-1, -1};
        for (const auto& m : board.availableMoves()) {
            Board copy = board;
            copy.place(m.first, m.second, symbol);
            int score = minimax(copy, symbol, opponent, false);
            if (score > bestScore) {
                bestScore = score;
                bestMove = m;
            }
        }
        return bestMove;
    }
};

class ComputerPlayer : public Player {
private:
    Strategy* strategy;

public:
    ComputerPlayer(char s, Strategy* st) : Player(s, "Computer"), strategy(st) {}

    void setStrategy(Strategy* st) {
        strategy = st;
    }

    std::pair<int, int> chooseMove(const Board& board) override {
        char opponent = (symbol == 'X') ? 'O' : 'X';
        return strategy->chooseMove(board, symbol, opponent);
    }
};

class Game {
private:
    Player* playerX;
    Player* playerO;
    char starting;
    int scoreX;
    int scoreO;
    int draws;

    void showScores() const {
        std::cout << "Score: X = " << scoreX << ", O = " << scoreO << ", Draws = " << draws << '\n';
    }

public:
    Game(Player* px, Player* po, char first)
        : playerX(px), playerO(po), starting(first), scoreX(0), scoreO(0), draws(0) {}

    void resetScores() {
        scoreX = 0;
        scoreO = 0;
        draws = 0;
        std::cout << "Scoreboard reset.\n";
    }

    void playRound() {
        Board board;
        char current = starting;
        std::cout << "\n--- New Round ---\n";
        while (true) {
            board.display();
            Player* active = (current == 'X') ? playerX : playerO;
            std::pair<int, int> move = active->chooseMove(board);
            board.place(move.first, move.second, current);
            if (board.isWin(current)) {
                board.display();
                std::cout << active->getName() << " (" << current << ") wins the round!\n";
                if (current == 'X') {
                    ++scoreX;
                } else {
                    ++scoreO;
                }
                showScores();
                return;
            }
            if (board.isDraw()) {
                board.display();
                std::cout << "It's a draw!\n";
                ++draws;
                showScores();
                return;
            }
            current = (current == 'X') ? 'O' : 'X';
        }
    }
};

int readInt(const std::string& prompt, int min, int max) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= min && value <= max) return value;
            std::cout << "Please enter a number between " << min << " and " << max << ".\n";
        } else {
            if (std::cin.eof()) {
                std::cout << "\nExiting.\n";
                std::exit(0);
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
        }
    }
}

char readSymbol(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cout << "\nExiting.\n";
            std::exit(0);
        }
        if (value.size() == 1 && (value[0] == 'X' || value[0] == 'x')) return 'X';
        if (value.size() == 1 && (value[0] == 'O' || value[0] == 'o')) return 'O';
        std::cout << "Please enter X or O.\n";
    }
}

std::unique_ptr<Strategy> makeStrategy(int difficulty) {
    if (difficulty == 1) return std::make_unique<RandomStrategy>();
    if (difficulty == 2) return std::make_unique<MediumStrategy>();
    return std::make_unique<MinimaxStrategy>();
}

int main() {
    std::cout << "============================\n";
    std::cout << "        GridMind\n";
    std::cout << "============================\n";

    while (true) {
        int mode = readInt("Select mode: 1) Player vs Player  2) Player vs Computer: ", 1, 2);
        bool twoPlayers = (mode == 1);
        char humanSymbol = readSymbol(twoPlayers ? "Player 1 choose symbol (X/O): " : "Choose your symbol (X/O): ");
        char first = readSymbol("Who moves first? (X or O): ");

        std::unique_ptr<Strategy> strategy;
        std::unique_ptr<Player> px;
        std::unique_ptr<Player> po;

        if (twoPlayers) {
            if (humanSymbol == 'X') {
                px = std::make_unique<HumanPlayer>('X', "Player 1");
                po = std::make_unique<HumanPlayer>('O', "Player 2");
            } else {
                px = std::make_unique<HumanPlayer>('X', "Player 2");
                po = std::make_unique<HumanPlayer>('O', "Player 1");
            }
        } else {
            int difficulty = readInt("Choose difficulty: 1) Easy  2) Medium  3) Hard: ", 1, 3);
            strategy = makeStrategy(difficulty);
            if (humanSymbol == 'X') {
                px = std::make_unique<HumanPlayer>('X', "You");
                po = std::unique_ptr<Player>(new ComputerPlayer('O', strategy.get()));
            } else {
                po = std::make_unique<HumanPlayer>('O', "You");
                px = std::unique_ptr<Player>(new ComputerPlayer('X', strategy.get()));
            }
        }

        Game game(px.get(), po.get(), first);
        while (true) {
            game.playRound();
            int choice = readInt("1) Next round  2) Reset scores  3) New game  4) Exit: ", 1, 4);
            if (choice == 1) continue;
            if (choice == 2) {
                game.resetScores();
                continue;
            }
            if (choice == 3) break;
            return 0;
        }
    }
}
