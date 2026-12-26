// Ângulos e trigonometria sem erros de domínio e de sinal (ponto
// flutuante). Requer ponto.cpp: angulo(u, v) = ângulo orientado de u até
// v em (-pi, pi], por atan2(cross, dot).
#include "ponto.cpp"
const ld PI = acosl(-1);
// Funções com o argumento limitado ao domínio (evita nan).
ld acos_seguro(ld x) { return acosl(max((ld)-1, min((ld)1, x))); }
ld asin_seguro(ld x) { return asinl(max((ld)-1, min((ld)1, x))); }
ld sqrt_seguro(ld x) { return sqrtl(max((ld)0, x)); }
// Ângulo em [0, 2pi) e diferença de ângulos em (-pi, pi].
ld normaliza(ld t) {
    t = fmodl(t, 2 * PI);                    // fmod pode ser negativo
    if (t < 0) t += 2 * PI;
    return t >= 2 * PI ? 0 : t;
}
ld normaliza_dif(ld t) {
    t = normaliza(t);
    return t > PI ? t - 2 * PI : t;
}
// De u até v no sentido anti-horário, em [0, 2pi).
ld angulo_ccw(Pt<ld> u, Pt<ld> v) { return normaliza(angulo(u, v)); }
// Entre u e v, sem sinal, em [0, pi]. Preciso também perto de 0 e de pi,
// onde acos(dot / (|u| |v|)) perde todos os dígitos.
ld angulo_entre(Pt<ld> u, Pt<ld> v) {
    return atan2l(fabsl(cross(u, v)), dot(u, v));
}
// Ângulo oposto ao lado c num triângulo de lados a, b, c (lei dos
// cossenos; acos é unívoco em [0, pi], ao contrário de asin).
ld angulo_lados(ld a, ld b, ld c) {
    return acos_seguro((a * a + b * b - c * c) / (2 * a * b));
}
// Coordenadas polares (r, t) <-> cartesianas; t em (-pi, pi].
Pt<ld> de_polar(ld r, ld t) { return Pt<ld>(r * cosl(t), r * sinl(t)); }
pair<ld, ld> para_polar(Pt<ld> p) { return {p.len(), atan2l(p.y, p.x)}; }
