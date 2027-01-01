#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    queue<pair<long long, long long>> fila;  // (número, quantidade)
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            long long x, c;
            cin >> x >> c;
            fila.push({x, c});
        } else {
            long long c, soma = 0;
            cin >> c;
            while (c > 0) {
                auto& [x, quantas] = fila.front();
                long long tira = min(c, quantas);
                soma += tira * x;
                c -= tira;
                quantas -= tira;
                if (quantas == 0) fila.pop();  // o grupo acabou
            }
            cout << soma << '\n';
        }
    }
}
