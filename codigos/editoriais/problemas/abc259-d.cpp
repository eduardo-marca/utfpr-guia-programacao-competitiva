#include <bits/stdc++.h>
using namespace std;

long long quadrado(long long a) { return a * a; }

int main() {
    int n;
    long long sx, sy, tx, ty;
    cin >> n >> sx >> sy >> tx >> ty;
    vector<long long> x(n), y(n), r(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> r[i];

    auto contem = [&](int i, long long px, long long py) {
        return quadrado(x[i] - px) + quadrado(y[i] - py) == quadrado(r[i]);
    };
    auto tocam = [&](int i, int j) {
        long long d = quadrado(x[i] - x[j]) + quadrado(y[i] - y[j]);
        return quadrado(r[i] - r[j]) <= d && d <= quadrado(r[i] + r[j]);
    };

    vector<bool> visto(n);
    queue<int> fila;
    for (int i = 0; i < n; i++) {
        if (contem(i, sx, sy)) {
            visto[i] = true;
            fila.push(i);
        }
    }
    bool chega = false;
    while (!fila.empty()) {
        int i = fila.front();
        fila.pop();
        if (contem(i, tx, ty)) chega = true;
        for (int j = 0; j < n; j++) {
            if (!visto[j] && tocam(i, j)) {
                visto[j] = true;
                fila.push(j);
            }
        }
    }
    cout << (chega ? "Yes" : "No") << '\n';
}
