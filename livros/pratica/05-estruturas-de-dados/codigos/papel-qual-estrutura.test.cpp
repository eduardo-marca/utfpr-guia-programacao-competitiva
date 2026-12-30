// Confere as contas do exercício de papel "papel-qual-estrutura".
int main() {
    // (a) sparse table com n = 1e6: __lg(1e6) + 1 = 20 níveis de int
    int n = 1000000;
    assert(__lg(n) + 1 == 20);
    assert(1LL * n * 20 * 4 == 80000000);   // 80 MB
    // (d) segment tree recursiva: 4n nós de long long para n = 2e5
    assert(4LL * 200000 * 8 == 6400000);    // 6,4 MB
}
