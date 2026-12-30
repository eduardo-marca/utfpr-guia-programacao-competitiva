// Snuketoon: f(x) = menor dano estando em x; slope trick. O(n log n).
// Cole aqui a SlopeTrick da apostila (slope-trick.cpp).
#include "capitulos/06-programacao-dinamica/codigos/slope-trick.cpp"

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int n;
    cin >> n;
    SlopeTrick f;
    for (int i = 0; i <= n; i++)        // no instante 0, só x = 0 é possível:
        f.modulo(0);                    // sair de 0 custa n + 1 por unidade
    ll antes = 0;
    while (n--) {
        ll t, d, x;
        cin >> t >> d >> x;
        f.desliza(-(t - antes), t - antes);
        antes = t;
        if (d == 0) f.rampa_esq(x);     // dano x - p, se p < x
        else f.rampa_dir(x);            // dano p - x, se p > x
    }
    cout << f.minimo << "\n";
}
