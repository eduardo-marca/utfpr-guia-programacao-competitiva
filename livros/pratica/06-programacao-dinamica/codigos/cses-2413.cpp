// CSES 2413 (Counting Towers): número de torres de largura 2 e altura n
// formadas por blocos retangulares (módulo 1e9+7), para t valores de n.
// Estado: como é a última linha (um bloco largo ou dois estreitos).
// O(N + t), N = maior n.
const ll MOD = 1e9 + 7;

int main() {
    int t;
    cin >> t;
    vi ns(t);
    for (int& n : ns) cin >> n;
    int N = *max_element(all(ns));
    // largo[i]: torres de altura i cuja linha i é um só bloco de largura 2
    // estreito[i]: torres cuja linha i tem dois blocos de largura 1
    vll largo(N + 1), estreito(N + 1);
    largo[1] = estreito[1] = 1;
    for (int i = 2; i <= N; i++) {
        // largo: prolonga o bloco largo ou começa um novo (2 formas),
        // ou começa um largo em cima de dois estreitos (1 forma)
        largo[i] = (2 * largo[i - 1] + estreito[i - 1]) % MOD;
        // estreito: em cima de dois estreitos, cada lado prolonga ou
        // começa um bloco (4 formas); em cima de um largo, 1 forma
        estreito[i] = (largo[i - 1] + 4 * estreito[i - 1]) % MOD;
    }
    for (int n : ns) cout << (largo[n] + estreito[n]) % MOD << '\n';
}
