#include <bits/stdc++.h>
using namespace std;

const int BITS = 30;  // 10^9 < 2^30

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int n;
    cin >> n;
    // Trie binária: filho[v][b] é o nó aonde se chega de v com o bit b.
    vector<array<int, 2>> filho(1);
    filho.reserve((size_t)BITS * n + BITS + 1);
    auto insere = [&](int x) {
        int v = 0;
        for (int j = BITS - 1; j >= 0; j--) {
            int b = x >> j & 1;
            if (filho[v][b] == 0) {
                filho[v][b] = filho.size();
                filho.push_back({});
            }
            v = filho[v][b];
        }
    };
    // Maior x ^ y com y já inserido.
    auto melhor = [&](int x) {
        int v = 0, r = 0;
        for (int j = BITS - 1; j >= 0; j--) {
            int b = x >> j & 1;
            if (filho[v][!b] != 0) {  // dá para ter um bit diferente
                r |= 1 << j;
                v = filho[v][!b];
            } else {
                v = filho[v][b];
            }
        }
        return r;
    };

    insere(0);  // prefixo vazio
    int prefixo = 0, resposta = 0;
    while (n--) {
        int x;
        cin >> x;
        prefixo ^= x;
        resposta = max(resposta, melhor(prefixo));
        insere(prefixo);
    }
    cout << resposta << '\n';
}
