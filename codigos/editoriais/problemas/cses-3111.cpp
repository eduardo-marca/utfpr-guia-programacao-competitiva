#include <bits/stdc++.h>
using namespace std;

vector<int> pai, tam;

int raiz(int v) {
    while (pai[v] != v) v = pai[v] = pai[pai[v]];
    return v;
}

void une(int a, int b) {
    a = raiz(a), b = raiz(b);
    if (a == b) return;
    if (tam[a] < tam[b]) swap(a, b);
    pai[b] = a;  // o menor passa a apontar para o maior
    tam[a] += tam[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);
    tam.assign(n + 1, 1);
    vector<array<int, 3>> ligacoes(n - 1);  // velocidade, a, b
    for (auto& [x, a, b] : ligacoes) cin >> a >> b >> x;
    sort(ligacoes.rbegin(), ligacoes.rend());  // da mais rápida à mais lenta

    long long soma = 0;
    for (auto& [x, a, b] : ligacoes) {
        // x é a mais lenta entre os dois grupos que ela junta.
        long long pares = (long long)tam[raiz(a)] * tam[raiz(b)];
        soma += x * pares;
        une(a, b);
    }
    cout << soma << '\n';
}
