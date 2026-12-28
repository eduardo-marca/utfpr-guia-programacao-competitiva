#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Os três maiores valores vistos até agora; no topo, o menor deles.
    priority_queue<int, vector<int>, greater<int>> maiores;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        maiores.push(a);
        if (maiores.size() > 3) maiores.pop();  // sai o menor dos quatro
        if (maiores.size() == 3) cout << maiores.top() << '\n';
    }
}
