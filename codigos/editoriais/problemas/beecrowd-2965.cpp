#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> pai(n + 1, 0), filhos(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        cin >> pai[i];
        filhos[pai[i]]++;
    }

    // Ordem em que todo filho vem antes do pai
    vector<int> ordem, falta = filhos;
    for (int i = 1; i <= n; i++)
        if (falta[i] == 0) ordem.push_back(i);
    for (int i = 0; i < (int)ordem.size(); i++) {
        int p = pai[ordem[i]];
        if (p != 0 && --falta[p] == 0) ordem.push_back(p);
    }

    vector<int> desce(n + 1, 0);  // maior caminho já visto nos filhos
    vector<int> caminhos;
    for (int u : ordem) {
        int aqui = desce[u] + 1;  // caminho que chega a u, contando u
        int p = pai[u];
        if (p == 0) {
            caminhos.push_back(aqui);
        } else if (aqui > desce[p]) {
            if (desce[p] > 0) caminhos.push_back(desce[p]);
            desce[p] = aqui;  // o maior continua subindo
        } else {
            caminhos.push_back(aqui);  // os outros param aqui
        }
    }
    sort(caminhos.rbegin(), caminhos.rend());
    int presos = 0;
    for (int i = 0; i < min<int>(k, caminhos.size()); i++)
        presos += caminhos[i];
    cout << presos << '\n';
}
