#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> moedas(n);
    for (int& x : moedas) cin >> x;
    sort(moedas.begin(), moedas.end());

    long long alcance = 0;  // sabemos formar todas as somas de 0 até alcance
    for (int x : moedas) {
        if (x > alcance + 1) break;  // ninguém forma alcance + 1
        alcance += x;
    }
    cout << alcance + 1 << '\n';
}
