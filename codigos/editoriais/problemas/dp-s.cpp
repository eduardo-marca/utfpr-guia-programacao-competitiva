#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;
    string k;
    int d;
    cin >> k >> d;

    // livre[r]: prefixos já menores que o de K, com soma dos dígitos r mod d
    vector<long long> livre(d, 0);
    int preso = 0;  // soma dos dígitos do prefixo igual ao de K, mod d
    for (char c : k) {
        int limite = c - '0';
        vector<long long> novo(d, 0);
        for (int r = 0; r < d; r++)
            for (int x = 0; x <= 9; x++)
                novo[(r + x) % d] += livre[r];
        for (int x = 0; x < limite; x++) novo[(preso + x) % d]++;
        for (long long& v : novo) v %= MOD;
        livre = novo;
        preso = (preso + limite) % d;
    }
    long long total = livre[0] + (preso == 0);  // inclui o próprio K
    cout << (total - 1 + MOD) % MOD << '\n';   // tira o zero
}
