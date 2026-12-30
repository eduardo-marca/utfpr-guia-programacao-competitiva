// DSU com paridade: mantém, para cada elemento, a paridade (0/1) da
// distância até o representante. Responde "a e b estão do mesmo lado?"
// e detecta contradições ao impor "a e b em lados opostos" (teste de
// bipartição dinâmico). O(alfa(n)) amortizado por operação.
struct DSUParidade {
    vi pai, tam, par;               // par[x]: paridade de x até pai[x]
    DSUParidade(int n) : pai(n), tam(n, 1), par(n, 0) { iota(all(pai), 0); }
    pii find(int x) {               // {representante, paridade de x até ele}
        if (pai[x] == x) return {x, 0};
        auto [r, p] = find(pai[x]);
        pai[x] = r, par[x] ^= p;    // compressão de caminho com paridade
        return {r, par[x]};
    }
    // Impõe paridade(a) XOR paridade(b) == d (d = 1: lados opostos).
    // Devolve false se isso contradiz o que já foi imposto.
    bool unir(int a, int b, int d) {
        auto [ra, pa] = find(a);
        auto [rb, pb] = find(b);
        if (ra == rb) return (pa ^ pb) == d;
        if (tam[ra] < tam[rb]) swap(ra, rb);
        pai[rb] = ra, par[rb] = pa ^ pb ^ d;
        tam[ra] += tam[rb];
        return true;
    }
};
