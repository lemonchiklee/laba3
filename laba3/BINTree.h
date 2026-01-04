#ifndef BINTREE_H
#define BINTREE_H

#include <iostream>
#include <fstream>
#include <string>

struct TNode {
    int data;
    int height;
    struct TNode* left;
    struct TNode* right;
};

struct BINTree {
    struct TNode* root;
};

// Основные операции с деревом
void TCREATE(struct BINTree* tree);
void TDESTROY(struct BINTree* tree);
void TINSERT(struct BINTree* tree, int value);
bool TDEL(struct BINTree* tree, int value);
bool TIS_MEMBER(const struct BINTree* tree, int value);
void TPRINT(const struct BINTree* tree);

// Сериализация/Десериализация
void TSERIALIZE(const struct BINTree* tree, const std::string& filename);
void TDESERIALIZE(struct BINTree* tree, const std::string& filename);

#endif
