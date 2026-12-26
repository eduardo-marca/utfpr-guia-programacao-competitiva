// Árvore de palíndromos (eertree): um nó por palíndromo distinto de s
// (no máximo n), mais duas raízes: 0 (tamanho -1) e 1 (vazio).
// prox[c] de um nó de palíndromo P leva a cPc; link leva ao maior
// sufixo palíndromo próprio. Construção online, O(n) amortizado.
//   adiciona(c): devolve o nó do maior sufixo palíndromo da nova string
//   distintos(): número de palíndromos distintos (não vazios)
//   ocorrencias(): depois de tudo inserido, cnt[v] = ocorrências de v
struct Eertree {
    struct No {
        int len, link;
        ll cnt = 0;
        array<int, 26> prox;
        No(int len, int link) : len(len), link(link) { prox.fill(-1); }
    };
    vector<No> t{No(-1, 0), No(0, 0)};
    string s;
    int ult = 1;                          // maior sufixo palíndromo atual
    int acha(int v, int i) {              // desce links até s[i] casar
        while (true) {
            int j = i - 1 - t[v].len;
            if (j >= 0 && s[j] == s[i]) return v;
            v = t[v].link;
        }
    }
    int adiciona(char ch) {
        s += ch;
        int i = sz(s) - 1, c = ch - 'a', v = acha(ult, i);
        if (t[v].prox[c] == -1) {         // palíndromo novo: c + P + c
            int link = t[v].len == -1 ? 1 : t[acha(t[v].link, i)].prox[c];
            t.push_back(No(t[v].len + 2, link));
            t[v].prox[c] = sz(t) - 1;
        }
        ult = t[v].prox[c];
        t[ult].cnt++;
        return ult;
    }
    int distintos() { return sz(t) - 2; }
    void ocorrencias() {                  // links apontam para nós antigos
        for (int v = sz(t) - 1; v >= 2; v--) t[t[v].link].cnt += t[v].cnt;
    }
};
