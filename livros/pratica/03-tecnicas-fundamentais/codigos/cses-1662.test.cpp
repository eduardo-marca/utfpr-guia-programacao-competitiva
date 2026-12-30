// Compara com a força bruta O(n^2) e mostra o erro do resto negativo.
#include "scripts/teste_solucao.hpp"
#include "cses-1662.cpp"
#undef main

ll bruta(const vll& a) {
    int n = sz(a);
    ll cnt = 0;
    for (int l = 0; l < n; l++) {
        ll s = 0;
        for (int r = l; r < n; r++) s += a[r], cnt += (s % n == 0);
    }
    return cnt;
}

// a versão errada: usa s % n direto como índice de um map
ll errada(const vll& a) {
    int n = sz(a);
    map<ll, ll> q;
    q[0] = 1;
    ll s = 0, total = 0;
    for (ll x : a) s += x, total += q[s % n]++;
    return total;
}

int main() {
    // exemplo do texto: a = [2, -2, 5, -1], prefixos 0 2 0 5 4,
    // restos módulo 4: 0 2 0 1 0
    assert(roda("4\n2 -2 5 -1\n") == "3\n");
    assert(bruta({2, -2, 5, -1}) == 3);
    // contraexemplo do texto: a = [-1, 3, 1] (n = 3): -1 % 3 == -1 e
    // 2 % 3 == 2 são o mesmo resto, mas a versão errada não os junta
    assert(bruta({-1, 3, 1}) == 2 && errada({-1, 3, 1}) == 1);
    mt19937 rng(1662);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1;
        vll a(n);
        string in = to_string(n) + "\n";
        for (ll& x : a) {
            x = (ll)(rng() % 2000000001) - 1000000000;
            if (t % 2) x = (ll)(rng() % 11) - 5;
            in += to_string(x) + " ";
        }
        assert(roda(in + "\n") == to_string(bruta(a)) + "\n");
    }
}
