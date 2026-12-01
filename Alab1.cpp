#include <iostream>
#include <string>
using namespace std;
struct Task { int pr; string name; };
Task h[100]; int n = 0; // heap array and size
void insertTask(int p, string s) {
int i = n++; h[i] = {p, s};
while (i > 0 && h[(i-1)/2].pr < h[i].pr) { // sift up
swap(h[i], h[(i-1)/2]); i = (i-1)/2;
}
}
Task extractMax() {
Task top = h[0]; h[0] = h[--n]; int i = 0;
while (true) { // sift down
int l = 2*i+1, r = l+1, m = i;
if (l < n && h[l].pr > h[m].pr) m = l;
if (r < n && h[r].pr > h[m].pr) m = r;
if (m == i) break;
swap(h[i], h[m]); i = m;
}
return top;
}
int main() {
insertTask(3, "Backup"); insertTask(9, "Fix server");
insertTask(5, "Send report"); insertTask(7, "Deploy");
cout << "Highest priority task: " << h[0].name << " (" << h[0].pr << ")" << endl;
while (n > 0) {
Task t = extractMax();
cout << "Executing: " << t.name << " (priority " << t.pr << ")" << endl;
}
}