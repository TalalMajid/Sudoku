#ifndef SUDOKUGAME_HIGHSCOREBST_H
#define SUDOKUGAME_HIGHSCOREBST_H

#include "DynamicArray.h"
#include "GameStructures.h"

class BSTNode {
public:
    HighScore data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(HighScore score) : data(score), left(nullptr), right(nullptr) {}
};

class HighScoreBST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, HighScore score) {
        if (node == nullptr) {
            return new BSTNode(score);
        }

        if (score.timeSeconds < node->data.timeSeconds) {
            node->left = insert(node->left, score);
        }
        else {
            node->right = insert(node->right, score);
        }

        return node;
    }

    void inOrderTraversal(BSTNode* node, DynamicArray<HighScore>& scores) {
        if (node == nullptr) return;

        inOrderTraversal(node->left, scores);
        scores.push_back(node->data);
        inOrderTraversal(node->right, scores);
    }

    void deleteTree(BSTNode* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    HighScoreBST() : root(nullptr) {}

    ~HighScoreBST() {
        deleteTree(root);
    }

    void addScore(HighScore score) {
        root = insert(root, score);
    }

    void getSortedScores(DynamicArray<HighScore>& scores) {
        inOrderTraversal(root, scores);
    }

    void clear() {
        deleteTree(root);
        root = nullptr;
    }
};

#endif //SUDOKUGAME_HIGHSCOREBST_H