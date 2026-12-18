#include <iostream>
#include <algorithm>
using namespace std;

// Each node stores a value, two child pointers and its height.
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// Return 0 when a node does not exist.
int getHeight(Node* node) {
    if (node == nullptr)
        return 0;
    return node->height;
}

// Balance factor = height of left subtree - height of right subtree.
int getBalance(Node* node) {
    if (node == nullptr)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Fix a Left-Left imbalance.
Node* rotateRight(Node* parent) {
    Node* child = parent->left;
    Node* middleSubtree = child->right;

    child->right = parent;
    parent->left = middleSubtree;

    parent->height = 1 + max(getHeight(parent->left), getHeight(parent->right));
    child->height = 1 + max(getHeight(child->left), getHeight(child->right));

    return child;
}

// Fix a Right-Right imbalance.
Node* rotateLeft(Node* parent) {
    Node* child = parent->right;
    Node* middleSubtree = child->left;

    child->left = parent;
    parent->right = middleSubtree;

    parent->height = 1 + max(getHeight(parent->left), getHeight(parent->right));
    child->height = 1 + max(getHeight(child->left), getHeight(child->right));

    return child;
}

// Insert a value and rebalance the tree if necessary.
Node* insert(Node* root, int value) {
    // First, insert the value using the normal BST rule.
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        return root; // Do not insert duplicate values.

    // Update the height after insertion.
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    // Check whether this node has become unbalanced.
    int balance = getBalance(root);

    // Case 1: Left-Left.
    if (balance > 1 && value < root->left->data)
        return rotateRight(root);

    // Case 2: Right-Right.
    if (balance < -1 && value > root->right->data)
        return rotateLeft(root);

    // Case 3: Left-Right.
    if (balance > 1 && value > root->left->data) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // Case 4: Right-Left.
    if (balance < -1 && value < root->right->data) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root; // No rotation is needed.
}

// Inorder traversal displays the values in ascending order.
void displayInorder(Node* root) {
    if (root == nullptr)
        return;

    displayInorder(root->left);
    cout << root->data << " ";
    displayInorder(root->right);
}

void deleteTree(Node* root) {
    if (root == nullptr)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int numberOfValues, value;

    cout << "How many values would you like to insert? ";
    cin >> numberOfValues;

    for (int i = 0; i < numberOfValues; i++) {
        cout << "Enter value " << i + 1 << ": ";
        cin >> value;
        root = insert(root, value);
    }

    cout << "\nValues in the AVL tree (inorder): ";
    displayInorder(root);
    cout << endl;

    deleteTree(root);
    return 0;
}
