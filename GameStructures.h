#ifndef SUDOKUGAME_GAMESTRUCTURES_H
#define SUDOKUGAME_GAMESTRUCTURES_H

using namespace std;

unsigned long hashPassword(const string& password) {    // djb2 algorithm
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;               // hash * 33 + char(ASCII)
    }
    return hash;
}

struct Hint {
    int row, col, value;
    int priority;
    string technique;    // 1-Naked Single, 2-Hidden Pair

    Hint() : row(0), col(0), value(0), priority(999), technique("") {}
    Hint(int r, int c, int v, int p, string t)
        : row(r), col(c), value(v), priority(p), technique(t) {
    }
};

struct Move {
    int row, col, prevValue;
    Move() : row(0), col(0), prevValue(0) {}
    Move(int r, int c, int v) : row(r), col(c), prevValue(v) {}
};

struct HighScore {
    string username;
    string difficulty;
    int timeSeconds;
    int gridSize;

    HighScore() : username(""), difficulty(""), timeSeconds(0), gridSize(0) {}
    HighScore(string u, string d, int t, int g)
        : username(u), difficulty(d), timeSeconds(t), gridSize(g) {
    }

    HighScore& operator=(const HighScore& other) {
        if (this != &other) {
            username = other.username;
            difficulty = other.difficulty;
            timeSeconds = other.timeSeconds;
            gridSize = other.gridSize;
        }
        return *this;
    }
};

enum GameState {
    REGISTER,
    LOGIN,
    SPLASH,
    MENU,
    LOADING,
    PLAYING,
    PAUSED,
    WON,
    GAME_OVER,
    HIGHSCORES
};

#endif //SUDOKUGAME_GAMESTRUCTURES_H