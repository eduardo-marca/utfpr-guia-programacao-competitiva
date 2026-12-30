#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    set<pair<int, int>> duplas;  // o set descarta as repetidas
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        // Menor número primeiro: (3, 2) e (2, 3) são a mesma dupla.
        duplas.insert({min(a, b), max(a, b)});
    }
    cout << duplas.size() << '\n';
}
