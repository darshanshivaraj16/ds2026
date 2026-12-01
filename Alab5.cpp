#include <iostream>
#include <vector>
using namespace std;
struct Bucket { int ld; vector<int> v; Bucket(int d): ld(d) {} };
int gd = 1; const size_t CAP = 2; // global depth, bucket capacity
vector<Bucket*> dir; // directory
int idx(int key) { return key & ((1 << gd) - 1); } // last gd bits
void insert(int key) {
Bucket* b = dir[idx(key)];
if (b->v.size() < CAP) { b->v.push_back(key); return; }
if (b->ld == gd) { // directory expansion
int sz = dir.size();
for (int j = 0; j < sz; j++) dir.push_back(dir[j]);
gd++;
}
Bucket* nb = new Bucket(++b->ld); // bucket split
int bit = 1 << (b->ld - 1);
vector<int> old = b->v; b->v.clear();
for (size_t j = 0; j < dir.size(); j++)
if (dir[j] == b && (j & bit)) dir[j] = nb;
for (int x : old) (x & bit ? nb : b)->v.push_back(x);
insert(key); // retry the insertion
}
void show() {
cout << "Global depth = " << gd << endl;
for (size_t i = 0; i < dir.size(); i++) {
for (int b = gd-1; b >= 0; b--) cout << ((i >> b) & 1);
cout << " -> (ld=" << dir[i]->ld << ") {";
for (int x : dir[i]->v) cout << " " << x;
cout << " }" << endl;
}
}
int main() {
dir = {new Bucket(1), new Bucket(1)};
for (int k : {16, 4, 6, 22, 24, 10, 31, 7, 9, 20, 26}) insert(k);
show();
}