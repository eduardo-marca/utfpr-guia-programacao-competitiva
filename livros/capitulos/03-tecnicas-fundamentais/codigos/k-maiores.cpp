// Multiconjunto que mantém a soma dos k MAIORES elementos (de todos, se
// houver menos de k). insere e remove em O(log n); soma em O(1).
// Para os k menores, insira os valores com o sinal trocado.
struct KMaiores {
    int k;
    ll soma = 0;                 // soma dos elementos de "dentro"
    multiset<ll> dentro, fora;   // os k maiores e os demais
    KMaiores(int k) : k(k) {}
    void insere(ll x) {
        dentro.insert(x), soma += x;
        if (sz(dentro) > k) {    // sobra um: sai o menor de dentro
            auto it = dentro.begin();
            soma -= *it, fora.insert(*it), dentro.erase(it);
        }
    }
    void remove(ll x) {          // x precisa estar no multiconjunto
        auto it = fora.find(x);
        if (it != fora.end()) { fora.erase(it); return; }
        soma -= x, dentro.erase(dentro.find(x));
        if (!fora.empty()) {     // abriu vaga: entra o maior de fora
            it = prev(fora.end());
            soma += *it, dentro.insert(*it), fora.erase(it);
        }
    }
};

// Soma dos k maiores de cada janela de tamanho w. O(n log w).
vll k_maiores_janela(const vll& a, int w, int k) {
    KMaiores s(k);
    vll res;
    for (int i = 0; i < sz(a); i++) {
        s.insere(a[i]);
        if (i >= w) s.remove(a[i - w]);
        if (i >= w - 1) res.push_back(s.soma);
    }
    return res;
}

// Mediana inferior de cada janela de tamanho w: o menor dos
// floor(w/2) + 1 maiores. O(n log w).
vll medianas_janela(const vll& a, int w) {
    KMaiores s(w / 2 + 1);
    vll res;
    for (int i = 0; i < sz(a); i++) {
        s.insere(a[i]);
        if (i >= w) s.remove(a[i - w]);
        if (i >= w - 1) res.push_back(*s.dentro.begin());
    }
    return res;
}
