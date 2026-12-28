#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long k;
    cin >> n >> m >> k;

    vector<long long> comido(n, 0);  // calorias comidas no dia (0 se pulou)
    long long soma = 0;              // comido nos últimos m dias
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        if (i >= m) soma -= comido[i - m];  // este dia saiu da janela
        if (soma + a <= k) {
            comido[i] = a;
            soma += a;
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
}
