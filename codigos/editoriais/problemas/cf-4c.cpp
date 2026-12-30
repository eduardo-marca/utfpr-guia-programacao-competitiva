#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<string, int> vezes;  // quantas vezes cada nome já foi pedido
    while (n--) {
        string nome;
        cin >> nome;
        int k = vezes[nome]++;
        if (k == 0) cout << "OK\n";
        else cout << nome << k << '\n';
    }
}
