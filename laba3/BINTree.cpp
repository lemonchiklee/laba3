#include "BINTree.h"
#include <iomanip>

void TCREATE(struct BINTree* tree) {
    tree->root = nullptr;
}

struct TNode* TINSERT_recursive(struct TNode* node, int value) {
    if (node == nullptr) {
        struct TNode* newNode = new struct TNode;
        newNode->data = value;
        newNode->height = 1;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }
    if (value < node->data) {
        node->left = TINSERT_recursive(node->left, value);
    } else if (value > node->data) {
        node->right = TINSERT_recursive(node->right, value);
    }
    return node;
}

void TINSERT(struct BINTree* tree, int value) {
    tree->root = TINSERT_recursive(tree->root, value);
}

struct TNode* findMinValueNode(struct TNode* node) {
    struct TNode* current = node;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

struct TNode* TDEL_recursive(struct TNode* root, int value, bool& deleted) {
    if (root == nullptr) {
        return root;
    }

    if (value < root->data) {
        root->left = TDEL_recursive(root->left, value, deleted);
    } else if (value > root->data) {
        root->right = TDEL_recursive(root->right, value, deleted);
    } else {
        deleted = true;
        if (root->left == nullptr) {
            struct TNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            struct TNode* temp = root->left;
            delete root;
            return temp;
        }
        struct TNode* temp = findMinValueNode(root->right);
        root->data = temp->data;
        root->right = TDEL_recursive(root->right, temp->data, deleted);
    }
    return root;
}

bool TDEL(struct BINTree* tree, int value) {
    bool deleted = false;
    tree->root = TDEL_recursive(tree->root, value, deleted);
    return deleted;
}

struct TNode* TGET_recursive(struct TNode* node, int value) {
    if (node == nullptr || node->data == value) {
        return node;
    }
    if (value < node->data) {
        return TGET_recursive(node->left, value);
    }
    return TGET_recursive(node->right, value);
}

bool TIS_MEMBER(const struct BINTree* tree, int value) {
    return TGET_recursive(tree->root, value) != nullptr;
}

void printBSTRecursive(struct TNode* root, int space) {
    const int COUNT = 10;
    if (root == nullptr) {
        return;
    }

    space += COUNT;

    printBSTRecursive(root->right, space);

    std::cout << std::endl;
    for (int i = COUNT; i < space; i++) {
        std::cout << " ";
    }
    std::cout << root->data << std::endl;

    printBSTRecursive(root->left, space);
}

void TPRINT(const struct BINTree* tree) {
    if (tree->root == nullptr) {
        std::cout << "(empty tree)" << std::endl;
    } else {
        printBSTRecursive(tree->root, 0);
    }
}

void TDESTROY_recursive(struct TNode* node) {
    if (node != nullptr) {
        TDESTROY_recursive(node->left);
        TDESTROY_recursive(node->right);
        delete node;
    }
}

void TDESTROY(struct BINTree* tree) {
    TDESTROY_recursive(tree->root);
    tree->root = nullptr;
}

// Сериализация
void serializeHelper(struct TNode* node, std::ofstream& file) {
    if (node == nullptr) {
        int nullMarker = -1;
        file.write(reinterpret_cast<const char*>(&nullMarker), sizeof(int));
        return;
    }
    file.write(reinterpret_cast<const char*>(&node->data), sizeof(int));
    serializeHelper(node->left, file);
    serializeHelper(node->right, file);
}

void TSERIALIZE(const struct BINTree* tree, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file for writing");
    }
    serializeHelper(tree->root, file);
    file.close();
}

// Десериализация
struct TNode* deserializeHelper(std::ifstream& file) {
    int value;
    file.read(reinterpret_cast<char*>(&value), sizeof(int));

    if (value == -1) {
        return nullptr;
    }

    struct TNode* node = new struct TNode;
    node->data = value;
    node->height = 1;
    node->left = deserializeHelper(file);
    node->right = deserializeHelper(file);

    return node;
}

void TDESERIALIZE(struct BINTree* tree, const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file for reading");
    }
    TDESTROY(tree);
    tree->root = deserializeHelper(file);
    file.close();
}
