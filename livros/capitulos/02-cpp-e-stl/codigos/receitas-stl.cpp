// Receitas curtas com a STL. Cada função resolve uma tarefa que aparece
// toda hora; copie só a que precisar. Custo: O(n log n) ou menos.

// Ordena do maior para o menor.
void decrescente(vi& v) { sort(all(v), greater<int>()); }

// Ordena e apaga os repetidos.
void sem_repetidos(vi& v) {
    sort(all(v));
    v.erase(unique(all(v)), v.end());
}

// Índices de v na ordem dos valores; empate: menor índice primeiro.
vi ordem(const vi& v) {
    vi id(sz(v));
    iota(all(id), 0);
    stable_sort(all(id), [&](int a, int b) { return v[a] < v[b]; });
    return id;
}

// Índice do maior elemento (o primeiro, se empatar). v não vazio.
int indice_maior(const vi& v) { return max_element(all(v)) - v.begin(); }

// Maior elemento de s menor que x, ou -1 se não houver.
int anterior(const set<int>& s, int x) {
    auto it = s.lower_bound(x);
    return it == s.begin() ? -1 : *prev(it);
}

// Tira UMA cópia de x; devolve false se não havia nenhuma.
bool tira_um(multiset<int>& ms, int x) {
    auto it = ms.find(x);
    if (it == ms.end()) return false;
    ms.erase(it);
    return true;
}

// Apaga as chaves com contagem zero, durante o percurso.
void limpa_zeros(map<int, int>& m) {
    for (auto it = m.begin(); it != m.end();) {
        if (it->second == 0) it = m.erase(it);  // erase devolve o próximo
        else ++it;
    }
}

// Valor mais frequente; empate: o menor. v não vazio.
int mais_frequente(const vi& v) {
    map<int, int> qtd;
    for (int x : v) qtd[x]++;
    int melhor = v[0];
    for (auto [x, q] : qtd)
        if (q > qtd[melhor] || (q == qtd[melhor] && x < melhor)) melhor = x;
    return melhor;
}

// Soma dos algarismos de um número lido como texto.
int soma_algarismos(const string& s) {
    int soma = 0;
    for (char c : s) soma += c - '0';           // '7' - '0' é 7
    return soma;
}

// Piso da raiz quadrada, corrigindo o erro de sqrtl. 0 <= x <= 4e18.
ll raiz(ll x) {
    ll r = sqrtl((ld)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}
