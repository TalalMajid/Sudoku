#ifndef SUDOKUGAME_SUDOKUGAME_H
#define SUDOKUGAME_SUDOKUGAME_H

#include <ctime>
#include <string>
#include <SFML/Graphics/Color.hpp>

#include "GameStructures.h"
#include "DynamicArray.h"
#include "HashSet.h"
#include "PriorityQueue.h"
#include "Stack.h"
using namespace std;

struct DifficultyNode {
    string name;
    int cellsToRemove;
    int maxHints;
    sf::Color color;
    DifficultyNode* next;
    DifficultyNode* prev;

    DifficultyNode(string n, int cells, int hints, sf::Color c)
        : name(n), cellsToRemove(cells), maxHints(hints), color(c), next(nullptr), prev(nullptr) {
    }
};

class SudokuGame {
private:
    int gridSize;
    int boxSize;
    int** grid;
    int** solution;
    bool** isFixed;
    bool** isWrong;
    Stack<Move> moveHistory;
    PriorityQueue hintQueue;
    DifficultyNode* currentDifficulty;
    DifficultyNode* difficultyHead;

    HashSet** rowSets;
    HashSet** colSets;
    HashSet** boxSets;

    int mistakeCount;
    int hintCount;
    int maxHints;

    void initializeGrid() {
        grid = new int* [gridSize];
        solution = new int* [gridSize];
        isFixed = new bool* [gridSize];
        isWrong = new bool* [gridSize];

        for (int i = 0; i < gridSize; i++) {
            grid[i] = new int[gridSize];
            solution[i] = new int[gridSize];
            isFixed[i] = new bool[gridSize];
            isWrong[i] = new bool[gridSize];

            for (int j = 0; j < gridSize; j++) {
                grid[i][j] = 0;
                solution[i][j] = 0;
                isFixed[i][j] = false;
                isWrong[i][j] = false;
            }
        }
    }

    void deleteGrid() {
        for (int i = 0; i < gridSize; i++) {
            delete[] grid[i];
            delete[] solution[i];
            delete[] isFixed[i];
            delete[] isWrong[i];
        }
        delete[] grid;
        delete[] solution;
        delete[] isFixed;
        delete[] isWrong;
    }

    void initializeSets() {
        rowSets = new HashSet * [gridSize];
        colSets = new HashSet * [gridSize];
        boxSets = new HashSet * [gridSize];

        for (int i = 0; i < gridSize; i++) {
            rowSets[i] = new HashSet(gridSize * 2);
            colSets[i] = new HashSet(gridSize * 2);
            boxSets[i] = new HashSet(gridSize * 2);
        }
    }

    void deleteSets() {
        for (int i = 0; i < gridSize; i++) {
            delete rowSets[i];
            delete colSets[i];
            delete boxSets[i];
        }
        delete[] rowSets;
        delete[] colSets;
        delete[] boxSets;
    }

    void initializeDifficultyList() {
        // FIXED: Adjusted cell removal counts for better difficulty balance
        DifficultyNode* easy = new DifficultyNode("Easy", gridSize == 9 ? 30 : 6, 5, sf::Color(46, 204, 113));
        DifficultyNode* medium = new DifficultyNode("Medium", gridSize == 9 ? 40 : 8, 3, sf::Color(52, 152, 219));
        DifficultyNode* hard = new DifficultyNode("Hard", gridSize == 9 ? 48 : 10, 2, sf::Color(230, 126, 34));
        DifficultyNode* master = new DifficultyNode("Master", gridSize == 9 ? 54 : 11, 1, sf::Color(231, 76, 60));

        easy->next = medium;
        medium->prev = easy;
        medium->next = hard;
        hard->prev = medium;
        hard->next = master;
        master->prev = hard;
        master->next = easy;
        easy->prev = master;

        difficultyHead = easy;
        currentDifficulty = easy;
        maxHints = easy->maxHints;
    }

    int getBoxIndex(int row, int col) {
        return (row / boxSize) * boxSize + (col / boxSize);
    }

