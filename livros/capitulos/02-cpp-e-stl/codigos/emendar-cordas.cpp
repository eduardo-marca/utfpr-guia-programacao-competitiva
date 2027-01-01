// Emendar duas cordas custa a soma dos tamanhos. Menor custo total para
// sobrar uma só: emende sempre as duas menores. O(n log n).
ll emendar_cordas(const vll& cordas) {
    priority_queue<ll, vll, greater<ll>> pq(all(cordas));  // menor no topo
    ll total = 0;
    while (sz(pq) > 1) {
        ll a = pq.top(); pq.pop();
        ll b = pq.top(); pq.pop();
        total += a + b;
        pq.push(a + b);                    // a corda nova volta para a fila
    }
    return total;
}
