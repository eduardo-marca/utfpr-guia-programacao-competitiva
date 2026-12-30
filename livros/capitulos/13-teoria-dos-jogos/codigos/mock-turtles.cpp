// Mock Turtles: moedas em linha nas posições 0, 1, 2, ...; uma jogada vira
// 1, 2 ou 3 moedas, e a mais à direita delas precisa ir de cara para
// coroa. Como em todo jogo de virar moedas, o Grundy da posição é o XOR
// dos Grundy de cada cara sozinha. Aqui, a cara na posição x vale o
// x-ésimo número odioso (com quantidade ímpar de bits 1): 1, 2, 4, 7, 8...
ll mock_turtles(ll x) {
    ll y = 2 * x;
    return __builtin_popcountll(y) % 2 ? y : y + 1;
}
