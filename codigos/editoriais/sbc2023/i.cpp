#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// SBC 2023 I (Investigando Zeros e Uns): subvetores com quantidade
// ímpar de uns, pela paridade dos prefixos. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll qtd[2] = {1, 0}, resp = 0;      // o prefixo vazio é par
    int par = 0;
    for (int i = 0; i < n; i++) {
        int b;
        cin >> b;
        par ^= b;
        resp += qtd[!par];             // começos com a outra paridade
        qtd[par]++;
    }
    cout << resp << '\n';
}
