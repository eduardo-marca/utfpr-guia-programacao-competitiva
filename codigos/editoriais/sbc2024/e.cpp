#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// SBC 2024 E (Estojo de Joias): o canto com o menor valor diz quantas
// rotações faltam. O(n^2) para ler.
int main() {
    int n;
    cin >> n;
    vector<vi> a(n, vi(n));
    for (auto& linha : a)
        for (int& x : linha) cin >> x;
    int f = n - 1;                     // cantos, na ordem das rotações
    vi cantos = {a[0][0], a[0][f], a[f][f], a[f][0]};
    cout << min_element(all(cantos)) - cantos.begin() << '\n';
}
