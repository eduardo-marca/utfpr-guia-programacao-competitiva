// Confere as contas do exercício de papel "papel-vereditos".
int main() {
    assert(1000000000LL * 4 == 4000000000LL);          // (a) 4 GB de int
    assert(5000LL * 5000 * 8 == 200000000);            // (b) 200 MB
    assert(200000LL * 200000 == 40000000000LL);        // (c) 4e10
    assert(100000LL * 100000 / 2 == 5000000000LL);     // (d) passa do int
    assert(5000000000LL > INT_MAX);
}
