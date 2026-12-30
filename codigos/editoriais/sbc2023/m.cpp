#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// SBC 2023 M (Malha Aérea): compara cada voo direto com as rotas de uma
// escala. O(n^3).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> c(n, vi(n));
    for (auto& linha : c)
        for (int& x : linha) cin >> x;
    int sobra = 0;
    bool coerente = true;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int escala = INT_MAX;
            for (int k = 0; k < n; k++)
                if (k != i && k != j) escala = min(escala, c[i][k] + c[k][j]);
            if (escala < c[i][j]) coerente = false;
            sobra += escala == c[i][j];
        }
    cout << (coerente ? sobra : -1) << '\n';
}
