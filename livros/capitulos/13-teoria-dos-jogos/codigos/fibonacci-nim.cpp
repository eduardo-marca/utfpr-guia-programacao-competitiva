// Fibonacci Nim: uma pilha com n objetos; a primeira jogada tira de 1 a
// n - 1, e cada jogada seguinte tira de 1 até o dobro da anterior. Quem
// tira o último vence. Com m = máximo que pode ser tirado agora, devolve
// quanto tirar para vencer (o menor termo da representação de Zeckendorf
// de n, se ele for <= m) ou 0 se a posição é perdedora. Na primeira
// jogada, m = n - 1: perde se e só se n é Fibonacci. O(log n).
ll fibonacci_nim(ll n, ll m) {
    vll f = {1, 2};
    while (f.back() + f[sz(f) - 2] <= n) f.push_back(f.back() + f[sz(f) - 2]);
    ll menor = n;
    for (int i = sz(f) - 1; i >= 0 && n > 0; i--)
        if (f[i] <= n) n -= f[i], menor = f[i];       // guloso: Zeckendorf
    return menor <= m ? menor : 0;
}
