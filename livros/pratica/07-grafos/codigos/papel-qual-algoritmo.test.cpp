// Confere as contas do exercício de papel "papel-qual-algoritmo".
int main() {
    assert(1000LL * 1000 == 1000000);            // (a) células da grade
    assert(2500LL * 5000 == 12500000);           // (d) Bellman-Ford: n m
    assert(500LL * 500 * 500 == 125000000);      // (e) Floyd-Warshall: n^3
    // (f) Floyd com n = 1e5 seria 1e15; n Dijkstras, ~1e5 * 2e5 * 17
    assert(100000LL * 100000 * 100000 == 1000000000000000LL);
    assert(100000LL * 200000 * 17 == 340000000000LL);
}
