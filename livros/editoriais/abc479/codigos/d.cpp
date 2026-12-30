#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    const long long INF = 4e18;
    // INF marca os movimentos que não existem: esquerda a partir de 1 e
    // direita a partir de n.
    vector<long long> l(n + 2, INF), r(n + 2, INF);
    for (int i = 2; i <= n; i++) cin >> l[i];
    for (int i = 1; i <= n - 1; i++) cin >> r[i];

    // menor_r[i]: menor R entre as casas 1..i.
    // menor_l[i]: menor L entre as casas i..n.
    vector<long long> menor_r(n + 2, INF), menor_l(n + 2, INF);
    for (int i = 1; i <= n; i++) menor_r[i] = min(menor_r[i - 1], r[i]);
    for (int i = n; i >= 1; i--) menor_l[i] = min(menor_l[i + 1], l[i]);

    while (q--) {
        int s, t;
        cin >> s >> t;
        long long resposta;
        if (s < t) {
            resposta = r[s];  // direto
            if (s > 1)        // recua até a casa de menor R e avança
                resposta = min(resposta, l[s] + menor_r[s - 1]);
        } else {
            resposta = l[s];
            if (s < n)
                resposta = min(resposta, r[s] + menor_l[s + 1]);
        }
        cout << resposta << '\n';
    }
}
