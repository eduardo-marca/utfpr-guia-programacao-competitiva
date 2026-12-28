#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k, t;
    cin >> n >> k >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    sort(a.begin(), a.end());

    long long fim = 0;  // há água garantida até este instante
    long long apertos = 0;
    // Aperta o botão em fim, fim + k, ... até a água alcançar o instante x.
    auto alcanca = [&](long long x) {
        if (x > fim) apertos += (x - fim + k - 1) / k;
    };

    for (long long x : a) {
        if (x >= t) break;  // não ajuda antes do instante t
        alcanca(x);
        fim = x + k;  // o aperto de Aoki é o mais recente
    }
    alcanca(t);
    cout << apertos << '\n';
}
