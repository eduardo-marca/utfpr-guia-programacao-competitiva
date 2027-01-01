#include <bits/stdc++.h>
using namespace std;

long long p;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (; e > 0; e /= 2) {
        if (e % 2 == 1) r = (__int128)r * b % p;
        b = (__int128)b * b % p;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> p;
    vector<long long> primos;  // fatores primos distintos de p - 1
    vector<long long> divisores = {1};
    long long resto = p - 1;
    for (long long q = 2; q * q <= resto || resto > 1; q++) {
        if (q * q > resto) q = resto;  // o que sobrou é primo
        if (resto % q != 0) continue;
        primos.push_back(q);
        int antes = divisores.size();
        long long mult = 1;
        while (resto % q == 0) {
            resto /= q;
            mult *= q;
            for (int i = 0; i < antes; i++) {
                divisores.push_back(divisores[i] * mult);
            }
        }
    }
    sort(divisores.begin(), divisores.end());
    auto posicao = [&](long long d) {
        return lower_bound(divisores.begin(), divisores.end(), d) -
               divisores.begin();
    };

    vector<long long> quantos(divisores.size());  // por ordem
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        long long ordem = p - 1;
        for (long long q : primos) {
            // Tira fatores q enquanto a potência continuar sendo 1.
            while (ordem % q == 0 && potencia(a, ordem / q) == 1) ordem /= q;
        }
        quantos[posicao(ordem)]++;
    }

    // soma[d] = quantos elementos têm ordem que divide d.
    vector<long long> soma = quantos;
    for (long long q : primos) {
        for (size_t i = 0; i < divisores.size(); i++) {
            long long d = divisores[i];
            if (d % q == 0) soma[i] += soma[posicao(d / q)];
        }
    }
    long long resposta = 0;
    for (size_t i = 0; i < divisores.size(); i++) {
        resposta += quantos[i] * soma[i];
    }
    cout << resposta << '\n';
}
