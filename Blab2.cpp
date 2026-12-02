#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
int key, s;
Node *l, *r;
Node(int k) : key(k), s(1), l(0), r(0) {}
};

int S(Node* x) {
return x ? x->s : 0;
}

Node* merge(Node* a, Node* b) {
if (!a) return b;
if (!b) return a;
if (b->key < a->key)
swap(a, b);
a->r = merge(a->r, b);
if (S(a->l) < S(a->r))
swap(a->l, a->r);
a->s = S(a->r) + 1;
return a;
}

Node* push(Node* root, int k) {
return merge(root, new Node(k));
}

Node* pop(Node* root) {
Node* t = merge(root->l, root->r);
delete root;
return t;
}
int main() {
Node* lists[3] = {0, 0, 0};
for (int t : {9, 3, 15})
lists[0] = push(lists[0], t);
for (int t : {4, 12})
lists[1] = push(lists[1], t);
for (int t : {1, 8, 20})
lists[2] = push(lists[2], t);
Node* all = 0;
for (int i = 0; i < 3; i++)
all = merge(all, lists[i]);
cout << "Combined event order: ";
while (all) {
cout << all->key << " ";
all = pop(all);
}
cout << endl;
return 0;
}
