// Codeforces 339D (Xenia and Bit Operations): 2^n números; combina
// vizinhos com OR, depois com XOR, alternando, até sobrar um valor v.
// Após cada atribuição a_p = b, imprime v. Segment tree em que a
// operação depende da altura do nó: OR nas alturas ímpares, XOR nas
// pares. O(2^n + m n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    int N = 1 << n;
    vi t(2 * N);                // folhas em t[N..2N-1]; filhos de i: 2i, 2i+1
    for (int i = 0; i < N; i++) cin >> t[N + i];
    auto junta = [&](int i, int h) {    // recalcula o nó i, de altura h
        t[i] = h % 2 ? (t[2 * i] | t[2 * i + 1]) : (t[2 * i] ^ t[2 * i + 1]);
    };
    for (int h = 1, ini = N / 2; h <= n; h++, ini /= 2)
        for (int i = ini; i < 2 * ini; i++) junta(i, h);
    while (m--) {
        int p, b;
        cin >> p >> b;
        int i = N + p - 1;
        t[i] = b;
        for (int h = 1; i > 1; h++) i /= 2, junta(i, h);
        cout << t[1] << '\n';
    }
}
