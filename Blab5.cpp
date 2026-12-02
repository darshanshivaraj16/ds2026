#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int BUCKET_SIZE = 2;
struct Bucket {
int localDepth;
vector<int> keys;
Bucket(int depth) {
localDepth = depth;
}
};
int globalDepth = 1;
vector<Bucket*> dir;

int getIndex(int key) {
return key & ((1 << globalDepth) - 1);
}

void doubleDirectory() {
int oldSize = dir.size();
for (int i = 0; i < oldSize; i++)
dir.push_back(dir[i]);
globalDepth++;
}

void splitBucket(int index) {
Bucket* oldBucket = dir[index];
int oldDepth = oldBucket->localDepth;

if (oldDepth == globalDepth)
doubleDirectory();
Bucket* newBucket = new Bucket(oldDepth + 1);
oldBucket->localDepth++;
int bit = 1 << oldDepth;

for (int i = 0; i < (int)dir.size(); i++) {
if (dir[i] == oldBucket && (i & bit))
dir[i] = newBucket;
}

vector<int> oldKeys = oldBucket->keys;
oldBucket->keys.clear();
for (int key : oldKeys) {
int newIndex = getIndex(key);
dir[newIndex]->keys.push_back(key);
}
}

void insert(int key) {
int index = getIndex(key);
Bucket* b = dir[index];
if ((int)b->keys.size() < BUCKET_SIZE) {
b->keys.push_back(key);
return;
}

splitBucket(index);
insert(key);
}

void show() {
cout << "Global depth = " << globalDepth << endl;
for (int i = 0; i < (int)dir.size(); i++) {
cout << i << " -> (ld="
<< dir[i]->localDepth << ") { ";
for (int key : dir[i]->keys)
cout << key << " ";
cout << "}" << endl;
}
}
int main() {
dir = {new Bucket(1), new Bucket(1)};
for (int k = 1; k <= 20; k++)
insert(k * 3);
show();
vector<Bucket*> seen; 
for (Bucket* b : dir) {
bool f = false;
for (Bucket* s : seen) {
if (s == b)
f = true;
}
if (!f)
seen.push_back(b);
}
cout << "Distinct buckets: " << seen.size() << endl;
return 0;
}
