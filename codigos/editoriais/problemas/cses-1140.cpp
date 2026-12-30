#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<long long, 3>> projeto(n);  // (fim, começo, prêmio)
    for (auto& [b, a, p] : projeto) cin >> a >> b >> p;
    sort(projeto.begin(), projeto.end());

    // melhor[i]: maior prêmio usando só os i primeiros da ordem
    vector<long long> melhor(n + 1, 0);
    for (int i = 0; i < n; i++) {
        auto [b, a, p] = projeto[i];
        // Quantos projetos terminam antes do dia a
        int j = partition_point(projeto.begin(), projeto.begin() + i,
                                [a = a](auto& q) { return q[0] < a; }) -
                projeto.begin();
        melhor[i + 1] = max(melhor[i], melhor[j] + p);
    }
    cout << melhor[n] << '\n';
}
