# Fundamentos

<!-- apostila:inicio -->

Uma **string** $s$ de tamanho $n = |s|$ é uma sequência de caracteres $s[0] s[1] \cdots s[n-1]$ de um **alfabeto** $\Sigma$ (por exemplo, as 26 letras minúsculas). Escrevemos $s[l..r]$ para o trecho de $l$ a $r$ (inclusive) e $s[l..r)$ quando $r$ não está incluído.

!!! definicao "Definição 14.1 (Terminologia)"

    -   Uma **substring** é um trecho contíguo $s[l..r]$; uma **subsequência** é obtida apagando caracteres, sem exigir contiguidade ([Seção 6.2](../06-programacao-dinamica/classicos.md)).

    -   Um **prefixo** é uma substring que começa em 0; um **sufixo**, uma que termina em $n - 1$. São *próprios* se diferentes de $s$.

    -   Uma **borda** é uma string que é ao mesmo tempo prefixo próprio e sufixo de $s$. As bordas de `abacaba` são `a` e `aba`.

    -   $s$ tem **período** $d$ ($0 < d \le n$) se $s[i] = s[i + d]$ para todo $i$ válido. Por exemplo, `abcabca` tem períodos 3, 6 e 7.

!!! teorema "Lema 14.2"

    $s$ tem uma borda de tamanho $b$ se e somente se tem período $n - b$. Em particular, o menor período é $n$ menos o tamanho da maior borda.

??? prova "Demonstração"

    Ter uma borda de tamanho $b$ significa $s[0..b) = s[n-b..n)$, isto é, $s[i] = s[i + (n - b)]$ para $0 \le i < b$, que é exatamente a definição de período $n - b$.

**Strings em C++.** A comparação `<` de `string` é a **ordem lexicográfica** (a do dicionário: `"ab" < "abc" < "b"`). As operações mais usadas estão abaixo; lembre que `substr` e `find` copiam ou percorrem a string e custam $\bigO{n}$ (`find` pode custar $\bigO{|p| \cdot |t|}$ no pior caso).

```cpp title="Operações comuns com string"
string s = "maratona";
s.substr(2, 3);                 // "rat": a partir de 2, tamanho 3
s.find("ta");                   // 4 (ou string::npos se não achar)
s += '!';                       // O(1) amortizado; evite s = s + c
reverse(all(s));                // inverte
string linha;
getline(cin, linha);            // lê a linha inteira (com espaços)
stringstream ss(linha);         // separa por espaços
for (string w; ss >> w;) cout << w << '\n';
int x = stoi("42"); string y = to_string(x);
```

!!! cuidado "Cuidado"

    Depois de `cin >> n`, o `'\n'` continua no buffer, e o `getline` seguinte lê uma linha vazia. Chame `cin.ignore()` (ou um `getline` extra) antes. Também confira se a entrada pode ter espaços, maiúsculas ou caracteres fora do alfabeto esperado.

<!-- apostila:fim -->
