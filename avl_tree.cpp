#include <algorithm>
#include <iostream>
#include <vector>

// AVL tree insertion demo for the assignment.
// Duplicate values are ignored.
struct Node {
    int key;
    int height;
    Node* left;
    Node* right;

    explicit Node(int value) : key(value), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* node) {
    return node == nullptr ? 0 : node->height;
}

int balanceFactor(Node* node) {
    return node == nullptr ? 0 : height(node->left) - height(node->right);
}

void updateHeight(Node* node) {
    node->height = 1 + std::max(height(node->left), height(node->right));
}

Node* rotateRight(Node* root) {
    Node* newRoot = root->left;
    Node* movedSubtree = newRoot->right;

    newRoot->right = root;
    root->left = movedSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

Node* rotateLeft(Node* root) {
    Node* newRoot = root->right;
    Node* movedSubtree = newRoot->left;

    newRoot->left = root;
    root->right = movedSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

Node* insert(Node* root, int key) {
    // 1. Insert as in a normal binary search tree.
    if (root == nullptr) {
        return new Node(key);
    }
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        return root; // Ignore duplicates.
    }

    // 2. Update this node and check whether it became unbalanced.
    updateHeight(root);
    const int balance = balanceFactor(root);

    // 3. Restore balance using one of the four AVL rotation cases.
    if (balance > 1 && key < root->left->key) {       // Left-Left
        return rotateRight(root);
    }
    if (balance < -1 && key > root->right->key) {     // Right-Right
        return rotateLeft(root);
    }
    if (balance > 1 && key > root->left->key) {       // Left-Right
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (balance < -1 && key < root->right->key) {     // Right-Left
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void printSideways(Node* root, int depth = 0) {
    if (root == nullptr) return;
    printSideways(root->right, depth + 1);
    for (int i = 0; i < depth; ++i) std::cout << "    ";
    std::cout << root->key << '\n';
    printSideways(root->left, depth + 1);
}

void printInOrder(Node* root) {
    if (root == nullptr) return;
    printInOrder(root->left);
    std::cout << root->key << ' ';
    printInOrder(root->right);
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    const std::vector<int> values = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    Node* root = nullptr;

    for (int value : values) {
        root = insert(root, value);
    }

    std::cout << "AVL tree after the given values (right side is printed first):\n";
    printSideways(root);
    std::cout << "In-order: ";
    printInOrder(root);

    std::cout << "\n\nInserting 44...\n";
    root = insert(root, 44);
    std::cout << "AVL tree after inserting 44:\n";
    printSideways(root);
    std::cout << "In-order: ";
    printInOrder(root);
    std::cout << '\n';

    destroyTree(root);
    return 0;
}
