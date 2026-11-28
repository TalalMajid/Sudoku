#ifndef SUDOKUGAME_SUDOKUUI_H
#define SUDOKUGAME_SUDOKUUI_H
#include <iomanip>
#include <sstream>

#include "GameStructures.h"
#include "HighScoreManager.h"
#include "RoundedButton.h"
#include "SudokuGame.h"
#include "UserManager.h"

class SudokuUI {
private:
    sf::RenderWindow window;
    SudokuGame* game;
    sf::Font font;
    GameState state;
    int selectedRow, selectedCol;
    int cellSize;
    float offsetX, offsetY;
    string message;
    float messageTimer;
    sf::Clock gameClock;
    sf::Clock timerClock;
    int elapsedSeconds;
    bool timerRunning;

    sf::Clock loadingClock;
    sf::Clock splashClock;
    float loadingProgress;

    string selectedDifficulty;
    int selectedGridSize;

    string username;
    string password;
    bool isLoggedIn;
    bool isUsernameActive;
    string loginMessage;
    float loginMessageTimer;

    UserManager userManager;
    HighScoreManager scoreManager;

    void drawGradientBackground() {
        sf::VertexArray gradient(sf::Quads, 4);
        gradient[0].position = sf::Vector2f(0, 0);
        gradient[1].position = sf::Vector2f(1000, 0);
        gradient[2].position = sf::Vector2f(1000, 700);
        gradient[3].position = sf::Vector2f(0, 700);

        gradient[0].color = sf::Color(15, 32, 39);
        gradient[1].color = sf::Color(32, 58, 67);
        gradient[2].color = sf::Color(44, 83, 100);
        gradient[3].color = sf::Color(15, 32, 39);

        window.draw(gradient);
    }

    void drawRegister() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("SUDOKU REGISTRATION");
        title.setCharacterSize(50);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(500 - titleBounds.width / 2, 100);
        window.draw(title);

        sf::RectangleShape usernameBox(sf::Vector2f(400, 50));
        usernameBox.setPosition(300, 250);
        usernameBox.setFillColor(sf::Color(50, 50, 60));
        usernameBox.setOutlineThickness(3);
        usernameBox.setOutlineColor(isUsernameActive ? sf::Color(0, 230, 230) : sf::Color(100, 100, 120));
        window.draw(usernameBox);

        sf::Text usernameLabel;
        usernameLabel.setFont(font);
        usernameLabel.setString("Username:");
        usernameLabel.setCharacterSize(20);
        usernameLabel.setFillColor(sf::Color::White);
        usernameLabel.setPosition(310, 220);
        window.draw(usernameLabel);

        sf::Text usernameText;
        usernameText.setFont(font);
        usernameText.setString(username);
        usernameText.setCharacterSize(22);
        usernameText.setFillColor(sf::Color::White);
        usernameText.setPosition(315, 260);
        window.draw(usernameText);

        sf::RectangleShape passwordBox(sf::Vector2f(400, 50));
        passwordBox.setPosition(300, 350);
        passwordBox.setFillColor(sf::Color(50, 50, 60));
        passwordBox.setOutlineThickness(3);
        passwordBox.setOutlineColor(!isUsernameActive ? sf::Color(0, 230, 230) : sf::Color(100, 100, 120));
        window.draw(passwordBox);

        sf::Text passwordLabel;
        passwordLabel.setFont(font);
        passwordLabel.setString("Password:");
        passwordLabel.setCharacterSize(20);
        passwordLabel.setFillColor(sf::Color::White);
        passwordLabel.setPosition(310, 320);
        window.draw(passwordLabel);

        string maskedPassword = "";
        for (size_t i = 0; i < password.length(); i++) {
            maskedPassword += "*";
        }

        sf::Text passwordText;
        passwordText.setFont(font);
        passwordText.setString(maskedPassword);
        passwordText.setCharacterSize(22);
        passwordText.setFillColor(sf::Color::White);
        passwordText.setPosition(315, 360);
        window.draw(passwordText);

