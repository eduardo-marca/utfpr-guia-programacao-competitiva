// Compressão de coordenadas: troca cada valor pela sua posição entre os
// valores distintos ordenados (0, 1, 2, ...), preservando a ordem. O(n log n).
// Devolve os valores distintos ordenados: o valor original de c é vals[c].
vll comprimir(vll& a) {
    vll vals = a;
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    for (ll& x : a) x = lower_bound(all(vals), x) - vals.begin();
    return vals;
}
