#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> l(n), r(n);
    // antes_l[t], antes_r[t]: quantos L (ou R) são menores ou iguais a t
    vector<int> antes_l(2 * n + 1, 0), antes_r(2 * n + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> l[i] >> r[i];
        antes_l[l[i]]++;
        antes_r[r[i]]++;
    }
    for (int t = 1; t <= 2 * n; t++) {
        antes_l[t] += antes_l[t - 1];
        antes_r[t] += antes_r[t - 1];
    }

    // A ovelha i pode ser a k-ésima para todo k em [menor, maior].
    vector<int> dif(n + 2, 0);
    for (int i = 0; i < n; i++) {
        int menor = antes_r[l[i]] + 1;  // só quem já terminou vem antes
        int maior = antes_l[r[i]];      // todos os que já começaram, com ela
        dif[menor]++;
        dif[maior + 1]--;
    }
    int resposta = 0;
    for (int k = 1; k <= n; k++) {
        resposta += dif[k];
        cout << resposta << '\n';
    }
}
