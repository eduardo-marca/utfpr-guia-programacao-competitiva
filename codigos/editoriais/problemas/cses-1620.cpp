#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long t;
    cin >> n >> t;
    vector<long long> k(n);
    for (long long& x : k) cin >> x;

    // Dá para fazer t produtos em até "tempo" segundos?
    auto da = [&](long long tempo) {
        long long feitos = 0;
        for (long long x : k) {
            feitos += tempo / x;
            if (feitos >= t) return true;  // para antes de estourar
        }
        return false;
    };

    long long nao = 0;  // em 0 segundo não dá
    long long sim = *min_element(k.begin(), k.end()) * t;  // assim dá
    while (sim - nao > 1) {
        long long meio = (nao + sim) / 2;
        if (da(meio)) sim = meio;
        else nao = meio;
    }
    cout << sim << '\n';
}
