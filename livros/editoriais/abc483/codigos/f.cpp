#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int X = 500000;  // maior x possível

    int n;
    cin >> n;
    vector<pair<int, int>> termo(n);  // (B, B - A)
    long long soma_a = 0;
    for (auto& [b, d] : termo) {
        int a;
        cin >> a >> b;
        d = b - a;  // primeiro x em que este termo volta a zero
        soma_a += a;
    }
    sort(termo.begin(), termo.end());

    // perda[x]: total que os termos perdem ao chegar em x. Um termo perde B
    // em x = d, d + B, d + 2B, ...
    vector<long long> perda(X + 1);
    vector<pair<int, long long>> grupo;  // (d, perda) dos termos de um B
    for (int i = 0; i < n;) {
        int b = termo[i].first;
        grupo.clear();
        for (; i < n && termo[i].first == b; i++) {
            int d = termo[i].second;
            // Termos iguais viram um só: é o que garante a complexidade.
            if (grupo.empty() || grupo.back().first != d)
                grupo.push_back({d, 0});
            grupo.back().second += b;
        }
        for (int base = 0; base <= X; base += b)
            for (auto [d, w] : grupo) {
                if (base + d > X) break;
                perda[base + d] += w;
            }
    }

    // resp[x] = soma dos A + n * x - (perdas até x)
    vector<long long> resp(X + 1);
    resp[0] = soma_a;
    for (int x = 1; x <= X; x++) resp[x] = resp[x - 1] + n - perda[x];

    int q;
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        cout << resp[x] << '\n';
    }
}