        if (loginMessageTimer > 0) {
            sf::Text msg;
            msg.setFont(font);
            msg.setString(loginMessage);
            msg.setCharacterSize(18);
            msg.setFillColor(sf::Color(255, 100, 100));
            sf::FloatRect msgBounds = msg.getLocalBounds();
            msg.setPosition(500 - msgBounds.width / 2, 450);
            window.draw(msg);
        }
    }

    void drawLogin() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("SUDOKU LOGIN");
        title.setCharacterSize(50);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(500 - titleBounds.width / 2, 100);
        window.draw(title);

        sf::RectangleShape usernameBox(sf::Vector2f(400, 50));
        usernameBox.setPosition(300, 250);
        usernameBox.setFillColor(sf::Color(50, 50, 60));
        usernameBox.setOutlineThickness(3);
        usernameBox.setOutlineColor(isUsernameActive ? sf::Color(0, 230, 230) : sf::Color(100, 100, 120));
        window.draw(usernameBox);

        sf::Text usernameLabel;
        usernameLabel.setFont(font);
        usernameLabel.setString("Username:");
        usernameLabel.setCharacterSize(20);
        usernameLabel.setFillColor(sf::Color::White);
        usernameLabel.setPosition(310, 220);
        window.draw(usernameLabel);

        sf::Text usernameText;
        usernameText.setFont(font);
        usernameText.setString(username);
        usernameText.setCharacterSize(22);
        usernameText.setFillColor(sf::Color::White);
        usernameText.setPosition(315, 260);
        window.draw(usernameText);

        sf::RectangleShape passwordBox(sf::Vector2f(400, 50));
        passwordBox.setPosition(300, 350);
        passwordBox.setFillColor(sf::Color(50, 50, 60));
        passwordBox.setOutlineThickness(3);
        passwordBox.setOutlineColor(!isUsernameActive ? sf::Color(0, 230, 230) : sf::Color(100, 100, 120));
        window.draw(passwordBox);

        sf::Text passwordLabel;
        passwordLabel.setFont(font);
        passwordLabel.setString("Password:");
        passwordLabel.setCharacterSize(20);
        passwordLabel.setFillColor(sf::Color::White);
        passwordLabel.setPosition(310, 320);
        window.draw(passwordLabel);

        string maskedPassword = "";
        for (size_t i = 0; i < password.length(); i++) {
            maskedPassword += "*";
        }

        sf::Text passwordText;
        passwordText.setFont(font);
        passwordText.setString(maskedPassword);
        passwordText.setCharacterSize(22);
        passwordText.setFillColor(sf::Color::White);
        passwordText.setPosition(315, 360);
        window.draw(passwordText);

        if (loginMessageTimer > 0) {
            sf::Text msg;
            msg.setFont(font);
            msg.setString(loginMessage);
            msg.setCharacterSize(18);
            msg.setFillColor(sf::Color(255, 100, 100));
            sf::FloatRect msgBounds = msg.getLocalBounds();
            msg.setPosition(500 - msgBounds.width / 2, 450);
            window.draw(msg);
        }

        sf::Text switchText;
        switchText.setFont(font);
        switchText.setString("Don't have an account? Click Register");
        switchText.setCharacterSize(16);
        switchText.setFillColor(sf::Color(150, 220, 220));
        sf::FloatRect switchBounds = switchText.getLocalBounds();
        switchText.setPosition(500 - switchBounds.width / 2, 580);
     /*   window.draw(switchText);*/
    }

    void drawSplash() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("SUDOKU");
        title.setCharacterSize(100);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);
        title.setLetterSpacing(1.5);

        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(500 - titleBounds.width / 2, 250);

        sf::Text titleShadow = title;
        titleShadow.setFillColor(sf::Color(0, 0, 0, 150));
        titleShadow.setPosition(title.getPosition().x + 5, title.getPosition().y + 5);

        window.draw(titleShadow);
        window.draw(title);

        sf::Text loading;
        loading.setFont(font);
        loading.setString("Loading");
        loading.setCharacterSize(28);
        loading.setFillColor(sf::Color(150, 220, 220));

        int dots = (int)(splashClock.getElapsedTime().asSeconds() * 2) % 4;
        string dotStr = "";
        for (int i = 0; i < dots; i++) dotStr += ".";
        loading.setString("Loading" + dotStr);

        sf::FloatRect loadBounds = loading.getLocalBounds();
        loading.setPosition(500 - loadBounds.width / 2, 400);
        window.draw(loading);
    }

    void drawMenu() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("SUDOKU MASTER");
        title.setCharacterSize(60);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);

        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(500 - titleBounds.width / 2, 50);

        sf::Text titleShadow = title;
        titleShadow.setFillColor(sf::Color(0, 0, 0, 100));
        titleShadow.setPosition(title.getPosition().x + 3, title.getPosition().y + 3);

        window.draw(titleShadow);
        window.draw(title);

        sf::Text subtitle;
        subtitle.setFont(font);
        subtitle.setString("Challenge Your Mind");
        subtitle.setCharacterSize(20);
        subtitle.setFillColor(sf::Color(150, 220, 220));
        sf::FloatRect subBounds = subtitle.getLocalBounds();
        subtitle.setPosition(500 - subBounds.width / 2, 130);
        window.draw(subtitle);

        sf::Text diffLabel;
        diffLabel.setFont(font);
        diffLabel.setString("SELECT DIFFICULTY");
        diffLabel.setCharacterSize(24);
        diffLabel.setFillColor(sf::Color::White);
        diffLabel.setStyle(sf::Text::Bold);
        sf::FloatRect diffBounds = diffLabel.getLocalBounds();
        diffLabel.setPosition(500 - diffBounds.width / 2, 180);
        window.draw(diffLabel);

        sf::Text gridLabel;
        gridLabel.setFont(font);
        gridLabel.setString("SELECT GRID SIZE");
        gridLabel.setCharacterSize(24);
        gridLabel.setFillColor(sf::Color::White);
        gridLabel.setStyle(sf::Text::Bold);
        sf::FloatRect gridBounds = gridLabel.getLocalBounds();
        gridLabel.setPosition(500 - gridBounds.width / 2, 410);
        window.draw(gridLabel);
    }

    void drawLoading() {
        drawGradientBackground();

        sf::Text loading;
        loading.setFont(font);
        loading.setString("GENERATING PUZZLE");
        loading.setCharacterSize(36);
        loading.setFillColor(sf::Color(0, 230, 230));
        loading.setStyle(sf::Text::Bold);

        sf::FloatRect loadBounds = loading.getLocalBounds();
        loading.setPosition(500 - loadBounds.width / 2, 300);
        window.draw(loading);

        float barWidth = 400;
        float barHeight = 20;
        float barX = 300;
        float barY = 370;

        sf::RectangleShape bgBar(sf::Vector2f(barWidth, barHeight));
        bgBar.setPosition(barX, barY);
        bgBar.setFillColor(sf::Color(50, 50, 50));
        bgBar.setOutlineThickness(2);
        bgBar.setOutlineColor(sf::Color(100, 100, 100));
        window.draw(bgBar);

        loadingProgress = loadingClock.getElapsedTime().asSeconds() / 1.5f;
        if (loadingProgress > 1.0f) loadingProgress = 1.0f;

        sf::RectangleShape progressBar(sf::Vector2f(barWidth * loadingProgress, barHeight));
        progressBar.setPosition(barX, barY);
        progressBar.setFillColor(sf::Color(0, 230, 230));
        window.draw(progressBar);

        int dots = (int)(loadingClock.getElapsedTime().asSeconds() * 2) % 4;
        string dotStr = "";
        for (int i = 0; i < dots; i++) dotStr += ".";

        sf::Text dotText;
        dotText.setFont(font);
        dotText.setString(dotStr);
        dotText.setCharacterSize(36);
        dotText.setFillColor(sf::Color(0, 230, 230));
        dotText.setPosition(500 + loadBounds.width / 2 + 10, 300);
        window.draw(dotText);
    }

    void drawGrid(bool hideNumbers = false) {
        int gridSize = game->getGridSize();
        int boxSize = (gridSize == 9) ? 3 : 2;

        sf::RectangleShape shadow(sf::Vector2f(gridSize * cellSize + 10, gridSize * cellSize + 10));
        shadow.setPosition(offsetX - 5, offsetY - 5);
        shadow.setFillColor(sf::Color(0, 0, 0, 50));
        window.draw(shadow);

        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                sf::RectangleShape cell(sf::Vector2f(cellSize - 2, cellSize - 2));
                cell.setPosition(offsetX + col * cellSize, offsetY + row * cellSize);

                if (game->isCellWrong(row, col)) {
                    cell.setFillColor(sf::Color(255, 200, 200));
                    cell.setOutlineThickness(2);
                    cell.setOutlineColor(sf::Color(255, 0, 0));
                }
                else if (row == selectedRow && col == selectedCol) {
                    cell.setFillColor(sf::Color(100, 149, 237, 120));
                    cell.setOutlineThickness(1);
                    cell.setOutlineColor(sf::Color(180, 180, 180));
                }
                else if (row == selectedRow || col == selectedCol) {
                    cell.setFillColor(sf::Color(230, 240, 255, 80));
                    cell.setOutlineThickness(1);
                    cell.setOutlineColor(sf::Color(180, 180, 180));
                }
                else if (game->isCellFixed(row, col)) {
                    cell.setFillColor(sf::Color(240, 245, 250));
                    cell.setOutlineThickness(1);
                    cell.setOutlineColor(sf::Color(180, 180, 180));
                }
                else {
                    cell.setFillColor(sf::Color::White);
                    cell.setOutlineThickness(1);
                    cell.setOutlineColor(sf::Color(180, 180, 180));
                }

                window.draw(cell);

                if (!hideNumbers) {
                    int value = game->getCellValue(row, col);
                    if (value != 0) {
                        sf::Text text;
                        text.setFont(font);
                        text.setString(to_string(value));
                        text.setCharacterSize(cellSize / 2);
                        text.setFillColor(sf::Color::Black);

                        if (game->isCellFixed(row, col)) {
                            text.setStyle(sf::Text::Bold);
                        }

                        sf::FloatRect textBounds = text.getLocalBounds();
                        text.setPosition(
                            offsetX + col * cellSize + (cellSize - textBounds.width) / 2 - textBounds.left,
                            offsetY + row * cellSize + (cellSize - textBounds.height) / 2 - textBounds.top
                        );
                        window.draw(text);
                    }
                }
            }
        }

        for (int i = 0; i <= gridSize; i += boxSize) {
            sf::RectangleShape line(sf::Vector2f(gridSize * cellSize, 4));
            line.setPosition(offsetX, offsetY + i * cellSize);
            line.setFillColor(sf::Color(44, 62, 80));
            window.draw(line);

            sf::RectangleShape vline(sf::Vector2f(4, gridSize * cellSize));
            vline.setPosition(offsetX + i * cellSize, offsetY);
            vline.setFillColor(sf::Color(44, 62, 80));
            window.draw(vline);
        }
    }

    void drawGameUI() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("SUDOKU");
        title.setCharacterSize(28);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);
        title.setPosition(20, 20);
        window.draw(title);

        sf::RectangleShape timerBox(sf::Vector2f(140, 60));
        timerBox.setPosition(830, 70);
        timerBox.setFillColor(sf::Color(30, 50, 60, 200));
        timerBox.setOutlineThickness(2);
        timerBox.setOutlineColor(sf::Color(0, 180, 180));
        window.draw(timerBox);

        sf::Text timerLabel;
        timerLabel.setFont(font);
        timerLabel.setString("TIME");
        timerLabel.setCharacterSize(14);
        timerLabel.setFillColor(sf::Color(150, 220, 220));
        timerLabel.setPosition(840, 75);
        window.draw(timerLabel);

        int minutes = elapsedSeconds / 60;
        int seconds = elapsedSeconds % 60;
        stringstream ss;
        ss << setfill('0') << setw(2) << minutes << ":" << setw(2) << seconds;

        sf::Text timerText;
        timerText.setFont(font);
        timerText.setString(ss.str());
        timerText.setCharacterSize(24);
        timerText.setFillColor(sf::Color::White);
        timerText.setStyle(sf::Text::Bold);
        timerText.setPosition(840, 98);
        window.draw(timerText);

        sf::Text diffText;
        diffText.setFont(font);
        diffText.setString(game->getDifficultyName());
        diffText.setCharacterSize(18);
        diffText.setFillColor(game->getDifficultyColor());
        diffText.setStyle(sf::Text::Bold);
        diffText.setPosition(830, 145);
        window.draw(diffText);

        sf::RectangleShape mistakeBox(sf::Vector2f(140, 40));
        mistakeBox.setPosition(830, 180);
        mistakeBox.setFillColor(sf::Color(60, 30, 30, 200));
        mistakeBox.setOutlineThickness(2);
        mistakeBox.setOutlineColor(sf::Color(231, 76, 60));
        window.draw(mistakeBox);

        sf::Text mistakeText;
        mistakeText.setFont(font);
        mistakeText.setString("Mistakes: " + to_string(game->getMistakeCount()) + "/3");
        mistakeText.setCharacterSize(16);
        mistakeText.setFillColor(sf::Color(255, 150, 150));
        mistakeText.setStyle(sf::Text::Bold);
        mistakeText.setPosition(835, 190);
        window.draw(mistakeText);

        sf::RectangleShape hintBox(sf::Vector2f(140, 40));
        hintBox.setPosition(830, 230);
        hintBox.setFillColor(sf::Color(30, 50, 60, 200));
        hintBox.setOutlineThickness(2);
        hintBox.setOutlineColor(sf::Color(52, 152, 219));
        window.draw(hintBox);

        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Hints: " + to_string(game->getHintCount()) + "/" + to_string(game->getMaxHints()));
        hintText.setCharacterSize(16);
        hintText.setFillColor(sf::Color(150, 200, 255));
        hintText.setStyle(sf::Text::Bold);
        hintText.setPosition(835, 240);
        window.draw(hintText);

        drawGrid(state == PAUSED);

        int gridSize = game->getGridSize();
        int numButtons = (gridSize == 9) ? 9 : 4;
        float keyboardY = offsetY + gridSize * cellSize + 20;
        float buttonSize = 45;
        float spacing = 8;
        float totalWidth = numButtons * buttonSize + (numButtons - 1) * spacing;
        float keyboardX = offsetX + (gridSize * cellSize - totalWidth) / 2;

        for (int i = 1; i <= numButtons; i++) {
            sf::RectangleShape numButton(sf::Vector2f(buttonSize, buttonSize));
            numButton.setPosition(keyboardX + (i - 1) * (buttonSize + spacing), keyboardY);
            numButton.setFillColor(sf::Color(70, 130, 180));
            numButton.setOutlineThickness(2);
            numButton.setOutlineColor(sf::Color(100, 160, 210));
            window.draw(numButton);

            sf::Text numText;
            numText.setFont(font);
            numText.setString(to_string(i));
            numText.setCharacterSize(24);
            numText.setFillColor(sf::Color::White);
            numText.setStyle(sf::Text::Bold);
            sf::FloatRect numBounds = numText.getLocalBounds();
            numText.setPosition(
                keyboardX + (i - 1) * (buttonSize + spacing) + (buttonSize - numBounds.width) / 2,
                keyboardY + (buttonSize - numBounds.height) / 2 - 2
            );
            window.draw(numText);
        }

        if (state == PAUSED) {
            sf::RectangleShape overlay(sf::Vector2f(1000, 700));
            overlay.setPosition(0, 0);
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(overlay);

            sf::Text pausedText;
            pausedText.setFont(font);
            pausedText.setString("PAUSED");
            pausedText.setCharacterSize(60);
            pausedText.setFillColor(sf::Color(0, 230, 230));
            pausedText.setStyle(sf::Text::Bold);

            sf::FloatRect pauseBounds = pausedText.getLocalBounds();
            pausedText.setPosition(500 - pauseBounds.width / 2, 300);
            window.draw(pausedText);
        }

        if (messageTimer > 0) {
            sf::Text msg;
            msg.setFont(font);
            msg.setString(message);
            msg.setCharacterSize(16);
            msg.setFillColor(sf::Color(0, 230, 230));
            msg.setStyle(sf::Text::Bold);

            sf::FloatRect msgBounds = msg.getLocalBounds();
            msg.setPosition(500 - msgBounds.width / 2, 650);

            sf::RectangleShape msgBg(sf::Vector2f(msgBounds.width + 30, 35));
            msgBg.setPosition(msg.getPosition().x - 15, msg.getPosition().y - 5);
            msgBg.setFillColor(sf::Color(30, 50, 60, 200));
            msgBg.setOutlineThickness(2);
            msgBg.setOutlineColor(sf::Color(0, 180, 180));

            window.draw(msgBg);
            window.draw(msg);
        }
    }

    void drawWinScreen() {
        drawGradientBackground();

        sf::Text congrats;
        congrats.setFont(font);
        congrats.setString("PUZZLE SOLVED!");
        congrats.setCharacterSize(50);
        congrats.setFillColor(sf::Color(0, 255, 150));
        congrats.setStyle(sf::Text::Bold);

        sf::FloatRect congratsBounds = congrats.getLocalBounds();
        congrats.setPosition(500 - congratsBounds.width / 2, 200);
        window.draw(congrats);

        int minutes = elapsedSeconds / 60;
        int seconds = elapsedSeconds % 60;
        stringstream ss;
        ss << "Time: " << setfill('0') << setw(2) << minutes << ":" << setw(2) << seconds;

        sf::Text timeText;
        timeText.setFont(font);
        timeText.setString(ss.str());
        timeText.setCharacterSize(30);
        timeText.setFillColor(sf::Color(0, 230, 230));
        sf::FloatRect timeBounds = timeText.getLocalBounds();
        timeText.setPosition(500 - timeBounds.width / 2, 290);
        window.draw(timeText);

        sf::Text diffText;
        diffText.setFont(font);
        diffText.setString("Difficulty: " + game->getDifficultyName());
        diffText.setCharacterSize(24);
        diffText.setFillColor(game->getDifficultyColor());
        sf::FloatRect diffBounds = diffText.getLocalBounds();
        diffText.setPosition(500 - diffBounds.width / 2, 350);
        window.draw(diffText);
    }

    void drawGameOver() {
        drawGradientBackground();

        sf::Text gameOver;
        gameOver.setFont(font);
        gameOver.setString("GAME OVER");
        gameOver.setCharacterSize(60);
        gameOver.setFillColor(sf::Color(231, 76, 60));
        gameOver.setStyle(sf::Text::Bold);

        sf::FloatRect goBounds = gameOver.getLocalBounds();
        gameOver.setPosition(500 - goBounds.width / 2, 250);
        window.draw(gameOver);

        sf::Text reason;
        reason.setFont(font);
        reason.setString("Too Many Mistakes!");
        reason.setCharacterSize(28);
        reason.setFillColor(sf::Color(255, 150, 150));
        sf::FloatRect reasonBounds = reason.getLocalBounds();
        reason.setPosition(500 - reasonBounds.width / 2, 350);
        window.draw(reason);
    }
    void drawHighScores() {
        drawGradientBackground();

        sf::Text title;
        title.setFont(font);
        title.setString("HIGH SCORES");
        title.setCharacterSize(50);
        title.setFillColor(sf::Color(0, 230, 230));
        title.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(500 - titleBounds.width / 2, 50);
        window.draw(title);

        DynamicArray<HighScore> scores;
        scoreManager.getTopScores(scores, 10);

        float startY = 150;
        float lineHeight = 45;

        for (int i = 0; i < scores.getSize(); i++) {
            HighScore& score = scores[i];

            int minutes = score.timeSeconds / 60;
            int seconds = score.timeSeconds % 60;
            stringstream ss;
            ss << (i + 1) << ". " << score.username << " - "
                << score.difficulty << " (" << score.gridSize << "x" << score.gridSize << ") - "
                << setfill('0') << setw(2) << minutes << ":" << setw(2) << seconds;

            sf::Text scoreText;
            scoreText.setFont(font);
            scoreText.setString(ss.str());
            scoreText.setCharacterSize(20);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(150, startY + i * lineHeight);
            window.draw(scoreText);
        }

        if (scores.getSize() == 0) {
            sf::Text noScores;
            noScores.setFont(font);
            noScores.setString("No high scores yet! Play some games to set records.");
            noScores.setCharacterSize(22);
            noScores.setFillColor(sf::Color(150, 220, 220));
            sf::FloatRect nsBounds = noScores.getLocalBounds();
            noScores.setPosition(500 - nsBounds.width / 2, 300);
            window.draw(noScores);
        }
    }
