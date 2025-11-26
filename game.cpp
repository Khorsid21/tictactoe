#include "game.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

using std::array;
using std::cout;
using std::cin;
using std::string;

// ---------- AI IMPLEMENTATION ---------- //

AI::AI(Player aiPlayer, Player humanPlayer, Difficulty diff)
    : aiPlayer(aiPlayer), humanPlayer(humanPlayer), difficulty(diff) {}

void AI::setDifficulty(Difficulty d) { difficulty = d; }

void AI::setPlayers(Player aiP, Player humanP) {
    aiPlayer = aiP;
    humanPlayer = humanP;
}

bool AI::isMovesLeft(const array<array<Player,3>,3> &board) const {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == Player::None)
                return true;
    return false;
}

int AI::evaluate(const array<array<Player,3>,3> &b) const {
    // Rows
    for (int i = 0; i < 3; ++i) {
        if (b[i][0] != Player::None && b[i][0] == b[i][1] && b[i][1] == b[i][2]) {
            if (b[i][0] == aiPlayer)  return +10;
            if (b[i][0] == humanPlayer) return -10;
        }
    }
    // Columns
    for (int j = 0; j < 3; ++j) {
        if (b[0][j] != Player::None && b[0][j] == b[1][j] && b[1][j] == b[2][j]) {
            if (b[0][j] == aiPlayer)  return +10;
            if (b[0][j] == humanPlayer) return -10;
        }
    }
    // Diagonals
    if (b[0][0] != Player::None && b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == aiPlayer)  return +10;
        if (b[0][0] == humanPlayer) return -10;
    }
    if (b[0][2] != Player::None && b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == aiPlayer)  return +10;
        if (b[0][2] == humanPlayer) return -10;
    }
    return 0;
}

int AI::minimax(array<array<Player,3>,3> &b, bool isMax) {
    int score = evaluate(b);

    if (score == 10 || score == -10) return score;
    if (!isMovesLeft(b)) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (b[i][j] == Player::None) {
                    b[i][j] = aiPlayer;
                    best = std::max(best, minimax(b, false));
                    b[i][j] = Player::None;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (b[i][j] == Player::None) {
                    b[i][j] = humanPlayer;
                    best = std::min(best, minimax(b, true));
                    b[i][j] = Player::None;
                }
            }
        }
        return best;
    }
}

Move AI::chooseMove(const array<array<Player,3>,3> &boardRef) {
    // Easy: random move
    // Medium: 50% random, 50% minimax
    // Hard: pure minimax (unbeatable)

    array<array<Player,3>,3> b = boardRef; // local copy

    std::vector<Move> available;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (b[i][j] == Player::None)
                available.push_back({i,j});

    if (available.empty()) return {-1,-1};

    if (difficulty == Difficulty::Easy) {
        int r = rand() % available.size();
        return available[r];
    }

    if (difficulty == Difficulty::Medium) {
        int coin = rand() % 2; // 0 or 1
        if (coin == 0) { // random
            int r = rand() % available.size();
            return available[r];
        }
        // else fall through to minimax "smart" move
    }

    // Hard or smart branch of Medium: minimax
    int bestVal = -1000;
    Move bestMove{-1, -1};

    for (const auto &m : available) {
        b[m.row][m.col] = aiPlayer;
        int moveVal = minimax(b, false);
        b[m.row][m.col] = Player::None;

        if (moveVal > bestVal) {
            bestVal = moveVal;
            bestMove = m;
        }
    }
    return bestMove;
}

// ---------- GAME IMPLEMENTATION ---------- //

Game::Game()
    : mode(GameMode::HvAI),
      difficulty(Difficulty::Hard),
      currentPlayer(Player::X),
      scoreX(0), scoreO(0), draws(0),
      ai(Player::O, Player::X, Difficulty::Hard)
{
    srand(static_cast<unsigned>(time(nullptr)));
    resetBoard();
    loadState();
}

void Game::clearScreen() const {
    // ANSI clear screen
    cout << "\033[2J\033[H";
}

string Game::playerToString(Player p) const {
    if (p == Player::X) return "Player X";
    if (p == Player::O) return (mode == GameMode::HvAI ? "Computer (O)" : "Player O");
    return "None";
}

char Game::playerToChar(Player p) const {
    if (p == Player::X) return 'X';
    if (p == Player::O) return 'O';
    return ' ';
}

void Game::resetBoard() {
    for (auto &row : board)
        for (auto &cell : row)
            cell = Player::None;
    currentPlayer = Player::X;
}

void Game::printScoreboard() const {
    cout << "================ SCOREBOARD ================\n";
    cout << "  \033[31mX\033[0m : " << scoreX
         << "    \033[32mO\033[0m : " << scoreO
         << "    Draws : " << draws << "\n";
    cout << "===========================================\n\n";
}

