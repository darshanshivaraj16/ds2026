#include <iostream>
using namespace std;
int parent[100], rnk[100];
void makeSet(int n) { for (int i = 0; i < n; i++) { parent[i] = i; rnk[i] = 0; } }
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); } // path compressi
on
void unite(int a, int b) {
a = find(a); b = find(b);
if (a == b) return;
if (rnk[a] < rnk[b]) swap(a, b); // union by rank
parent[b] = a;
if (rnk[a] == rnk[b]) rnk[a]++;
}
bool connected(int a, int b) { return find(a) == find(b); }
int main() {
makeSet(8);
unite(0, 1); unite(2, 3); unite(1, 3); unite(5, 6);
cout << "0 and 2 connected? " << (connected(0, 2) ? "Yes" : "No") << endl;
cout << "0 and 5 connected? " << (connected(0, 5) ? "Yes" : "No") << endl;
unite(3, 6);
cout << "After union(3,6): 0 and 5 connected? " << (connected(0, 5) ? "Yes" : "No") << endl
;
}