public:
    SudokuUI() : window(sf::VideoMode(1000, 700), "Sudoku Master"),
        game(nullptr), selectedRow(0), selectedCol(0), messageTimer(0),
        state(LOGIN), elapsedSeconds(0), timerRunning(false),
        selectedDifficulty("Easy"), selectedGridSize(9), loadingProgress(0),
        isLoggedIn(false), isUsernameActive(true), loginMessageTimer(0) {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            cout << "Error loading font!\n";
        }

        cellSize = 50;
        offsetX = 280;
        offsetY = 80;
    }

    ~SudokuUI() {
        if (game) delete game;
    }

    void showMessage(string msg) {
        message = msg;
        messageTimer = 3.0f;
    }

    void run() {
        sf::Clock clock;

        RoundedButton* registerButton = new RoundedButton(400, 500, 200, 50, "REGISTER", font,
            sf::Color(0, 230, 230), sf::Color(20, 250, 250), sf::Color(0, 200, 200));

        RoundedButton* loginButton = new RoundedButton(400, 500, 200, 50, "LOGIN", font,
            sf::Color(0, 230, 230), sf::Color(20, 250, 250), sf::Color(0, 200, 200));

        RoundedButton* switchToLoginButton = new RoundedButton(400, 570, 200, 40, "Login", font,
            sf::Color(100, 100, 120), sf::Color(120, 120, 140), sf::Color(80, 80, 100));

        RoundedButton* switchToRegisterButton = new RoundedButton(400, 570, 200, 40, "Register", font,
            sf::Color(100, 100, 120), sf::Color(120, 120, 140), sf::Color(80, 80, 100));

        DynamicArray<RoundedButton*> difficultyButtons;
        difficultyButtons.push_back(new RoundedButton(255, 240, 140, 50, "Easy", font,
            sf::Color(46, 204, 113), sf::Color(56, 224, 133), sf::Color(36, 184, 93)));
        difficultyButtons.push_back(new RoundedButton(605, 240, 140, 50, "Medium", font,
            sf::Color(52, 152, 219), sf::Color(72, 172, 239), sf::Color(32, 132, 199)));
        difficultyButtons.push_back(new RoundedButton(255, 310, 140, 50, "Hard", font,
            sf::Color(230, 126, 34), sf::Color(250, 146, 54), sf::Color(210, 106, 14)));
        difficultyButtons.push_back(new RoundedButton(605, 310, 140, 50, "Master", font,
            sf::Color(231, 76, 60), sf::Color(251, 96, 80), sf::Color(211, 56, 40)));

        difficultyButtons[0]->setSelected(true);

        DynamicArray<RoundedButton*> gridButtons;
        gridButtons.push_back(new RoundedButton(350, 470, 120, 50, "4 x 4", font));
        gridButtons.push_back(new RoundedButton(530, 470, 120, 50, "9 x 9", font));

        gridButtons[1]->setSelected(true);

        RoundedButton* startButton = new RoundedButton(400, 560, 200, 55, "START GAME", font,
            sf::Color(0, 230, 230), sf::Color(20, 250, 250), sf::Color(0, 200, 200));

        RoundedButton* highScoreButton = new RoundedButton(400, 630, 200, 50, "HIGH SCORES", font,
            sf::Color(255, 192, 203), sf::Color(255, 210, 220), sf::Color(235, 172, 183));

        RoundedButton* hintButton = new RoundedButton(20, 240, 90, 40, "Hint", font,
            sf::Color(52, 152, 219), sf::Color(72, 172, 239), sf::Color(32, 132, 199));
        RoundedButton* undoButton = new RoundedButton(130, 240, 90, 40, "Undo", font,
            sf::Color(230, 126, 34), sf::Color(250, 146, 54), sf::Color(210, 106, 14));
        RoundedButton* pauseButton = new RoundedButton(20, 300, 90, 40, "Pause", font,
            sf::Color(0, 255, 255), sf::Color(0, 255, 255), sf::Color(0, 255, 255));
        RoundedButton* restartButton = new RoundedButton(130, 300, 90, 40, "Restart", font,
            sf::Color(231, 76, 60), sf::Color(251, 96, 80), sf::Color(211, 56, 40));
        RoundedButton* menuButton = new RoundedButton(75, 360, 90, 40, "Menu", font,
            sf::Color(149, 165, 166), sf::Color(169, 185, 186), sf::Color(129, 145, 146));

        RoundedButton* playAgainButton = new RoundedButton(400, 440, 200, 55, "PLAY AGAIN", font);
        RoundedButton* menuButton2 = new RoundedButton(400, 520, 200, 55, "MAIN MENU", font);

        RoundedButton* resumeButton = new RoundedButton(400, 420, 200, 55, "RESUME", font,
            sf::Color(46, 204, 113), sf::Color(56, 224, 133), sf::Color(36, 184, 93));
        RoundedButton* menuButton3 = new RoundedButton(400, 500, 200, 55, "MAIN MENU", font);

        RoundedButton* backFromScoresButton = new RoundedButton(400, 600, 200, 55, "BACK TO MENU", font);

        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::MouseButtonReleased) {
                    cout << "Current State: " << state << endl;
                }

                if (state == REGISTER) {
                    if (event.type == sf::Event::MouseButtonPressed) {
                        int mx = event.mouseButton.x;
                        int my = event.mouseButton.y;

                        if (mx >= 300 && mx <= 700 && my >= 250 && my <= 300) {
                            isUsernameActive = true;
                        }
                        else if (mx >= 300 && mx <= 700 && my >= 350 && my <= 400) {
                            isUsernameActive = false;
                        }
                    }

                    if (event.type == sf::Event::TextEntered) {
                        if (event.text.unicode == '\b') {
                            if (isUsernameActive && !username.empty()) {
                                username.pop_back();
                            }
                            else if (!isUsernameActive && !password.empty()) {
                                password.pop_back();
                            }
                        }
                        else if (event.text.unicode == '\t') {
                            isUsernameActive = !isUsernameActive;
                        } if (event.text.unicode == '\r') {
                            if (!username.empty() && !password.empty()) {
                                if (userManager.registerUser(username, password)) {
                                    isLoggedIn = true;
                                    state = SPLASH;
                                    splashClock.restart();

                                }
                                else {
                                    loginMessage = "Invalid username or password!";
                                    loginMessageTimer = 3.0f;
                                    password.clear(); // Only clear password on FAILURE
                                }
                            }
                        }
                        else if (event.text.unicode < 128 && event.text.unicode >= 32) {
                            if (isUsernameActive && username.length() < 20) {
                                username += static_cast<char>(event.text.unicode);
                            }
                            else if (!isUsernameActive && password.length() < 20) {
                                password += static_cast<char>(event.text.unicode);
                            }
                        }
                    }

                    if (registerButton->isClicked(event, window)) {
                        if (!username.empty() && !password.empty()) {
                            if (userManager.registerUser(username, password)) {
                                isLoggedIn = true;
                                state = SPLASH;
                                splashClock.restart();
                            }
                            else {
                                loginMessage = "Username already exists!";
                                loginMessageTimer = 3.0f;
                            }
                        }
                        else {
                            loginMessage = "Please enter username and password";
                            loginMessageTimer = 3.0f;
                        }
                    }

                    if (switchToLoginButton->isClicked(event, window)) {
                        state = LOGIN;
                        username.clear();
                        password.clear();
                        loginMessage.clear();
                        loginMessageTimer = 0.0f;
                        isUsernameActive = true;
                    }
                }

                else if (state == LOGIN) {
                    if (event.type == sf::Event::MouseButtonPressed) {
                        int mx = event.mouseButton.x;
                        int my = event.mouseButton.y;

                        if (mx >= 300 && mx <= 700 && my >= 250 && my <= 300) {
                            isUsernameActive = true;
                        }
                        else if (mx >= 300 && mx <= 700 && my >= 350 && my <= 400) {
                            isUsernameActive = false;
                        }
                    }

                    if (event.type == sf::Event::TextEntered) {
                        if (event.text.unicode == '\b') {
                            if (isUsernameActive && !username.empty()) {
                                username.pop_back();
                            }
                            else if (!isUsernameActive && !password.empty()) {
                                password.pop_back();
                            }
                        }
                        else if (event.text.unicode == '\t') {
                            isUsernameActive = !isUsernameActive;
                        }
                        else if (event.text.unicode == '\r') {
                            if (!username.empty() && !password.empty()) {
                                if (userManager.validateLogin(username, password)) {
                                    isLoggedIn = true;
                                    state = SPLASH;
                                    splashClock.restart();
                                }
                                else {
                                    loginMessage = "Invalid username or password!";
                                    loginMessageTimer = 3.0f;
                                    password.clear();
                                }
                            }
                        }
                        else if (event.text.unicode < 128 && event.text.unicode >= 32) {
                            if (isUsernameActive && username.length() < 20) {
                                username += static_cast<char>(event.text.unicode);
                            }
                            else if (!isUsernameActive && password.length() < 20) {
                                password += static_cast<char>(event.text.unicode);
                            }
                        }
                    }

                    if (loginButton->isClicked(event, window)) {
                        cout << "LOGIN BUTTON CLICKED!" << endl;

                        if (!username.empty() && !password.empty()) {
                            cout << "Username: " << username << endl;
                            cout << "Password: " << password << endl;

                            if (userManager.validateLogin(username, password)) {
                                cout << "VALIDATION SUCCESS" << endl;
                                isLoggedIn = true;
                                state = SPLASH;
                                splashClock.restart();
                            }
                            else {
                                cout << "VALIDATION FAILED" << endl;
                                loginMessage = "Invalid username or password!";
                                loginMessageTimer = 3.0f;
                                password.clear();
                            }
                        }
                        else {
                            cout << "USERNAME OR PASSWORD EMPTY!" << endl;
                            loginMessage = "Please enter username and password";
                            loginMessageTimer = 3.0f;
                        }
                    }

                    if (switchToRegisterButton->isClicked(event, window)) {
                        state = REGISTER;
                        username.clear();
                        password.clear();
                        loginMessage.clear();
                        loginMessageTimer = 0.0f;
                        isUsernameActive = true;
                    }
                }

                else if (state == MENU) {
                    for (int i = 0; i < difficultyButtons.getSize(); i++) {
                        if (difficultyButtons[i]->isClicked(event, window)) {
                            selectedDifficulty = difficultyButtons[i]->text.getString();
                            for (int j = 0; j < difficultyButtons.getSize(); j++) {
                                difficultyButtons[j]->setSelected(false);
                            }
                            difficultyButtons[i]->setSelected(true);
                        }
                    }

                    for (int i = 0; i < gridButtons.getSize(); i++) {
                        if (gridButtons[i]->isClicked(event, window)) {
                            selectedGridSize = (i == 0) ? 4 : 9;
                            for (int j = 0; j < gridButtons.getSize(); j++) {
                                gridButtons[j]->setSelected(false);
                            }
                            gridButtons[i]->setSelected(true);
                        }
                    }

                    if (startButton->isClicked(event, window)) {
                        state = LOADING;
                        loadingClock.restart();

                        if (game) delete game;
                        game = new SudokuGame(selectedGridSize);
                        game->setDifficulty(selectedDifficulty);

                        cellSize = (selectedGridSize == 9) ? 50 : 80;
                        offsetX = (selectedGridSize == 9) ? 280 : 320;
                        offsetY = (selectedGridSize == 9) ? 80 : 150;
                    }

                    if (highScoreButton->isClicked(event, window)) {
                        state = HIGHSCORES;
                        scoreManager.loadScores();
                    }
                }

                else if (state == HIGHSCORES) {
                    if (backFromScoresButton->isClicked(event, window)) {
                        state = MENU;
                    }
                }

                else if (state == PLAYING) {
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                        int mouseX = event.mouseButton.x;
                        int mouseY = event.mouseButton.y;

                        int col = (mouseX - offsetX) / cellSize;
                        int row = (mouseY - offsetY) / cellSize;

                        if (row >= 0 && row < game->getGridSize() && col >= 0 && col < game->getGridSize()) {
                            selectedRow = row;
                            selectedCol = col;
                        }

                        int gridSize = game->getGridSize();
                        int numButtons = (gridSize == 9) ? 9 : 4;
                        float keyboardY = offsetY + gridSize * cellSize + 20;
                        float buttonSize = 45;
                        float spacing = 8;
                        float totalWidth = numButtons * buttonSize + (numButtons - 1) * spacing;
                        float keyboardX = offsetX + (gridSize * cellSize - totalWidth) / 2;

                        for (int i = 1; i <= numButtons; i++) {
                            float btnX = keyboardX + (i - 1) * (buttonSize + spacing);
                            if (mouseX >= btnX && mouseX <= btnX + buttonSize &&
                                mouseY >= keyboardY && mouseY <= keyboardY + buttonSize) {
                                if (game->makeMove(selectedRow, selectedCol, i)) {
                                    if (game->isComplete()) {
                                        state = WON;
                                        timerRunning = false;
                                        HighScore score(username, game->getDifficultyName(),
                                            elapsedSeconds, game->getGridSize());
                                        scoreManager.saveScore(score);
                                    }
                                    else {
                                        showMessage("Move accepted!");
                                    }
                                }
                                else {
                                    showMessage("Invalid move! Mistake " + to_string(game->getMistakeCount()) + "/3");
                                    if (game->getMistakeCount() >= 3) {
                                        state = GAME_OVER;
                                        timerRunning = false;
                                    }
                                }
                                break;
                            }
                        }
                    }

                    if (event.type == sf::Event::KeyPressed) {
                        if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num9) {
                            int num = event.key.code - sf::Keyboard::Num0;
                            if (num <= game->getGridSize()) {
                                if (game->makeMove(selectedRow, selectedCol, num)) {
                                    if (game->isComplete()) {
                                        state = WON;
                                        timerRunning = false;
                                        HighScore score(username, game->getDifficultyName(),
                                            elapsedSeconds, game->getGridSize());
                                        scoreManager.saveScore(score);
                                    }
                                    else {
                                        showMessage("Move accepted!");
                                    }
                                }
                                else {
                                    showMessage("Invalid move! Mistake " + to_string(game->getMistakeCount()) + "/3");
                                    if (game->getMistakeCount() >= 3) {
                                        state = GAME_OVER;
                                        timerRunning = false;
                                    }
                                }
                            }
                        }
                        else if (event.key.code == sf::Keyboard::Num0 ||
                            event.key.code == sf::Keyboard::Backspace ||
                            event.key.code == sf::Keyboard::Delete) {
                            if (game->makeMove(selectedRow, selectedCol, 0)) {
                                showMessage("Cell cleared!");
                            }
                        }
                        else if (event.key.code == sf::Keyboard::Up) {
                            selectedRow = (selectedRow - 1 + game->getGridSize()) % game->getGridSize();
                        }
                        else if (event.key.code == sf::Keyboard::Down) {
                            selectedRow = (selectedRow + 1) % game->getGridSize();
                        }
                        else if (event.key.code == sf::Keyboard::Left) {
                            selectedCol = (selectedCol - 1 + game->getGridSize()) % game->getGridSize();
                        }
                        else if (event.key.code == sf::Keyboard::Right) {
                            selectedCol = (selectedCol + 1) % game->getGridSize();
                        }
                    }

                    if (hintButton->isClicked(event, window)) {
                        if (game->getHintCount() >= game->getMaxHints()) {
                            showMessage("No more hints available!");
                        }
                        else {
                            Hint hint = game->getBestHint();
                            if (hint.priority != 999) {
                                // Verify cell is actually empty before showing
                                if (game->getCellValue(hint.row, hint.col) == 0) {
                                    showMessage("Try " + to_string(hint.value) + " at Row " +
                                        to_string(hint.row + 1) + ", Col " + to_string(hint.col + 1));
                                    selectedRow = hint.row;
                                    selectedCol = hint.col;
                                }
                                else {
                                    showMessage("Hint cell already filled!");
                                }
                            }
                            else {
                                showMessage("No hints available!");
                            }
                        }
                    }

                    if (undoButton->isClicked(event, window)) {
                        game->undo();
                        showMessage("Move undone!");
                    }

                    if (pauseButton->isClicked(event, window)) {
                        state = PAUSED;
                        timerRunning = false;
                    }

                    if (restartButton->isClicked(event, window)) {
                        state = LOADING;
                        loadingClock.restart();
                        game->generatePuzzle();
                        selectedRow = selectedCol = 0;
                        elapsedSeconds = 0;
                        timerRunning = false;
                    }

                    if (menuButton->isClicked(event, window)) {
                        state = MENU;
                        timerRunning = false;
                        elapsedSeconds = 0;
                    }
                }

                else if (state == PAUSED) {
                    if (resumeButton->isClicked(event, window)) {
                        state = PLAYING;
                        timerRunning = true;
                        timerClock.restart();
                    }

                    if (menuButton3->isClicked(event, window)) {
                        state = MENU;
                        timerRunning = false;
                        elapsedSeconds = 0;
                    }
                }

                else if (state == WON || state == GAME_OVER) {
                    if (playAgainButton->isClicked(event, window)) {
                        state = LOADING;
                        loadingClock.restart();
                        game->generatePuzzle();
                        selectedRow = selectedCol = 0;
                        elapsedSeconds = 0;
                        timerRunning = false;
                    }

                    if (menuButton2->isClicked(event, window)) {
                        state = MENU;
                        elapsedSeconds = 0;
                    }
                }
            }

            if (state == PLAYING && timerRunning) {
                if (timerClock.getElapsedTime().asSeconds() >= 1.0f) {
                    elapsedSeconds++;
                    timerClock.restart();
                }
            }

            float deltaTime = clock.restart().asSeconds();
            if (messageTimer > 0) {
                messageTimer -= deltaTime;
            }
            if (loginMessageTimer > 0) {
                loginMessageTimer -= deltaTime;
            }

            if (state == SPLASH) {
                if (splashClock.getElapsedTime().asSeconds() >= 2.5f) {
                    state = MENU;
                }
            }

            if (state == LOADING) {
                if (loadingClock.getElapsedTime().asSeconds() >= 1.5f) {
                    game->generatePuzzle();
                    state = PLAYING;
                    selectedRow = selectedCol = 0;
                    elapsedSeconds = 0;
                    timerRunning = true;
                    timerClock.restart();
                }
            }

            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);

            if (state == REGISTER) {
                registerButton->update(mousePos, mousePressed);
                switchToLoginButton->update(mousePos, mousePressed);
            }
            else if (state == LOGIN) {
                loginButton->update(mousePos, mousePressed);
                switchToRegisterButton->update(mousePos, mousePressed);
            }
            else if (state == MENU) {
                for (int i = 0; i < difficultyButtons.getSize(); i++) {
                    difficultyButtons[i]->update(mousePos, mousePressed);
                }
                for (int i = 0; i < gridButtons.getSize(); i++) {
                    gridButtons[i]->update(mousePos, mousePressed);
                }
                startButton->update(mousePos, mousePressed);
                highScoreButton->update(mousePos, mousePressed);
            }
            else if (state == PLAYING) {
                hintButton->update(mousePos, mousePressed);
                undoButton->update(mousePos, mousePressed);
                pauseButton->update(mousePos, mousePressed);
                restartButton->update(mousePos, mousePressed);
                menuButton->update(mousePos, mousePressed);
            }
            else if (state == PAUSED) {
                resumeButton->update(mousePos, mousePressed);
                menuButton3->update(mousePos, mousePressed);
            }
            else if (state == WON || state == GAME_OVER) {
                playAgainButton->update(mousePos, mousePressed);
                menuButton2->update(mousePos, mousePressed);
            }
            else if (state == HIGHSCORES) {
                backFromScoresButton->update(mousePos, mousePressed);
            }

            window.clear(sf::Color(15, 32, 39));

            if (state == REGISTER) {
                drawRegister();
                registerButton->draw(window);
                switchToLoginButton->draw(window);
            }
            else if (state == LOGIN) {
                drawLogin();
                loginButton->draw(window);
                switchToRegisterButton->draw(window);
            }
            else if (state == SPLASH) {
                drawSplash();
            }
            else if (state == MENU) {
                drawMenu();
                for (int i = 0; i < difficultyButtons.getSize(); i++) {
                    difficultyButtons[i]->draw(window);
                }
                for (int i = 0; i < gridButtons.getSize(); i++) {
                    gridButtons[i]->draw(window);
                }
                startButton->draw(window);
                highScoreButton->draw(window);
            }
            else if (state == LOADING) {
                drawLoading();
            }
            else if (state == PLAYING) {
                drawGameUI();
                hintButton->draw(window);
                undoButton->draw(window);
                pauseButton->draw(window);
                restartButton->draw(window);
                menuButton->draw(window);
            }
            else if (state == PAUSED) {
                drawGameUI();
                resumeButton->draw(window);
                menuButton3->draw(window);
            }
            else if (state == WON) {
                drawWinScreen();
                playAgainButton->draw(window);
                menuButton2->draw(window);
            }
            else if (state == GAME_OVER) {
                drawGameOver();
                playAgainButton->draw(window);
                menuButton2->draw(window);
            }
            else if (state == HIGHSCORES) {
                drawHighScores();
                backFromScoresButton->draw(window);
            }

            window.display();
        }

        delete registerButton;
        delete loginButton;
        delete switchToLoginButton;
        delete switchToRegisterButton;
        for (int i = 0; i < difficultyButtons.getSize(); i++) {
            delete difficultyButtons[i];
        }
        for (int i = 0; i < gridButtons.getSize(); i++) {
            delete gridButtons[i];
        }
        delete startButton;
        delete highScoreButton;
        delete hintButton;
        delete undoButton;
        delete pauseButton;
        delete restartButton;
        delete menuButton;
        delete playAgainButton;
        delete menuButton2;
        delete resumeButton;
        delete menuButton3;
        delete backFromScoresButton;
    }
};

#endif //SUDOKUGAME_SUDOKUUI_H