#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<long long> pre, ant, dp;  // ant: camada anterior

// Calcula dp[l..r] sabendo que o melhor corte está em [de, ate]
void resolve(int l, int r, int de, int ate) {
    if (l > r) return;
    int i = (l + r) / 2, corte = de;
    dp[i] = LLONG_MAX;
    for (int j = de; j <= min(i - 1, ate); j++) {
        long long soma = pre[i] - pre[j];
        long long custo = ant[j] + soma * soma;
        if (custo < dp[i]) {
            dp[i] = custo;
            corte = j;
        }
    }
    resolve(l, i - 1, de, corte);
    resolve(i + 1, r, corte, ate);
}

int main() {
    cin >> n >> k;
    pre.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> pre[i];
        pre[i] += pre[i - 1];
    }
    ant.assign(n + 1, 0);
    dp.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) ant[i] = pre[i] * pre[i];  // 1 parte
    for (int c = 2; c <= k; c++) {
        resolve(c, n, c - 1, n - 1);  // c partes: pelo menos c elementos
        swap(ant, dp);
    }
    cout << ant[n] << '\n';
}
