#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> eventos;  // (instante, +1 ou -1)
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        eventos.push_back({a, 1});
        eventos.push_back({b, -1});
    }
    sort(eventos.begin(), eventos.end());

    int dentro = 0, maximo = 0;
    for (auto [instante, muda] : eventos) {
        dentro += muda;
        maximo = max(maximo, dentro);
    }
    cout << maximo << '\n';
}
