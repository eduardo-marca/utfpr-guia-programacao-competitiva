// CSES 1163 (Traffic Lights): uma rua de 0 a x recebe semáforos um a
// um; depois de cada um, o maior trecho sem semáforo. set com as posições
// (para achar os vizinhos) e multiset com os tamanhos dos trechos.
// O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll x;
    int n;
    cin >> x >> n;
    set<ll> pos = {0, x};
    multiset<ll> trechos = {x};
    for (int i = 0; i < n; i++) {
        ll p;
        cin >> p;
        auto dir = pos.upper_bound(p);       // vizinho à direita
        auto esq = prev(dir);                // vizinho à esquerda
        trechos.erase(trechos.find(*dir - *esq));  // o trecho se parte
        trechos.insert(p - *esq);
        trechos.insert(*dir - p);
        pos.insert(p);
        cout << *trechos.rbegin() << (i + 1 < n ? ' ' : '\n');
    }
}
