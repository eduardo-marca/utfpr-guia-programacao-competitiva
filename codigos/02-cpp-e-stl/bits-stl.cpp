// bitset e funções de bits do GCC.
int main() {
    bitset<8> b("10110");             // 00010110
    b[0] = 1;                         // 00010111
    cout << b << ' ' << b.count() << ' ' << b.test(4) << '\n';
    bitset<8> c = b << 2;             // 01011100
    cout << (b & c) << ' ' << (b | c) << ' ' << (b ^ c) << '\n';
    cout << c.to_ulong() << '\n';

    unsigned x = 44;                  // 101100 em binário
    cout << __builtin_popcount(x) << ' '  // quantidade de bits 1
         << __builtin_ctz(x) << ' '       // zeros à direita (x != 0)
         << __builtin_clz(x) << ' '       // zeros à esquerda em 32 bits
         << __lg(x) << '\n';              // posição do bit 1 mais alto
    ll y = 1LL << 40;
    cout << __builtin_popcountll(y) << ' ' << __builtin_ctzll(y) << '\n';
}