    bool isSafe(int row, int col, int num) {
        return !rowSets[row]->contains(num) &&
            !colSets[col]->contains(num) &&
            !boxSets[getBoxIndex(row, col)]->contains(num);
    }

    void addNumber(int row, int col, int num) {
        grid[row][col] = num;
        rowSets[row]->insert(num);
        colSets[col]->insert(num);
        boxSets[getBoxIndex(row, col)]->insert(num);
    }

    void removeNumber(int row, int col, int num) {
        grid[row][col] = 0;
        rowSets[row]->remove(num);
        colSets[col]->remove(num);
        boxSets[getBoxIndex(row, col)]->remove(num);
    }

    bool fillGrid() {
        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                if (grid[row][col] == 0) {
                    // Create shuffled array of numbers
                    int* numbers = new int[gridSize];
                    for (int i = 0; i < gridSize; i++) {
                        numbers[i] = i + 1;
                    }

                    // Shuffle
                    for (int i = gridSize - 1; i > 0; i--) {
                        int j = rand() % (i + 1);
                        int temp = numbers[i];
                        numbers[i] = numbers[j];
                        numbers[j] = temp;
                    }

                    // Try each number
                    for (int i = 0; i < gridSize; i++) {
                        int num = numbers[i];
                        if (isSafe(row, col, num)) {
                            addNumber(row, col, num);

                            if (fillGrid()) {
                                delete[] numbers;
                                return true;
                            }

                            removeNumber(row, col, num);
                        }
                    }
                    delete[] numbers;
                    return false;
                }
            }
        }
        return true;
    }

    bool isSafeCheck(int row, int col, int num, int** gridToCheck) {
        // Check row
        for (int c = 0; c < gridSize; c++) {
            if (gridToCheck[row][c] == num) return false;
        }

        // Check column
        for (int r = 0; r < gridSize; r++) {
            if (gridToCheck[r][col] == num) return false;
        }

        // Check box
        int boxRow = (row / boxSize) * boxSize;
        int boxCol = (col / boxSize) * boxSize;
        for (int r = boxRow; r < boxRow + boxSize; r++) {
            for (int c = boxCol; c < boxCol + boxSize; c++) {
                if (gridToCheck[r][c] == num) return false;
            }
        }

        return true;
    }

    // FIXED: Optimized solution counter with early exit
    void countSolutions(int& count, int** gridToCheck) {
        if (count > 1) return;  // Early exit if multiple solutions found

        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                if (gridToCheck[row][col] == 0) {
                    for (int num = 1; num <= gridSize; num++) {
                        if (isSafeCheck(row, col, num, gridToCheck)) {
                            gridToCheck[row][col] = num;
                            countSolutions(count, gridToCheck);
                            gridToCheck[row][col] = 0;

                            if (count > 1) return;  // Stop as soon as we find 2 solutions
                        }
                    }
                    return;
                }
            }
        }
        count++;
    }

    bool hasUniqueSolution() {
        // Create a completely separate grid copy
        int** tempGrid = new int*[gridSize];
        for (int i = 0; i < gridSize; i++) {
            tempGrid[i] = new int[gridSize];
            for (int j = 0; j < gridSize; j++) {
                tempGrid[i][j] = grid[i][j];
            }
        }

        int solutionCount = 0;
        countSolutions(solutionCount, tempGrid);

        // Clean up
        for (int i = 0; i < gridSize; i++) {
            delete[] tempGrid[i];
        }
        delete[] tempGrid;

        return solutionCount == 1;
    }

    void removeCells() {
        int targetCellsToRemove = currentDifficulty->cellsToRemove;
        int cellsRemoved = 0;
        int attempts = 0;
        int maxAttempts = targetCellsToRemove * 20;  // More attempts

        // Create list of all cells
        DynamicArray<int> cellIndices;
        for (int i = 0; i < gridSize * gridSize; i++) {
            cellIndices.push_back(i);
        }

        // Shuffle cell indices
        for (int i = cellIndices.getSize() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = cellIndices[i];
            cellIndices[i] = cellIndices[j];
            cellIndices[j] = temp;
        }

        int index = 0;
        while (cellsRemoved < targetCellsToRemove && attempts < maxAttempts && index < cellIndices.getSize()) {
            int cellIndex = cellIndices[index];
            int row = cellIndex / gridSize;
            int col = cellIndex % gridSize;

            if (grid[row][col] != 0) {
                int backup = grid[row][col];
                removeNumber(row, col, backup);

                bool shouldCheck = true;
                if (cellsRemoved > targetCellsToRemove - 10) {
                    // Near the end, always check
                    shouldCheck = true;
                } else if (gridSize == 9 && cellsRemoved > 35) {
                    // For 9x9 after 35 removals, check less frequently
                    shouldCheck = (attempts % 2 == 0);
                }

                bool isUnique = shouldCheck ? hasUniqueSolution() : true;

                if (isUnique) {
                    cellsRemoved++;
                    isFixed[row][col] = false;
                } else {
                    // Put it back
                    addNumber(row, col, backup);
                    isFixed[row][col] = true;
                }
            }

            index++;
            attempts++;
        }
    }

    void rebuildHashSets() {
        for (int i = 0; i < gridSize; i++) {
            rowSets[i]->clear();
            colSets[i]->clear();
            boxSets[i]->clear();
        }

        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                if (grid[row][col] != 0) {
                    rowSets[row]->insert(grid[row][col]);
                    colSets[col]->insert(grid[row][col]);
                    boxSets[getBoxIndex(row, col)]->insert(grid[row][col]);
                }
            }
        }
    }

    void generateHints() {
        hintQueue.clear();

        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                if (grid[row][col] == 0 && !isFixed[row][col]) {
                    DynamicArray<int> possible;
                    for (int num = 1; num <= gridSize; num++) {
                        if (isSafe(row, col, num)) {
                            possible.push_back(num);
                        }
                    }

                    if (possible.getSize() == 1) {
                        Hint h(row, col, possible[0], 1, "Naked Single");
                        hintQueue.push(h);
                    }
                    else if (possible.getSize() == 2) {
                        Hint h(row, col, possible[0], 2, "Hidden Pair");
                        hintQueue.push(h);
                    }
                }
            }
        }
    }

    // NEW: Helper to count filled cells
    int countFilledCells() {
        int count = 0;
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                if (grid[i][j] != 0) count++;
            }
        }
        return count;
    }

