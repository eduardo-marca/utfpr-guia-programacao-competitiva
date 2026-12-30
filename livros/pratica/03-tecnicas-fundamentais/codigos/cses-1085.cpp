// CSES 1085 (Array Division): dividir o vetor (valores positivos) em k
// pedaços contíguos minimizando a maior soma de um pedaço.
// Busca binária na resposta M, com o teste guloso "quantos pedaços de
// soma <= M são necessários?". O(n log(soma)).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vll x(n);
    for (ll& v : x) cin >> v;
    // cabe(M): dá para dividir em no máximo k pedaços com soma <= M?
    auto cabe = [&](ll M) {
        int pedacos = 1;
        ll atual = 0;
        for (ll v : x) {
            if (v > M) return false;            // nem sozinho cabe
            if (atual + v > M) pedacos++, atual = 0;  // fecha o pedaço
            atual += v;
        }
        return pedacos <= k;
    };
    ll lo = *max_element(all(x)), hi = accumulate(all(x), 0LL);
    while (lo < hi) {                // menor M com cabe(M) verdadeiro
        ll mid = lo + (hi - lo) / 2;
        if (cabe(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
}
