#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

ull mult(ull a, ull b, ull m) { return (__uint128_t)a * b % m; }

ull potencia(ull a, ull e, ull m) {
    ull r = 1;
    a %= m;
    for (; e > 0; e /= 2) {
        if (e % 2 == 1) r = mult(r, a, m);
        a = mult(a, a, m);
    }
    return r;
}

// Miller-Rabin: estas 12 bases bastam para qualquer n < 2^64.
bool eh_primo(ull n) {
    if (n < 2) return false;
    const int bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (ull p : bases)
        if (n % p == 0) return n == p;
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) d /= 2, s++;  // n - 1 = d * 2^s
    for (ull a : bases) {
        ull x = potencia(a, d, n);
        bool passou = x == 1 || x == n - 1;
        for (int i = 1; i < s && !passou; i++) {
            x = mult(x, x, n);
            passou = x == n - 1;
        }
        if (!passou) return false;
    }
    return true;
}

// Rho de Pollard: um divisor de n diferente de 1 e de n.
// n precisa ser composto.
ull divisor(ull n) {
    if (n % 2 == 0) return 2;
    for (ull c = 1;; c++) {  // se um c falha, tenta o próximo
        auto f = [&](ull x) { return (mult(x, x, n) + c) % n; };
        ull lento = 2, rapido = 2, prod = 1;
        bool fim = false;
        while (!fim) {
            // Junta até 128 diferenças em um produto só.
            for (int k = 0; k < 128 && !fim; k++) {
                lento = f(lento);
                rapido = f(f(rapido));
                ull dif = lento > rapido ? lento - rapido : rapido - lento;
                ull novo = mult(prod, dif, n);
                if (novo == 0) fim = true;  // não estraga o produto
                else prod = novo;
            }
            ull d = gcd(prod, n);
            if (d > 1) return d;
        }
    }
}

void fatorar(ull n, vector<ull>& fatores) {
    if (n == 1) return;
    if (eh_primo(n)) {
        fatores.push_back(n);
        return;
    }
    ull d = divisor(n);
    fatorar(d, fatores);
    fatorar(n / d, fatores);
}

int main() {
    int q;
    cin >> q;
    while (q--) {
        ull p;
        cin >> p;
        vector<ull> primos;  // primos que dividem p - 1, sem repetição
        fatorar(p - 1, primos);
        sort(primos.begin(), primos.end());
        primos.erase(unique(primos.begin(), primos.end()), primos.end());

        ull g = 1;
        while (true) {
            bool raiz = true;
            for (ull f : primos)
                if (potencia(g, (p - 1) / f, p) == 1) raiz = false;
            if (raiz) break;
            g++;
        }
        cout << g << '\n';
    }
}
