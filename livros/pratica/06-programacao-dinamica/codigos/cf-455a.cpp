// Codeforces 455A (Boredom): escolher a_k dá a_k pontos e apaga todos
// os elementos iguais a a_k - 1 e a a_k + 1; maximizar os pontos.
// Agrupa por valor: é uma DP de "não pegar dois valores vizinhos".
// O(n + V), V = maior valor.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    int V = *max_element(all(a));
    vll soma(V + 1, 0);                 // soma[v]: pontos de pegar todos os v
    for (int x : a) soma[x] += x;
    // dp[v]: melhor resultado usando só os valores 1..v
    vll dp(V + 1, 0);
    dp[1] = soma[1];
    for (int v = 2; v <= V; v++)
        dp[v] = max(dp[v - 1], dp[v - 2] + soma[v]);   // sem ou com v
    cout << dp[V] << '\n';
}
