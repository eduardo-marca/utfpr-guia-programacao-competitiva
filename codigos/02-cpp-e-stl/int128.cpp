// Leitura e escrita de __int128 (inteiro de 128 bits do GCC, até ~1,7e38).
// cin e cout não aceitam __int128: converta de/para string.
__int128 para_int128(const string& s) {
    __int128 x = 0;
    bool neg = (s[0] == '-');
    for (int i = neg; i < sz(s); i++) x = x * 10 + (s[i] - '0');
    return neg ? -x : x;
}

string para_string(__int128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    string s;
    while (x != 0) {
        int d = int(x % 10);           // negativo se x < 0
        s += char('0' + (neg ? -d : d));
        x /= 10;
    }
    if (neg) s += '-';
    reverse(all(s));
    return s;
}
