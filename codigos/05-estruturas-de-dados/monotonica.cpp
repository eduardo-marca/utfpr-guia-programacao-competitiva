// Pilha e fila monotônicas. Todas as funções são O(n).

// (1) Para cada i, o índice do elemento ANTERIOR mais próximo com valor
//     estritamente menor que a[i], ou -1 se não houver.
vi menor_anterior(const vll& a) {
    vi res(sz(a)), st;                  // st: índices com valores crescentes
    for (int i = 0; i < sz(a); i++) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        res[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    return res;
}

// (2) Maior retângulo em um histograma de alturas h (larguras 1).
//     Para cada barra, o retângulo de altura h[i] vai do menor anterior
//     até o menor seguinte (exclusive).
ll maior_retangulo(const vll& h) {
    int n = sz(h);
    vi esq = menor_anterior(h);
    vll rev(h.rbegin(), h.rend());
    vi dir_rev = menor_anterior(rev);   // menor seguinte, no vetor invertido
    ll melhor = 0;
    for (int i = 0; i < n; i++) {
        int dir = dir_rev[n - 1 - i] == -1 ? n : n - 1 - dir_rev[n - 1 - i];
        melhor = max(melhor, h[i] * (dir - esq[i] - 1));
    }
    return melhor;
}

// (3) Mínimo de cada janela de tamanho k (fila monotônica).
//     O deque guarda índices com valores crescentes; a frente é o mínimo.
vll minimos_janela(const vll& a, int k) {
    deque<int> dq;
    vll res;
    for (int i = 0; i < sz(a); i++) {
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();   // saiu da janela
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}
