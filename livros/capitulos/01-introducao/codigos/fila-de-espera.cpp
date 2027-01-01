// Fila com um atendente: o cliente i chega no instante t[i] (em ordem de
// chegada) e leva d[i] minutos. Imprime a maior espera na fila. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll livre = 0;                      // instante em que o caixa fica livre
    ll maior = 0;                      // maior espera vista até agora
    for (int i = 0; i < n; i++) {
        ll t, d;
        cin >> t >> d;
        ll inicio = max(livre, t);     // espera o caixa, se ele está ocupado
        maior = max(maior, inicio - t);
        livre = inicio + d;
    }
    cout << maior << '\n';
}
