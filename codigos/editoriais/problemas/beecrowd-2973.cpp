#include <bits/stdc++.h>
using namespace std;

int n, c, t;
vector<int> sacos;

// Diz se a equipe come tudo em até x segundos.
bool da_tempo(long long x) {
    long long limite = x * t;  // quanto cada competidor come em x segundos
    int usados = 1;
    long long atual = 0;       // pipocas do competidor atual
    for (int p : sacos) {
        if (p > limite) return false;  // ninguém dá conta deste saco
        if (atual + p > limite) {      // não cabe: passa para o próximo
            usados++;
            atual = 0;
        }
        atual += p;
    }
    return usados <= c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> c >> t;
    sacos.resize(n);
    long long total = 0;
    for (int& p : sacos) {
        cin >> p;
        total += p;
    }
    // Com total segundos, um competidor sozinho come tudo.
    long long lo = 1, hi = total;
    while (lo < hi) {
        long long meio = (lo + hi) / 2;
        if (da_tempo(meio)) hi = meio;  // serve: tenta um tempo menor
        else lo = meio + 1;             // não serve: precisa de mais tempo
    }
    cout << lo << '\n';
}
