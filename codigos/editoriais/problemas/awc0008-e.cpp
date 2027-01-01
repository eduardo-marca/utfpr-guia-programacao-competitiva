#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> bit(n + 1, 0);  // árvore de Fenwick dos volumes já vistos
    long long trocas = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        int menoresOuIguais = 0;
        for (int p = a; p > 0; p -= p & -p) menoresOuIguais += bit[p];
        trocas += i - menoresOuIguais;  // maiores que a, à esquerda
        for (int p = a; p <= n; p += p & -p) bit[p]++;
    }
    cout << trocas << '\n';
}
