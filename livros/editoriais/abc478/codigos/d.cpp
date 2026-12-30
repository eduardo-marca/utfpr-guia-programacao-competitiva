#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<pair<int, int>>> intervalos(q + 1);  // separados por x
    for (int i = 0; i < q; i++) {
        int l, r, x;
        cin >> l >> r >> x;
        intervalos[x].push_back({l, r});
    }

    vector<int> dif(n + 2, 0);  // vetor de diferenças da resposta
    for (auto& lista : intervalos) {
        sort(lista.begin(), lista.end());
        int fim = 0;  // última posição que já recebeu este x
        for (auto [l, r] : lista) {
            l = max(l, fim + 1);  // só a parte nova do intervalo
            if (l > r) continue;
            dif[l]++;
            dif[r + 1]--;
            fim = r;
        }
    }

    int soma = 0;
    for (int i = 1; i <= n; i++) {
        soma += dif[i];
        cout << soma << (i < n ? ' ' : '\n');
    }
}
