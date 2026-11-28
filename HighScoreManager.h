#ifndef SUDOKUGAME_HIGHSCOREMANAGER_H
#define SUDOKUGAME_HIGHSCOREMANAGER_H
#include <fstream>
#include <iosfwd>

#include "HighScoreBST.h"

class HighScoreManager {
private:
    string filename;
    HighScoreBST bst;
public:
    HighScoreManager() : filename("highscores.dat") {
        loadScores();
    }
    void loadScores() {
        bst.clear();
        std::ifstream file(filename);
        if (!file.is_open()) return;

        string username, difficulty;
        int timeSeconds, gridSize;

        while (file >> username >> difficulty >> timeSeconds >> gridSize) {
            HighScore score(username, difficulty, timeSeconds, gridSize);
            bst.addScore(score);
        }

        file.close();
    }

    void saveScore(HighScore score) {
        ofstream file(filename, ios::app);
        if (!file.is_open()) return;

        file << score.username << " " << score.difficulty << " "
            << score.timeSeconds << " " << score.gridSize << endl;
        file.close();

        bst.addScore(score);
    }

    void getTopScores(DynamicArray<HighScore>& scores, int limit = 10) {
        DynamicArray<HighScore> allScores;
        bst.getSortedScores(allScores);

        for (int i = 0; i < allScores.getSize() && i < limit; i++) {
            scores.push_back(allScores[i]);
        }
    }
};

#endif //SUDOKUGAME_HIGHSCOREMANAGER_H