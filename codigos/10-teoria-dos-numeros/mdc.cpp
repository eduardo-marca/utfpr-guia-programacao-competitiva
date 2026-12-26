// MDC e MMC (algoritmo de Euclides). O(log min(a, b)).
// Em C++17 também existem std::gcd e std::lcm (<numeric>).
ll mdc(ll a, ll b) { return b == 0 ? abs(a) : mdc(b, a % b); }

// Divide antes de multiplicar, para não estourar sem necessidade.
// O resultado ainda pode passar de 1e18: verifique os limites.
ll mmc(ll a, ll b) { return a / mdc(a, b) * b; }
