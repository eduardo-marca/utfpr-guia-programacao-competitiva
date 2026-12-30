// Euclides estendido: devolve g = mdc(a, b) e preenche x, y com
// a*x + b*y = g (coeficientes de Bézout). O(log min(a, b)). a, b >= 0.
ll ext_gcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1, y = 0; return a; }
    ll x1, y1, g = ext_gcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1;      // volta da recursão
    return g;
}

// Equação diofantina a*x + b*y = c (a, b não ambos zero).
// Devolve false se não há solução inteira; senão, uma solução (x, y).
// Todas as soluções: x + k*(b/g), y - k*(a/g), para k inteiro.
// Cuidado: x*(c/g) pode estourar long long; use __int128 se preciso.
bool diofantina(ll a, ll b, ll c, ll& x, ll& y) {
    ll g = ext_gcd(abs(a), abs(b), x, y);
    if (c % g != 0) return false;
    x *= c / g, y *= c / g;
    if (a < 0) x = -x;
    if (b < 0) y = -y;
    return true;
}
