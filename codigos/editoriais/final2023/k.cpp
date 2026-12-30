#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// Final 2023 K (Keen on Order): escolhe sempre o filme cuja próxima exibição
// está mais longe. Se isso não basta (só pode ocorrer com K <= 24), DP sobre
// subconjuntos com a posição mais distante. O(N K + 2^K K).
int main() {
    int n, k;
    cin >> n >> k;
    // prox[i][c]: posição seguinte à primeira exibição de c a partir de i;
    // n + 1 se não há.
    vector<vi> prox(n + 2, vi(k, n + 1));
    vi v(n);
    for (int& x : v) cin >> x, x--;
    for (int i = n - 1; i >= 0; i--) prox[i] = prox[i + 1], prox[i][v[i]] = i + 1;
    vi ordem;
    vector<bool> usado(k, false);
    int pos = 0;
    for (int t = 0; t < k; t++) {
        int m = -1;
        for (int c = 0; c < k; c++)
            if (!usado[c] && (m == -1 || prox[pos][c] > prox[pos][m])) m = c;
        usado[m] = true, ordem.push_back(m), pos = prox[pos][m];
    }
    if (pos <= n) {
        // longe[m]: a maior posição a que uma ordem do conjunto m obriga.
        vector<short> longe(1 << k, 0);
        int cheio = (1 << k) - 1;
        for (int m = 1; m <= cheio; m++)
            for (int r = m; r; r &= r - 1) {
                int c = __builtin_ctz(r);
                longe[m] = max<short>(longe[m], prox[longe[m ^ (1 << c)]][c]);
            }
        pos = longe[cheio];
        ordem.clear();
        for (int m = cheio; m;)              // refaz de trás para a frente
            for (int c = 0; c < k; c++)
                if (m >> c & 1 && prox[longe[m ^ (1 << c)]][c] == longe[m]) {
                    ordem.push_back(c), m ^= 1 << c;
                    break;
                }
        reverse(all(ordem));
    }
    if (pos <= n) cout << "*\n";
    else
        for (int i = 0; i < k; i++) cout << ordem[i] + 1 << " \n"[i == k - 1];
}
