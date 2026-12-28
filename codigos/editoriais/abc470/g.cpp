#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    // prox[i]: próxima posição com o mesmo valor de a[i] (n se não há)
    vector<int> prox(n), ultima(n + 1, n);
    for (int i = n - 1; i >= 0; i--) {
        prox[i] = ultima[a[i]];
        ultima[a[i]] = i;
    }

    // Para o l atual, g(r) = mex(a[l..r]). O mapa guarda os blocos em que
    // g é constante: início -> valor. Cada bloco vai até o início do
    // próximo; a chave n marca o fim.
    map<int, int> bloco;
    long long soma = 0;  // soma de g(r) para r = l..n-1
    vector<bool> visto(n + 2, false);
    for (int r = 0, mex = 0; r < n; r++) {
        visto[a[r]] = true;
        while (visto[mex]) mex++;
        bloco[r] = mex;
        soma += mex;
    }
    bloco[n] = n + 1;

    // Garante que um bloco comece em p e devolve esse bloco.
    auto corta = [&](int p) {
        auto it = bloco.lower_bound(p);
        if (it->first == p) return it;
        return bloco.emplace_hint(it, p, prev(it)->second);
    };

    long long total = 0;
    for (int l = 0; l < n; l++) {
        total += soma;

        // r = l deixa de existir quando o início passa a ser l + 1.
        corta(l + 1);
        soma -= bloco.begin()->second;
        bloco.erase(bloco.begin());

        // Sem a[l], para r < prox[l], todo mex maior que a[l] vira a[l].
        // Como g não diminui, esses r formam um trecho que acaba em
        // prox[l] - 1: apaga os blocos dele, da direita para a esquerda.
        auto it = corta(prox[l]);
        int inicio = prox[l];
        while (it != bloco.begin() && prev(it)->second > a[l]) {
            --it;
            soma -= (long long)(inicio - it->first) * (it->second - a[l]);
            inicio = it->first;
            it = bloco.erase(it);
        }
        if (inicio < prox[l]) bloco.emplace_hint(it, inicio, a[l]);
    }
    cout << total << '\n';
}
