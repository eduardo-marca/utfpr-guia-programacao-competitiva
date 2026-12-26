// Simula K passos (K até 1e18) de um processo determinístico
// estado -> f(estado) que só tem finitos estados: guarda em que passo
// cada estado apareceu; quando um se repete, o processo é periódico e
// os passos restantes podem ser pulados módulo o período.
// O(número de estados distintos visitados * custo de f e do map).
// S precisa de operator< (para o map).
template<class S, class F> S simula(S s, ll K, F f) {
    map<S, ll> visto;                     // estado -> passo em que apareceu
    for (ll t = 0; t < K; t++) {
        auto it = visto.find(s);
        if (it != visto.end()) {          // ciclo de tamanho t - it->second
            ll per = t - it->second;
            ll resto = (K - t) % per;
            while (resto--) s = f(s);
            return s;
        }
        visto[s] = t;
        s = f(s);
    }
    return s;
}
