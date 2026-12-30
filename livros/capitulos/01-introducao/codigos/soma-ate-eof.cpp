// Lê inteiros até o fim da entrada (EOF) e imprime a soma.
// "cin >> x" vira falso quando não há mais nada para ler.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll x, soma = 0;
    while (cin >> x) soma += x;
    cout << soma << '\n';
}
