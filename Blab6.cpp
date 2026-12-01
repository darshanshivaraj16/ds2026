#include <iostream>
#include <algorithm>
using namespace std;
const int MAX = 100;
int parent[MAX];
int rnk[MAX];
// Initialize disjoint sets
void makeSet(int n) {
for (int i = 0; i < n; i++) {
parent[i] = i;
rnk[i] = 0;
}
}
// Find the representative using path compression
int find(int x) {
if (parent[x] != x)
parent[x] = find(parent[x]);
return parent[x];
}
// Merge two sets using union by rank
void unite(int x, int y) {
int rootX = find(x);
int rootY = find(y);
if (rootX == rootY)
return;
if (rnk[rootX] < rnk[rootY])
parent[rootX] = rootY;
else if (rnk[rootX] > rnk[rootY])
parent[rootY] = rootX;
else {
parent[rootY] = rootX;
rnk[rootX]++;
}
}
// Check whether two nodes belong to the same set
bool connected(int x, int y) {
return find(x) == find(y);s
}
int main() {
makeSet(6);
int edges[][2] = {
{0, 1}, {1, 2}, {3, 4}
};
for (auto& e : edges)
unite(e[0], e[1]);
int q[][2] = {
{0, 2}, {0, 4}, {3, 4}, {2, 5}
};
// Check network connectivity
for (auto& p : q) {
cout << "Nodes " << p[0] << " and " << p[1]
<< (connected(p[0], p[1])
? " are in the SAME group"
: " are in DIFFERENT groups")
<< endl;
}
return 0;
}