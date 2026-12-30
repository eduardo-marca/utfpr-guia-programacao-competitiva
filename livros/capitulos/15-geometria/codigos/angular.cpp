// Ordenação angular em torno da origem, exata com coordenadas inteiras:
// ângulos em [0, 2pi), começando no semieixo x positivo, sentido
// anti-horário. Nenhum ponto pode ser a origem. Requer ponto.cpp.
#include "ponto.cpp"

int metade(Pt<ll> p) { return p.y < 0 || (p.y == 0 && p.x < 0); }  // 0 ou 1
void ordena_angular(vector<Pt<ll>>& v) {
    sort(all(v), [](Pt<ll> a, Pt<ll> b) {
        if (metade(a) != metade(b)) return metade(a) < metade(b);
        return cross(a, b) > 0;                 // a antes de b no giro
    });
}
