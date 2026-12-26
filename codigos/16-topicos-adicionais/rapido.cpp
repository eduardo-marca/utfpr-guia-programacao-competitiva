// Leitura rápida com fread: lê a entrada em blocos de 64 KiB e converte
// os inteiros à mão. Útil só quando a entrada tem milhões de números e o
// cin (já com sync_with_stdio(false)) não basta.
// Exemplo: lê n e n inteiros (podem ser negativos) e imprime a soma.
static char buf[1 << 16];
int buf_pos = 0, buf_tam = 0;
int le_char() {
    if (buf_pos == buf_tam) {
        buf_tam = fread(buf, 1, sizeof buf, stdin), buf_pos = 0;
        if (buf_tam <= 0) return EOF;
    }
    return buf[buf_pos++];
}
ll le_int() {
    int c = le_char();
    while (c != '-' && (c < '0' || c > '9')) c = le_char();  // pula espaços
    bool neg = c == '-';
    if (neg) c = le_char();
    ll x = 0;
    for (; c >= '0' && c <= '9'; c = le_char()) x = x * 10 + (c - '0');
    return neg ? -x : x;
}
int main() {
    int n = le_int();
    ll s = 0;
    for (int i = 0; i < n; i++) s += le_int();
    printf("%lld\n", s);
}
