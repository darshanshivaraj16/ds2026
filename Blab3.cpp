#include <iostream>
#include <algorithm>
using namespace std;
struct Node {
int key;
Node *left, *right;
Node(int k) {
key = k;
left = right = nullptr;
}
};
// Right rotation
Node* rightRotate(Node* x) {
Node* y = x->left;
x->left = y->right;
y->right = x;
return y;
}
// Left rotation
Node* leftRotate(Node* x) {
Node* y = x->right;
x->right = y->left;
y->left = x;
return y;
}
// Splay operation
Node* splay(Node* root, int key) {
if (root == nullptr || root->key == key)
return root;
// Key is in the left subtree
if (key < root->key) {
if (root->left == nullptr)
return root;
// Zig-Zig case
if (key < root->left->key) {
root->left->left = splay(root->left->left, key);
root = rightRotate(root);
}
// Zig-Zag case
else if (key > root->left->key) {
root->left->right = splay(root->left->right, key);
if (root->left->right != nullptr)
root->left = leftRotate(root->left);
}
return (root->left == nullptr) ? root : rightRotate(root);
}
else {
if (root->right == nullptr)
return root;
// Zag-Zag case
if (key > root->right->key) {
root->right->right = splay(root->right->right, key);
root = leftRotate(root);
}
// Zag-Zig case
else if (key < root->right->key) {
root->right->left = splay(root->right->left, key);
if (root->right->left != nullptr)
root->right = rightRotate(root->right);
}
return (root->right == nullptr) ? root : leftRotate(root);
}
}
// Insert a key into the Splay Tree
Node* insert(Node* root, int key) {
if (root == nullptr)
return new Node(key);
root = splay(root, key);
if (root->key == key)
return root;
Node* newNode = new Node(key);
if (key < root->key) {
newNode->right = root;
newNode->left = root->left;
root->left = nullptr;
}
else {
newNode->left = root;
newNode->right = root->right;
root->right = nullptr;
}
return newNode;
}
int main() {
Node* root = nullptr;
// Insert items into the Splay Tree
for (int k : {10, 20, 30, 40, 50})
root = insert(root, k);
// Access items and move each accessed item to the root
for (int k : {10, 30, 10, 50, 10}) {
root = splay(root, k);
cout << "Accessed " << k
<< " -> most recently used (root) = "
<< root->key << endl;
}
return 0;
}