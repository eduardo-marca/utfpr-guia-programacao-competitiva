// Quatro algoritmos gulosos clássicos.

// (1) Escalonamento de intervalos: máximo de intervalos [l, r) disjuntos
//     (um pode começar exatamente onde o outro termina). O(n log n).
//     Escolha gulosa: sempre o intervalo que TERMINA primeiro.
int max_intervalos_disjuntos(vector<pll> iv) {   // pares {l, r}
    sort(all(iv), [](const pll& a, const pll& b) {
        return a.second < b.second;
    });
    int cnt = 0;
    ll fim = LLONG_MIN;                          // fim do último escolhido
    for (auto [l, r] : iv)
        if (l >= fim) cnt++, fim = r;
    return cnt;
}

// (2) Troco com o menor número de moedas, pegando sempre a maior moeda
//     possível. CORRETO só para sistemas "canônicos" (ex.: 1, 5, 10, 25,
//     50, 100); para {1, 3, 4} e valor 6 dá 3 moedas, mas o ótimo é 2.
//     moedas em ordem decrescente, contendo 1. O(número de moedas).
ll troco_guloso(const vll& moedas, ll valor) {
    ll cnt = 0;
    for (ll m : moedas) cnt += valor / m, valor %= m;
    return cnt;
}

// (3) Tarefas com prazos (CSES Tasks and Deadlines): a tarefa i dura d[i]
//     e tem prazo p[i]; terminando no instante f, ganha p[i] - f (pode ser
//     negativo). Todas são feitas, sem pausas. Lucro máximo: ordenar
//     pela duração crescente. O(n log n).
ll lucro_tarefas(vector<pll> tarefas) {          // pares {d, p}
    sort(all(tarefas));
    ll t = 0, lucro = 0;
    for (auto [d, p] : tarefas) t += d, lucro += p - t;
    return lucro;
}

// (4) Menor quantidade de pontos tal que todo intervalo FECHADO [l, r]
//     contenha pelo menos um. Ordena pelo fim; se o último ponto não toca
//     o intervalo, põe um novo no fim dele. O(n log n).
int min_pontos(vector<pll> iv) {                 // pares {l, r}
    sort(all(iv), [](const pll& a, const pll& b) {
        return a.second < b.second;
    });
    int cnt = 0;
    ll ponto = LLONG_MIN;                        // último ponto colocado
    for (auto [l, r] : iv)
        if (l > ponto) cnt++, ponto = r;
    return cnt;
}
