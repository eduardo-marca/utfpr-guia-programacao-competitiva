// SBC 2022 N (Números Virados): tire K cartas das pontas e vire L delas.
// As cartas tiradas são uma janela de tamanho K na fila "últimas K,
// depois primeiras K"; em cada janela, vire as L maiores. O(K log K).
// Cole aqui a soma dos k maiores da apostila (k-maiores.cpp):
#include "capitulos/03-tecnicas-fundamentais/codigos/k-maiores.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, l;
    cin >> n;
    vll a(n), b(n), c, d;
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    cin >> k >> l;
    for (int i = n - k; i < n; i++) c.push_back(a[i]), d.push_back(b[i]);
    for (int i = 0; i < k; i++) c.push_back(a[i]), d.push_back(b[i]);
    vll virar = k_maiores_janela(d, k, l);
    ll frente = 0, resp = 0;
    for (int i = 0; i < k; i++) frente += c[i];
    for (int i = 0; i <= k; i++) {           // i cartas da ponta esquerda
        resp = max(resp, frente + virar[i]);
        if (i < k) frente += c[i + k] - c[i];
    }
    cout << resp << '\n';
}
