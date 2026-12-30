// CSES 1745 (Money Sums): todas as somas que dá para formar com alguma
// subcoleção não vazia das moedas. Bitset de somas: b |= b << x.
// O(n * S / 64), S = 1e5.
// Cole aqui o bitset da apostila (bitset.cpp):
#include "capitulos/16-topicos-adicionais/codigos/bitset.cpp"

int main() {
    int n;
    cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    bitset<S> b = somas_subconjuntos(a);
    b[0] = 0;                           // a soma vazia não conta
    cout << b.count() << '\n';
    bool primeiro = true;
    for (int s = b._Find_first(); s < S; s = b._Find_next(s))
        cout << (primeiro ? "" : " ") << s, primeiro = false;
    cout << '\n';
}
