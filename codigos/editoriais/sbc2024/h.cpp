#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2024 H (Harmônicos Interferentes): completa os * para que N divida
// M. Testa todos os N; para cada um, todos os M, somando os restos dos
// bits. O(2^a (|M| + 2^b)), com a + b <= 16 asteriscos.
int main() {
    string m, n;
    cin >> m >> n;
    vi em, en;                         // posições dos asteriscos
    for (int i = 0; i < sz(m); i++) if (m[i] == '*') em.push_back(i);
    for (int i = 0; i < sz(n); i++) if (n[i] == '*') en.push_back(i);
    string resp;
    for (int x = 0; x < 1 << sz(en) && resp.empty(); x++) {
        for (int i = 0; i < sz(en); i++) n[en[i]] = '0' + (x >> i & 1);
        int d = stoi(n, nullptr, 2);
        if (d == 0) continue;
        vi resto(1 << sz(em), 0);      // resto de M para cada escolha
        int fixo = 0, pot = 1 % d, k = sz(em) - 1;
        for (int i = sz(m) - 1; i >= 0; i--, pot = 2 * pot % d) {
            if (m[i] == '1') fixo = (fixo + pot) % d;
            if (m[i] == '*') resto[1 << k--] = pot;
        }
        for (int y = 0; y < 1 << sz(em); y++) {
            resto[y] = (resto[y & (y - 1)] + (y ? resto[y & -y] : 0)) % d;
            if ((resto[y] + fixo) % d == 0) {
                resp = m;
                for (int i = 0; i < sz(em); i++)
                    resp[em[i]] = '0' + (y >> i & 1);
                break;
            }
        }
    }
    cout << resp << '\n';
}
