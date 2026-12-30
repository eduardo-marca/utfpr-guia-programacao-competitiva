// Divisão e resto com números negativos.
// Em C++, a / b arredonda em direção a ZERO e a % b tem o sinal de a:
// -7 / 2 == -3  e  -7 % 2 == -1.  Estas funções dão o comportamento
// matemático (b != 0).
ll div_baixo(ll a, ll b) {  // piso de a / b
    return a / b - ((a % b != 0) && ((a < 0) != (b < 0)));
}
ll div_cima(ll a, ll b) {   // teto de a / b
    return a / b + ((a % b != 0) && ((a < 0) == (b < 0)));
}
ll mod_pos(ll a, ll m) {    // resto em [0, m), para m > 0
    return (a % m + m) % m;
}
