#include <bits/stdc++.h>
using namespace std;

mt19937_64 gerador(chrono::steady_clock::now().time_since_epoch().count());
unordered_map<int, unsigned long long> codigo;  // número aleatório do valor

// h[i]: XOR dos códigos dos valores distintos entre os i primeiros.
vector<unsigned long long> prefixos(int n) {
    vector<unsigned long long> h(n + 1);
    unordered_set<int> visto;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        h[i] = h[i - 1];
        if (!visto.insert(a).second) continue;  // repetido: conjunto igual
        if (!codigo.count(a)) codigo[a] = gerador();
        h[i] ^= codigo[a];
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<unsigned long long> a = prefixos(n), b = prefixos(n);
    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << (a[x] == b[y] ? "Yes" : "No") << '\n';
    }
}
