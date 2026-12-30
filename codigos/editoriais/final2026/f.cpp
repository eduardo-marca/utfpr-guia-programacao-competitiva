#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2026 F (Father's Footsteps): junta os trabalhos iguais seguidos e
// soma, para cada habilidade, quantas trocas somem se ela sair. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    a.erase(unique(all(a)), a.end());
    int m = sz(a);
    vi ganho(n + 1, 0);
    for (int i = 0; i < m; i++) {
        if (i > 0) ganho[a[i]]++;
        if (i + 1 < m) ganho[a[i]]++;
        // Os vizinhos passam a ser seguidos: a troca entre eles aparece.
        if (i > 0 && i + 1 < m && a[i - 1] != a[i + 1]) ganho[a[i]]--;
    }
    cout << m - 1 - *max_element(all(ganho)) << "\n";
}
