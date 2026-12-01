#include <iostream>
using namespace std;
struct Node { int key, s; Node *l, *r; Node(int k): key(k), s(1), l(0), r(0) {} };
int S(Node* x) { return x ? x->s : 0; }
Node* merge(Node* a, Node* b) {
if (!a) return b;
if (!b) return a;
if (b->key < a->key) swap(a, b); // smaller key stays on top
a->r = merge(a->r, b); // merge along the right path
if (S(a->l) < S(a->r)) swap(a->l, a->r); // keep the tree leftist
a->s = S(a->r) + 1;
return a;
}
Node* push(Node* root, int k) { return merge(root, new Node(k)); }
Node* pop(Node* root) { Node* t = merge(root->l, root->r); delete root; return t; }
int main() {
Node *q1 = 0, *q2 = 0;
for (int p : {10, 30, 50}) q1 = push(q1, p); // job queue 1
for (int p : {20, 40, 5}) q2 = push(q2, p); // job queue 2
Node* q = merge(q1, q2); // merge both queues
cout << "Merged queue order: ";
while (q) { cout << q->key << " "; q = pop(q); }
cout << endl;
}