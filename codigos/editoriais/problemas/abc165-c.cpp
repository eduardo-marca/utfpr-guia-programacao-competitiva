#include <bits/stdc++.h>
using namespace std;

int n, m, q;
int a[50], b[50], c[50], d[50];
int v[11];  // v[1..n]: a sequência em construção
int melhor = 0;

void monta(int i) {  // escolhe v[i]
    if (i > n) {
        int pontos = 0;
        for (int j = 0; j < q; j++) {
            if (v[b[j]] - v[a[j]] == c[j]) pontos += d[j];
        }
        melhor = max(melhor, pontos);
        return;
    }
    for (v[i] = max(1, v[i - 1]); v[i] <= m; v[i]++) monta(i + 1);
}

int main() {
    cin >> n >> m >> q;
    for (int j = 0; j < q; j++) cin >> a[j] >> b[j] >> c[j] >> d[j];
    monta(1);  // v[0] = 0
    cout << melhor << '\n';
}
