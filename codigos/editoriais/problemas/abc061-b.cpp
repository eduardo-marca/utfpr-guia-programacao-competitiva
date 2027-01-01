#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> grau(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        grau[a]++;  // a estrada conta para as duas pontas
        grau[b]++;
    }
    for (int v = 1; v <= n; v++) cout << grau[v] << '\n';
}
