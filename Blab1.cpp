#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;
int main() {
priority_queue<int> maxH; // top = maximum
priority_queue<int, vector<int>, greater<int>> minH; // top = minimum
for (int p : {101, 98, 105, 92, 110, 95}) {
maxH.push(p); minH.push(p);
cout << "Price " << p << " -> Min: " << minH.top() << " Max: " << maxH.top() << endl;
}
}
