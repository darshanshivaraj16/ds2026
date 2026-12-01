#include <iostream>
using namespace std;
const int T = 2; // minimum degree: max 3 keys per node
struct BNode {
int k[2*T-1]; BNode* c[2*T]; int n; bool leaf;
BNode(bool l): n(0), leaf(l) { for (int i = 0; i < 2*T; i++) c[i] = 0; }
};
void splitChild(BNode* x, int i) { // split full child x->c[i]
BNode* y = x->c[i]; BNode* z = new BNode(y->leaf); z->n = T-1;
for (int j = 0; j < T-1; j++) z->k[j] = y->k[j+T];
if (!y->leaf) for (int j = 0; j < T; j++) z->c[j] = y->c[j+T];
y->n = T-1;
for (int j = x->n; j >= i+1; j--) x->c[j+1] = x->c[j];
x->c[i+1] = z;
for (int j = x->n-1; j >= i; j--) x->k[j+1] = x->k[j];
x->k[i] = y->k[T-1]; x->n++; // middle key moves up
}
void insertNonFull(BNode* x, int key) {
int i = x->n - 1;
if (x->leaf) {
while (i >= 0 && x->k[i] > key) { x->k[i+1] = x->k[i]; i--; }
x->k[i+1] = key; x->n++;
} else {
while (i >= 0 && x->k[i] > key) i--;
i++;
if (x->c[i]->n == 2*T-1) { splitChild(x, i); if (key > x->k[i]) i++; }
insertNonFull(x->c[i], key);
}
}
BNode* insert(BNode* root, int key) {
if (!root) { root = new BNode(true); root->k[0] = key; root->n = 1; return root; }
if (root->n == 2*T-1) { BNode* s = new BNode(false); s->c[0] = root; splitChild(s, 0); root
= s; }
insertNonFull(root, key);
return root;
}
void show(BNode* x, int d = 0) { // print tree level by level (indented)
cout << string(d*4, ' ') << "[ ";
for (int i = 0; i < x->n; i++) cout << x->k[i] << " ";
cout << "]" << endl;
if (!x->leaf) for (int i = 0; i <= x->n; i++) show(x->c[i], d+1);
}
int main() {
BNode* root = 0;
for (int k : {10, 20, 5, 6, 12, 30, 7, 17}) root = insert(root, k);
cout << "B-Tree structure:" << endl; show(root);
}