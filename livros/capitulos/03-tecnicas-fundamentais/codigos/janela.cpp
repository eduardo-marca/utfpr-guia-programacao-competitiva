// Janela deslizante.

// (1) Maior soma de uma janela de tamanho fixo k (1 <= k <= n). O(n).
ll maior_soma_janela(const vll& a, int k) {
    ll s = 0;
    for (int i = 0; i < k; i++) s += a[i];
    ll melhor = s;
    for (int i = k; i < sz(a); i++) {
        s += a[i] - a[i - k];      // entra a[i], sai a[i - k]
        melhor = max(melhor, s);
    }
    return melhor;
}

// (2) Tamanho variável: maior subvetor com no máximo k >= 1 valores
//     distintos. O(n log n).
int maior_com_k_distintos(const vi& a, int k) {
    map<int, int> cnt;             // frequência de cada valor na janela
    int melhor = 0;
    for (int l = 0, r = 0; r < sz(a); r++) {
        cnt[a[r]]++;
        while (sz(cnt) > k) {      // distintos demais: encolhe a janela
            if (--cnt[a[l]] == 0) cnt.erase(a[l]);
            l++;
        }
        melhor = max(melhor, r - l + 1);
    }
    return melhor;
}

// (3) Mínimo de cada janela de tamanho k, com multiset. O(n log k).
//     (A fila monotônica do Capítulo 5 faz o mesmo em O(n).)
vll minimos_janela(const vll& a, int k) {
    multiset<ll> w;
    vll res;
    for (int i = 0; i < sz(a); i++) {
        w.insert(a[i]);
        if (i >= k) w.erase(w.find(a[i - k]));
        if (i >= k - 1) res.push_back(*w.begin());
    }
    return res;
}
