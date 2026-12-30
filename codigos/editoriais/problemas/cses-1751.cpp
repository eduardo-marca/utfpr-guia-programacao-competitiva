#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> t(n + 1), chegam(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        cin >> t[v];
        chegam[t[v]]++;
    }

    // Retira, um a um, os planetas aonde ninguém mais chega.
    // Os que sobram formam os ciclos.
    vector<int> fora;
    for (int v = 1; v <= n; v++)
        if (chegam[v] == 0) fora.push_back(v);
    for (int i = 0; i < (int)fora.size(); i++) {
        int u = t[fora[i]];
        if (--chegam[u] == 0) fora.push_back(u);
    }

    vector<int> passos(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (chegam[v] == 0 || passos[v] != 0) continue;
        int tamanho = 1;  // dá a volta no ciclo para medir o tamanho
        for (int u = t[v]; u != v; u = t[u]) tamanho++;
        passos[v] = tamanho;
        for (int u = t[v]; u != v; u = t[u]) passos[u] = tamanho;
    }
    // Do último retirado ao primeiro: o destino já está calculado.
    for (int i = (int)fora.size() - 1; i >= 0; i--)
        passos[fora[i]] = passos[t[fora[i]]] + 1;

    for (int v = 1; v <= n; v++) cout << passos[v] << ' ';
    cout << '\n';
}
