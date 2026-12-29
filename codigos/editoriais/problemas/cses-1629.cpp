#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> filmes(n);  // (fim, começo)
    for (auto& [fim, comeco] : filmes) cin >> comeco >> fim;
    sort(filmes.begin(), filmes.end());  // pela ordem do fim

    int livre = 0, vistos = 0;  // livre: quando acabou o último filme
    for (auto [fim, comeco] : filmes) {
        if (comeco >= livre) {
            vistos++;
            livre = fim;
        }
    }
    cout << vistos << '\n';
}
