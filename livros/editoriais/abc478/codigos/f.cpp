#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 998244353;
    int n;
    cin >> n;
    vector<int> q(n + 1);
    for (int i = 1; i <= n; i++) cin >> q[i];

    long long resposta = 1;
    vector<int> pilha = {1};  // posições; valores em ordem decrescente
    for (int j = 2; j <= n; j++) {
        while (!pilha.empty() && q[pilha.back()] < q[j]) pilha.pop_back();
        // Posição do maior anterior ou, se não há, a da raiz.
        int m = pilha.empty() ? 1 : pilha.back();
        resposta = resposta * (j - m) % MOD;  // o pai está em m..j-1
        pilha.push_back(j);
    }
    cout << resposta << '\n';
}
