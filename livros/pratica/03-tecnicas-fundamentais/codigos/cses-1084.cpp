// CSES 1084 (Apartments): n candidatos, m apartamentos; o candidato i
// aceita um apartamento de tamanho b com |a_i - b| <= k. Quantos
// candidatos, no máximo, recebem um apartamento?
// Guloso com os dois vetores ordenados e dois ponteiros. O(n log n + m log m).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vll a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    sort(all(a));
    sort(all(b));
    int i = 0, j = 0, atendidos = 0;
    while (i < n && j < m) {
        if (b[j] < a[i] - k) j++;           // apartamento pequeno demais
        else if (b[j] > a[i] + k) i++;      // ninguém serve para a[i]
        else atendidos++, i++, j++;         // casa o menor com o menor
    }
    cout << atendidos << '\n';
}
