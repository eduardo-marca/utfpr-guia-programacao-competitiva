#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), grau(n);  // grau[v]: quantos ainda querem v
    for (auto& x : a) {
        cin >> x;
        x--;
        grau[x]++;
    }

    // Remove, em cascata, quem trouxe um presente que ninguém quer.
    // O que sobra são exatamente os ciclos.
    queue<int> fila;
    for (int v = 0; v < n; v++)
        if (grau[v] == 0) fila.push(v);

    int sobram = n;
    while (!fila.empty()) {
        int v = fila.front();
        fila.pop();
        sobram--;
        if (--grau[a[v]] == 0) fila.push(a[v]);
    }
    cout << sobram << '\n';
}
