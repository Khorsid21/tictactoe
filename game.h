#pragma once
#include <array>
#include <string>

enum class Player { None, X, O };
enum class GameMode { HvH, HvAI };
enum class Difficulty { Easy = 1, Medium = 2, Hard = 3 };

struct Move {
    int row;
    int col;
};

class AI {
public:
    AI(Player aiPlayer = Player::O, Player humanPlayer = Player::X, Difficulty diff = Difficulty::Hard);

    void setDifficulty(Difficulty d);
    void setPlayers(Player aiP, Player humanP);
    Move chooseMove(const std::array<std::array<Player,3>,3> &board);

private:
    Player aiPlayer;
    Player humanPlayer;
    Difficulty difficulty;

    int evaluate(const std::array<std::array<Player,3>,3> &board) const;
    bool isMovesLeft(const std::array<std::array<Player,3>,3> &board) const;
    int minimax(std::array<std::array<Player,3>,3> &board, bool isMax);
};

class Game {
public:
    Game();
    void run();

private:
    std::array<std::array<Player,3>,3> board;
    GameMode mode;
    Difficulty difficulty;
    Player currentPlayer;
    int scoreX;
    int scoreO;
    int draws;
    AI ai;

    void mainMenu();
    void resetBoard();
    void drawBoard() const;
    void printScoreboard() const;
    void switchPlayer();
    bool handleTurn();
    Player checkWinner() const;
    bool isCellEmpty(int r, int c) const;
    int inputCellChoice();
    void clearScreen() const;

    std::string playerToString(Player p) const;
    char playerToChar(Player p) const;   // <-- THIS MUST HAVE `char`

    void loadState();
    void saveState() const;
};
