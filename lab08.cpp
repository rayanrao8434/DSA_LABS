
#include <iostream>
#include <algorithm>
#include <map>
#include <ctime>
using namespace std;

struct Node {
    int key, height;
    Node *left, *right;

    Node(int x) {
        key = x;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* n) {
    return n ? n->height : 0;
}

int balance(Node* n) {
    return n ? getHeight(n->left) - getHeight(n->right) : 0;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* t = x->right;

    x->right = y;
    y->left = t;

    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* t = y->left;

    y->left = x;
    x->right = t;

    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));

    return y;
}

Node* insertAVL(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    if (key < root->key)
        root->left = insertAVL(root->left, key);
    else if (key > root->key)
        root->right = insertAVL(root->right, key);
    else
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int b = balance(root);

    // LL
    if (b > 1 && key < root->left->key)
        return rightRotate(root);

    // RR
    if (b < -1 && key > root->right->key)
        return leftRotate(root);

    // LR
    if (b > 1 && key > root->left->key) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if (b < -1 && key < root->right->key) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* insertBST(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    if (key < root->key)
        root->left = insertBST(root->left, key);
    else
        root->right = insertBST(root->right, key);

    return root;
}

bool searchTree(Node* root, int key) {
    while (root != NULL) {
        if (root->key == key)
            return true;
        if (key < root->key)
            root = root->left;
        else
            root = root->right;
    }
    return false;
}

int main() {
    Node *avl = NULL, *bst = NULL;
    map<int, int> mp;

    // Insert sorted keys
    for (int i = 1; i <= 1000; i++) {
        avl = insertAVL(avl, i);
        bst = insertBST(bst, i);
        mp[i] = i;
    }

    cout << "AVL TREE\n";
    cout << "AVL height: " << getHeight(avl) << endl;
    cout << "BST height: " << getHeight(bst) << endl;

    cout << "\nBalance verification: ";
    if (balance(avl) >= -1 && balance(avl) <= 1)
        cout << "Root is balanced\n";
    else
        cout << "Root is not balanced\n";

    cout << "\nSEARCH TEST\n";
    int key = 750;
    clock_t start, finish;

    start = clock();
    for (int i = 0; i < 100000; i++)
        searchTree(bst, key);
    finish = clock();
    cout << "BST time: "
         << double(finish - start) / CLOCKS_PER_SEC << " seconds\n";

    start = clock();
    for (int i = 0; i < 100000; i++)
        searchTree(avl, key);
    finish = clock();
    cout << "AVL time: "
         << double(finish - start) / CLOCKS_PER_SEC << " seconds\n";

    start = clock();
    for (int i = 0; i < 100000; i++)
        mp.find(key);
    finish = clock();
    cout << "Map time: "
         << double(finish - start) / CLOCKS_PER_SEC << " seconds\n";

    return 0;
}


