#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> codigo(n - 2), grau(n + 1, 1);
    for (int& x : codigo) {
        cin >> x;
        grau[x]++;  // cada aparição é um vizinho removido
    }
    priority_queue<int, vector<int>, greater<int>> folhas;
    for (int v = 1; v <= n; v++) {
        if (grau[v] == 1) folhas.push(v);
    }
    for (int x : codigo) {
        int folha = folhas.top();  // a menor folha foi removida aqui
        folhas.pop();
        cout << folha << ' ' << x << '\n';
        if (--grau[x] == 1) folhas.push(x);
    }
    int a = folhas.top();  // sobram dois vértices
    folhas.pop();
    cout << a << ' ' << folhas.top() << '\n';
}
