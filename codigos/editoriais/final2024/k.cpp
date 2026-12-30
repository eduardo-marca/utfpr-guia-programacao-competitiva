#include <bits/stdc++.h>
using namespace std;
#define sz(x) (int)(x).size()

// Final 2024 K (Kool Strings): sem K iguais seguidos, com o mínimo de
// trocas. K = 2: uma das duas alternadas. K > 2: guloso em cada bloco. O(N).
int main() {
    int k;
    string s;
    cin >> k >> s;
    int n = sz(s), trocas = 0;
    if (k == 2) {
        int dif = 0;                               // para 0101...
        for (int i = 0; i < n; i++) dif += s[i] - '0' != i % 2;
        int ini = dif > n - dif;                   // começa em 0 ou em 1
        for (int i = 0; i < n; i++) s[i] = '0' + (i + ini) % 2;
        trocas = min(dif, n - dif);
    } else {
        for (int i = 0, seg = 0; i < n; i++) {
            seg = i && s[i] == s[i - 1] ? seg + 1 : 1;
            if (seg < k) continue;
            // no fim do bloco, troca o penúltimo, para não encostar no
            // próximo bloco
            int j = i + 1 < n && s[i + 1] != s[i] ? i - 1 : i;
            s[j] ^= 1, trocas++;
            seg = 1;
        }
    }
    cout << trocas << ' ' << s << '\n';
}