void Game::drawBoard() const {
    cout << "Current board:\n\n";
    for (int i = 0; i < 3; ++i) {
        cout << " ";
        for (int j = 0; j < 3; ++j) {
            char c;
            if (board[i][j] == Player::None) {
                c = '1' + (i * 3 + j); // cell number
                cout << c;
            } else if (board[i][j] == Player::X) {
                cout << "\033[31mX\033[0m";  // red X
            } else {
                cout << "\033[32mO\033[0m";  // green O
            }
            if (j < 2) cout << " | ";
        }
        if (i < 2) cout << "\n-----------\n";
    }
    cout << "\n\n";
}

bool Game::isCellEmpty(int r, int c) const {
    return board[r][c] == Player::None;
}

int Game::inputCellChoice() {
    int choice;
    while (true) {
        cout << playerToString(currentPlayer) << ", enter cell (1-9): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (choice < 1 || choice > 9) {
            cout << "Choice must be between 1 and 9.\n";
            continue;
        }
        int r = (choice - 1) / 3;
        int c = (choice - 1) % 3;
        if (!isCellEmpty(r, c)) {
            cout << "That cell is already taken.\n";
            continue;
        }
        return choice;
    }
}

Player Game::checkWinner() const {
    // Rows & Columns
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != Player::None && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != Player::None && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    // Diagonals
    if (board[0][0] != Player::None && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != Player::None && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return Player::None;
}

void Game::switchPlayer() {
    currentPlayer = (currentPlayer == Player::X ? Player::O : Player::X);
}

bool Game::handleTurn() {
    if (mode == GameMode::HvAI && currentPlayer == Player::O) {
        cout << "Computer is thinking...\n";
        Move m = ai.chooseMove(board);
        if (m.row != -1) {
            board[m.row][m.col] = Player::O;
        }
    } else {
        int choice = inputCellChoice();
        int r = (choice - 1) / 3;
        int c = (choice - 1) % 3;
        board[r][c] = currentPlayer;
    }

    Player winner = checkWinner();
    bool anyEmpty = false;
    for (const auto &row : board)
        for (auto cell : row)
            if (cell == Player::None) anyEmpty = true;

    if (winner != Player::None || !anyEmpty) {
        clearScreen();
        printScoreboard();
        drawBoard();

        if (winner == Player::X) {
            cout << "\033[31mPlayer X wins!\033[0m\n";
            ++scoreX;
        } else if (winner == Player::O) {
            if (mode == GameMode::HvAI)
                cout << "\033[32mComputer (O) wins!\033[0m\n";
            else
                cout << "\033[32mPlayer O wins!\033[0m\n";
            ++scoreO;
        } else {
            cout << "It's a draw!\n";
            ++draws;
        }

        saveState();
        cout << "Press Enter to continue...";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        return true; // game over
    }

    switchPlayer();
    return false; // game continues
}

void Game::mainMenu() {
    int choice;

    while (true) {
        clearScreen();
        printScoreboard();
        cout << "=========== TIC-TAC-TOE MENU ===========\n";
        cout << "1. Human vs Human\n";
        cout << "2. Human vs Computer\n";
        cout << "3. Quit\n";
        cout << "Choose option: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (choice == 1) {
            mode = GameMode::HvH;
            return;
        } else if (choice == 2) {
            mode = GameMode::HvAI;
            int d;
            cout << "\nSelect difficulty:\n";
            cout << "1. Easy\n2. Medium\n3. Impossible\n";
            cout << "Choice: ";
            cin >> d;
            if (d < 1 || d > 3) d = 3;
            difficulty = static_cast<Difficulty>(d);
            ai.setDifficulty(difficulty);
            ai.setPlayers(Player::O, Player::X); // human always X here
            return;
        } else if (choice == 3) {
            exit(0);
        }
    }
}

// ---------- Persistence ---------- //

void Game::loadState() {
    std::ifstream in("tictactoe_save.txt");
    if (!in) {
        scoreX = scoreO = draws = 0;
        return;
    }
    in >> scoreX >> scoreO >> draws;
    if (!in) {
        scoreX = scoreO = draws = 0;
    }
}

void Game::saveState() const {
    std::ofstream out("tictactoe_save.txt");
    if (!out) return;
    out << scoreX << " " << scoreO << " " << draws;
}

// ---------- Public run() ---------- //

void Game::run() {
    while (true) {
        mainMenu();
        bool again = true;
        while (again) {
            resetBoard();
            while (true) {
                clearScreen();
                printScoreboard();
                drawBoard();
                if (handleTurn()) break;
            }

            char c;
            cout << "\nPlay again in same mode? (y/n): ";
            cin >> c;
            if (c != 'y' && c != 'Y') again = false;
        }
    }
}
