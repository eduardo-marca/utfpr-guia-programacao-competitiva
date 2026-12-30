#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    // O bloco final tem exatamente k posições: o total de 1s.
    int k = count(s.begin(), s.end(), '1');

    // Janela deslizante de tamanho k: conta os 0s dentro dela.
    int zeros = 0, melhor = n;
    for (int i = 0; i < n; i++) {
        if (s[i] == '0') zeros++;                // i entra na janela
        if (i >= k && s[i - k] == '0') zeros--;  // i - k sai da janela
        if (i >= k - 1) melhor = min(melhor, zeros);
    }

    cout << melhor << '\n';
}
