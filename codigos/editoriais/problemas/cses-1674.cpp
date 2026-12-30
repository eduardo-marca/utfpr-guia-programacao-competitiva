#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> chefe(n + 1, 0), diretos(n + 1, 0);
    for (int v = 2; v <= n; v++) {
        cin >> chefe[v];
        diretos[chefe[v]]++;
    }

    // Processa um funcionário só depois de todos os subordinados dele.
    vector<int> total(n + 1, 0);
    vector<int> prontos;
    for (int v = 1; v <= n; v++)
        if (diretos[v] == 0) prontos.push_back(v);
    for (int i = 0; i < (int)prontos.size(); i++) {
        int v = prontos[i], c = chefe[v];
        if (c == 0) break;  // o diretor é o último
        total[c] += total[v] + 1;
        if (--diretos[c] == 0) prontos.push_back(c);
    }
    for (int v = 1; v <= n; v++) cout << total[v] << ' ';
    cout << '\n';
}
