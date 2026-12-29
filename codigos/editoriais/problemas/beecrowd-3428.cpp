#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> flechas(1'000'002, 0);  // flechas voando em cada altura
    int total = 0;
    while (n--) {
        int h;
        cin >> h;
        if (flechas[h] > 0) flechas[h]--;  // aproveita uma que chega aqui
        else total++;                      // atira uma nova
        flechas[h - 1]++;                  // ela segue um nível abaixo
    }
    cout << total << '\n';
}
