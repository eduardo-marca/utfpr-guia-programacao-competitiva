// Jogo de Euclides: dois números a, b > 0; uma jogada tira do maior um
// múltiplo positivo do menor, sem ficar negativo. Quem zera um dos dois
// vence. Devolve true se o jogador da vez vence. O(log min(a, b)).
bool euclides_vence(ll a, ll b) {
    if (a < b) swap(a, b);
    if (a % b == 0 || a >= 2 * b) return true;   // zera ou escolhe o lado
    return !euclides_vence(b, a - b);           // única jogada possível
}
