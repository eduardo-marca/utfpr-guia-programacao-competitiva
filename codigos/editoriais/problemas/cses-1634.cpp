#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> moedas(n);
    for (int& c : moedas) cin >> c;

    const int INF = 1e9;
    // menor[s]: menor quantidade de moedas com soma s
    vector<int> menor(x + 1, INF);
    menor[0] = 0;
    for (int c : moedas)
        for (int s = c; s <= x; s++)
            menor[s] = min(menor[s], menor[s - c] + 1);

    cout << (menor[x] >= INF ? -1 : menor[x]) << '\n';
}
