#include <iostream>
#include <initializer_list>
using namespace std;
const int T = 2;
struct BNode {
int k[2 * T - 1];
BNode* c[2 * T];
int n;
bool leaf;
BNode(bool isLeaf) {
n = 0;
leaf = isLeaf;
for (int i = 0; i < 2 * T; i++)
c[i] = nullptr;
}
};
// Split a full child node
void splitChild(BNode* x, int i) {
BNode* y = x->c[i];
BNode* z = new BNode(y->leaf);
z->n = T - 1;
for (int j = 0; j < T - 1; j++)
z->k[j] = y->k[j + T];
if (!y->leaf) {
for (int j = 0; j < T; j++)
z->c[j] = y->c[j + T];
}
y->n = T - 1;
for (int j = x->n; j >= i + 1; j--)
x->c[j + 1] = x->c[j];
x->c[i + 1] = z;
for (int j = x->n - 1; j >= i; j--)
x->k[j + 1] = x->k[j];
x->k[i] = y->k[T - 1];
x->n++;
}
// Insert into a non-full node
void insertNonFull(BNode* x, int key) {
int i = x->n - 1;
if (x->leaf) {
    while (i >= 0 && key < x->k[i]) {
x->k[i + 1] = x->k[i];
i--;
}
x->k[i + 1] = key;
x->n++;
}
else {
while (i >= 0 && key < x->k[i])
i--;
i++;
if (x->c[i]->n == 2 * T - 1) {
splitChild(x, i);
if (key > x->k[i])
i++;
}
insertNonFull(x->c[i], key);
}
}
// Insert a key into the B-Tree
BNode* insert(BNode* root, int key) {
if (root == nullptr) {
root = new BNode(true);
root->k[0] = key;
root->n = 1;
return root;
}
if (root->n == 2 * T - 1) {
BNode* s = new BNode(false);
s->c[0] = root;
splitChild(s, 0);
int i = 0;
if (key > s->k[0])
i++;
insertNonFull(s->c[i], key);
return s;
}
insertNonFull(root, key);
return root;
}
// Search for a key in the B-Tree
bool search(BNode* x, int key) {
if (x == nullptr)
return false;
int i = 0;
while (i < x->n && key > x->k[i])
i++;
if (i < x->n && x->k[i] == key)
return true;
return x->leaf ? false : search(x->c[i], key);
}
int main() {
BNode* root = nullptr;
// Insert keys into the B-Tree
for (int k : {15, 25, 5, 35, 45, 10, 20})
root = insert(root, k);
// Verify successful and unsuccessful searches
for (int q : {20, 22, 5, 50}) {
cout << "Key " << q
<< (search(root, q) ? " exists" : " not found")
<< " in index" << endl;
}
return 0;
}