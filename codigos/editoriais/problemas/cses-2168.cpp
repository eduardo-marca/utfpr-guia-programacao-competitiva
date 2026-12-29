#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 3>> r(n);  // {início, -fim, índice}
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        r[i] = {x, -y, i};
    }
    sort(r.begin(), r.end());  // início crescente; no empate, maior fim

    vector<int> contem(n, 0), contido(n, 0);
    int maior = 0;  // maior fim entre os anteriores
    for (int i = 0; i < n; i++) {
        int fim = -r[i][1];
        if (maior >= fim) contido[r[i][2]] = 1;
        maior = max(maior, fim);
    }
    int menor = INT_MAX;  // menor fim entre os seguintes
    for (int i = n - 1; i >= 0; i--) {
        int fim = -r[i][1];
        if (menor <= fim) contem[r[i][2]] = 1;
        menor = min(menor, fim);
    }
    for (int v : contem) cout << v << ' ';
    cout << '\n';
    for (int v : contido) cout << v << ' ';
    cout << '\n';
}
