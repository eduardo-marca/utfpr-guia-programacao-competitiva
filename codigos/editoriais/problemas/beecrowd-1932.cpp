#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    while (cin >> n >> c) {  // vários casos, até o fim da entrada
        int livre = 0;          // melhor saldo sem ter a ação
        int comprado = -1e9;    // melhor saldo tendo a ação
        while (n--) {
            int p;
            cin >> p;
            int vender = comprado + p;
            int comprar = livre - p - c;
            livre = max(livre, vender);
            comprado = max(comprado, comprar);
        }
        cout << livre << '\n';
    }
}
