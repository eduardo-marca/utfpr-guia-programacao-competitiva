#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Estrela {
    ll x, y;       // já refletida para os ângulos de 0 (incluso) a 180
    bool dentro;   // estava na região escolhida no começo do giro?
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<Estrela> e(n);
        int agora = 0;  // estrelas na região escolhida
        for (auto& [x, y, dentro] : e) {
            cin >> x >> y;
            dentro = y > 0 || (y == 0 && x > 0);
            if (!dentro) x = -x, y = -y;
            agora += dentro;
        }
        // Todos os ângulos estão em [0, 180): o produto vetorial ordena.
        sort(e.begin(), e.end(), [](const Estrela& a, const Estrela& b) {
            return a.x * b.y - a.y * b.x > 0;
        });

        int melhor = max(agora, n - agora);
        for (const Estrela& p : e) {  // a reta passa por uma estrela
            agora += p.dentro ? -1 : 1;
            melhor = max(melhor, max(agora, n - agora));
        }
        cout << melhor << '\n';
    }
}
