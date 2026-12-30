#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> w(n);
    for (auto& v : w) cin >> v;

    // melhor[s]: para levar o conjunto s, o menor par
    // (viagens, peso na última viagem).
    vector<pair<int, long long>> melhor(1 << n, {n + 1, 0});
    melhor[0] = {1, 0};  // a primeira viagem está aberta e vazia
    for (int s = 1; s < (1 << n); s++)
        for (int i = 0; i < n; i++) {
            if (!(s >> i & 1)) continue;
            // i é a última pessoa a entrar
            auto [viagens, peso] = melhor[s ^ (1 << i)];
            if (peso + w[i] <= x) peso += w[i];
            else {
                viagens++;
                peso = w[i];
            }
            melhor[s] = min(melhor[s], {viagens, peso});
        }
    cout << melhor[(1 << n) - 1].first << '\n';
}
