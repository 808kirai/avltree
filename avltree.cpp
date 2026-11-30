#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
    int height = 1;  //makes a new node to a leaf
    Node(int k) : key(k) {}
};

int height(Node* n) { return n ? n->height : 0; }

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

//the left height minus right height to be greater than 1 is left-heavy and-1 is right-heavy
int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

// y's left child x becomes the new subtree root
Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;  //the x right subtree moves under y
    x->right = y;
    updateHeight(y);     //y is lower now thus we update it first update it first
    updateHeight(x);
    return x;
}

//a mirror image of rotateRight
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, int key) {
    //a normal BST insert
    if (!node) return new Node(key);
    if (key < node->key)      node->left  = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;  // ignore duplicates

    updateHeight(node);
    int bf = balanceFactor(node);

    // Left-Left the new key went into the left child's left side
    if (bf > 1 && key < node->left->key)
        return rotateRight(node);

    // Right-Right the new key went into the right child's right side
    if (bf < -1 && key > node->right->key)
        return rotateLeft(node);

    //left to right to straighten the zig-zagthen rotate right
    if (bf > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    //right to left to straighten the zig-zag and then rotate left
    if (bf < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;  //when it's already balanced
}

//prints the tree sideway with the right subtree on top and the left on the bottom
void printTree(Node* node, int level = 0) {
    if (!node) return;
    printTree(node->right, level + 1);
    cout << string(level * 4, ' ') << node->key
         << " (bf=" << balanceFactor(node) << ")\n";
    printTree(node->left, level + 1);
}

void inorder(Node* node) {
    if (!node) return;
    inorder(node->left);
    cout << node->key << " ";
    inorder(node->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    for (int k : keys) root = insert(root, k);

    cout << "Before inserting 44:\n";
    printTree(root);

    root = insert(root, 44);  //causing a right-left rotation at 40

    cout << "\nAfter inserting 44:\n";
    printTree(root);

    cout << "\nInorder: ";
    inorder(root);
    cout << "\n";
    return 0;
}