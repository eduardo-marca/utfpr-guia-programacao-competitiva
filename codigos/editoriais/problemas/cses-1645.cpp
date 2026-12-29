#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n + 1, 0);  // x[0] = 0 é menor que todos
    for (int i = 1; i <= n; i++) cin >> x[i];

    vector<int> pilha = {0};  // posições; os valores crescem até o topo
    for (int i = 1; i <= n; i++) {
        // Quem não é menor que x[i] nunca mais será resposta.
        while (x[pilha.back()] >= x[i]) pilha.pop_back();
        cout << pilha.back() << ' ';
        pilha.push_back(i);
    }
    cout << '\n';
}