public:
    SudokuGame(int size = 9) : gridSize(size), boxSize(size == 9 ? 3 : 2), mistakeCount(0), hintCount(0), maxHints(5) {
        initializeGrid();
        initializeSets();
        initializeDifficultyList();
        srand(time(0));
    }

    ~SudokuGame() {
        deleteGrid();
        deleteSets();
    }

    void generatePuzzle() {
        int maxRetries = 5;  // Try up to 5 times to generate a valid puzzle
        bool validPuzzle = false;

        for (int retry = 0; retry < maxRetries && !validPuzzle; retry++) {
            // Clear everything
            for (int i = 0; i < gridSize; i++) {
                for (int j = 0; j < gridSize; j++) {
                    grid[i][j] = 0;
                    solution[i][j] = 0;
                    isFixed[i][j] = true;
                    isWrong[i][j] = false;
                }
            }

            for (int i = 0; i < gridSize; i++) {
                rowSets[i]->clear();
                colSets[i]->clear();
                boxSets[i]->clear();
            }

            while (!moveHistory.isEmpty()) moveHistory.pop();
            hintQueue.clear();
            mistakeCount = 0;
            hintCount = 0;
            maxHints = currentDifficulty->maxHints;

            // Generate complete grid
            fillGrid();

            // Save solution
            for (int i = 0; i < gridSize; i++) {
                for (int j = 0; j < gridSize; j++) {
                    solution[i][j] = grid[i][j];
                }
            }

            removeCells();

            int filledCells = countFilledCells();
            int totalCells = gridSize * gridSize;
            int targetFilled = totalCells - currentDifficulty->cellsToRemove;

            // Check if we have approximately the right number of cells
            if (filledCells >= targetFilled - 5 && filledCells <= targetFilled + 5) {
                // Final uniqueness check
                if (hasUniqueSolution()) {
                    validPuzzle = true;
                }
            }
        }

        // Generate hints for the final puzzle
        generateHints();
    }

    bool makeMove(int row, int col, int num) {
        if (isFixed[row][col]) return false;

        int prevValue = grid[row][col];

        if (prevValue != 0) {
            rowSets[row]->remove(prevValue);
            colSets[col]->remove(prevValue);
            boxSets[getBoxIndex(row, col)]->remove(prevValue);
        }

        if (num != 0 && !isSafe(row, col, num)) {
            if (prevValue != 0) {
                rowSets[row]->insert(prevValue);
                colSets[col]->insert(prevValue);
                boxSets[getBoxIndex(row, col)]->insert(prevValue);
            }
            mistakeCount++;
            isWrong[row][col] = true;
            return false;
        }

        moveHistory.push(Move(row, col, prevValue));

        grid[row][col] = num;
        isWrong[row][col] = false;
        if (num != 0) {
            rowSets[row]->insert(num);
            colSets[col]->insert(num);
            boxSets[getBoxIndex(row, col)]->insert(num);
        }

        return true;
    }

    void undo() {
        if (moveHistory.isEmpty()) return;

        Move lastMove = moveHistory.peek();
        moveHistory.pop();

        int currentValue = grid[lastMove.row][lastMove.col];

        if (currentValue != 0) {
            rowSets[lastMove.row]->remove(currentValue);
            colSets[lastMove.col]->remove(currentValue);
            boxSets[getBoxIndex(lastMove.row, lastMove.col)]->remove(currentValue);
        }

        grid[lastMove.row][lastMove.col] = lastMove.prevValue;
        isWrong[lastMove.row][lastMove.col] = false;
        if (lastMove.prevValue != 0) {
            rowSets[lastMove.row]->insert(lastMove.prevValue);
            colSets[lastMove.col]->insert(lastMove.prevValue);
            boxSets[getBoxIndex(lastMove.row, lastMove.col)]->insert(lastMove.prevValue);
        }
    }

    Hint getBestHint() {
        if (hintCount >= maxHints) {
            return Hint();
        }

        // Always regenerate hints to get current board state
        generateHints();

        // Pop hints until we find an empty cell
        while (!hintQueue.isEmpty()) {
            Hint hint = hintQueue.pop();

            // CRITICAL: Check if cell is STILL empty
            if (grid[hint.row][hint.col] == 0 && !isFixed[hint.row][hint.col]) {
                hintCount++;
                return hint;
            }
        }

        return Hint();
    }

    void setDifficulty(string diffName) {
        DifficultyNode* temp = difficultyHead;
        do {
            if (temp->name == diffName) {
                currentDifficulty = temp;
                maxHints = temp->maxHints;
                return;
            }
            temp = temp->next;
        } while (temp != difficultyHead);
    }

    string getDifficultyName() { return currentDifficulty->name; }
    sf::Color getDifficultyColor() { return currentDifficulty->color; }
    int getGridSize() { return gridSize; }
    int getCellValue(int row, int col) { return grid[row][col]; }
    bool isCellFixed(int row, int col) { return isFixed[row][col]; }
    bool isCellWrong(int row, int col) { return isWrong[row][col]; }
    int getMistakeCount() { return mistakeCount; }
    void resetMistakes() { mistakeCount = 0; }
    int getHintCount() { return hintCount; }
    int getMaxHints() { return maxHints; }

    bool isComplete() {
        for (int row = 0; row < gridSize; row++) {
            for (int col = 0; col < gridSize; col++) {
                if (grid[row][col] == 0) return false;
                if (grid[row][col] != solution[row][col]) return false;
            }
        }
        return true;
    }

    void changeGridSize(int newSize) {
        deleteGrid();
        deleteSets();

        gridSize = newSize;
        boxSize = (newSize == 9) ? 3 : 2;

        initializeGrid();
        initializeSets();
        initializeDifficultyList();
    }
};

#endif //SUDOKUGAME_SUDOKUGAME_H