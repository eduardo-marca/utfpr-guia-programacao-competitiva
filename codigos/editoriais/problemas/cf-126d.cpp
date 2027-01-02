#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> f = {1, 1, 2};  // f[1] = 1, f[2] = 2, f[3] = 3, ...
    while (f.back() <= 1000000000000000000LL) {
        f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    }

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        // Índices da representação de Zeckendorf, do menor para o maior.
        vector<int> p;
        for (int i = (int)f.size() - 1; i >= 1; i--) {
            if (f[i] <= n) {
                n -= f[i];
                p.push_back(i);
            }
        }
        reverse(p.begin(), p.end());

        long long inteiro = 1;              // a última parcela fica como está
        long long aberto = (p[0] - 1) / 2;  // a última parcela foi aberta
        for (size_t i = 1; i < p.size(); i++) {
            int d = p[i] - p[i - 1];
            long long novo = inteiro + aberto;
            aberto = inteiro * ((d - 1) / 2) + aberto * (d / 2);
            inteiro = novo;
        }
        cout << inteiro + aberto << '\n';
    }
}
