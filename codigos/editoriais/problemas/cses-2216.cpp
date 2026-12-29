#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> pos(n + 1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pos[x] = i;
    }
    int rodadas = 1;
    for (int v = 2; v <= n; v++)
        if (pos[v] < pos[v - 1]) rodadas++;  // v ficou para trás
    cout << rodadas << '\n';
}
