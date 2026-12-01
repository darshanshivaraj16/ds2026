
#include <iostream>
#include <initializer_list>
using namespace std;

struct Node {
    int key;
    Node *l, *r;

    Node(int k) : key(k), l(0), r(0) {}
};

Node* rotR(Node* x) {
    Node* y = x->l;
    x->l = y->r;
    y->r = x;
    return y;
}

Node* rotL(Node* x) {
    Node* y = x->r;
    x->r = y->l;
    y->l = x;
    return y;
}

Node* splay(Node* root, int k) {
    if (!root || root->key == k)
        return root;

    if (k < root->key) {
        if (!root->l)
            return root;

        if (k < root->l->key) {
            root->l->l = splay(root->l->l, k);
            root = rotR(root);
        }
        else if (k > root->l->key) {
            root->l->r = splay(root->l->r, k);

            if (root->l->r)
                root->l = rotL(root->l);
        }

        return root->l ? rotR(root) : root;
    }
    else {
        if (!root->r)
            return root;

        if (k > root->r->key) {
            root->r->r = splay(root->r->r, k);
            root = rotL(root);
        }
        else if (k < root->r->key) {
            root->r->l = splay(root->r->l, k);

            if (root->r->l)
                root->r = rotR(root->r);
        }

        return root->r ? rotL(root) : root;
    }
}

Node* insert(Node* root, int k) {
    if (!root)
        return new Node(k);

    root = splay(root, k);

    if (root->key == k)
        return root;

    Node* n = new Node(k);

    if (k < root->key) {
        n->r = root;
        n->l = root->l;
        root->l = 0;
    }
    else {
        n->l = root;
        n->r = root->r;
        root->r = 0;
    }

    return n;
}

void preorder(Node* r) {
    if (r) {
        cout << r->key << " ";
        preorder(r->l);
        preorder(r->r);
    }
}

int main() {
    Node* root = 0;

    int values[] = {50, 30, 70, 20, 40, 60};

    for (int i = 0; i < 6; i++)
        root = insert(root, values[i]);

    cout << "Root after inserts : " << root->key << endl;
    cout << "Preorder : ";
    preorder(root);

    root = splay(root, 20);

    cout << endl << "Search 20 -> root : " << root->key << endl;
    cout << "Preorder : ";
    preorder(root);

    root = splay(root, 60);

    cout << endl << "Search 60 -> root : " << root->key << endl;
    cout << "Preorder : ";
    preorder(root);

    cout << endl;

    return 0;
}
