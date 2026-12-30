// Autômato de sufixos: o menor autômato que reconhece todos os sufixos
// de s. Cada estado é uma classe de substrings com o mesmo conjunto de
// posições finais; no máximo 2n estados e 3n transições. Construção
// online em O(n * alfabeto) (letras 'a'..'z'), mais O(n log n) da
// ordenação que calcula as ocorrências.
//   distintas(): número de substrings distintas (não vazias)
//   ocorrencias(p): quantas vezes p aparece em s
//   lcs(t): tamanho da maior substring comum de s e t
struct SAM {
    struct Estado {
        int len = 0, link = -1;          // link: estado do sufixo seguinte
        ll cnt = 0;                      // posições finais (ocorrências)
        array<int, 26> prox;
        Estado() { prox.fill(-1); }
    };
    vector<Estado> st;
    int ultimo = 0;
    SAM(const string& s) {
        st.emplace_back();               // estado 0: string vazia
        for (char ch : s) adiciona(ch - 'a');
        vi ordem(sz(st));                // propaga cnt do maior len ao menor
        iota(all(ordem), 0);
        sort(all(ordem), [&](int a, int b) { return st[a].len > st[b].len; });
        for (int v : ordem)
            if (st[v].link >= 0) st[st[v].link].cnt += st[v].cnt;
    }
    void adiciona(int c) {
        int cur = sz(st);
        st.emplace_back();
        st[cur].len = st[ultimo].len + 1, st[cur].cnt = 1;
        int p = ultimo;
        while (p != -1 && st[p].prox[c] == -1)   // sufixos sem a letra c
            st[p].prox[c] = cur, p = st[p].link;
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].prox[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {                       // divide q: o clone fica com len menor
                Estado clone = st[q];
                clone.len = st[p].len + 1, clone.cnt = 0;
                int cl = sz(st);
                st.push_back(clone);
                while (p != -1 && st[p].prox[c] == q)
                    st[p].prox[c] = cl, p = st[p].link;
                st[q].link = st[cur].link = cl;
            }
        }
        ultimo = cur;
    }
    ll distintas() {
        ll r = 0;
        for (int v = 1; v < sz(st); v++) r += st[v].len - st[st[v].link].len;
        return r;
    }
    ll ocorrencias(const string& p) {
        int v = 0;
        for (char ch : p)
            if ((v = st[v].prox[ch - 'a']) == -1) return 0;
        return st[v].cnt;
    }
    int lcs(const string& t) {
        int v = 0, l = 0, best = 0;      // l: tamanho casado terminando aqui
        for (char ch : t) {
            int c = ch - 'a';
            while (v && st[v].prox[c] == -1) v = st[v].link, l = st[v].len;
            if (st[v].prox[c] != -1) v = st[v].prox[c], l++;
            best = max(best, l);
        }
        return best;
    }
};
