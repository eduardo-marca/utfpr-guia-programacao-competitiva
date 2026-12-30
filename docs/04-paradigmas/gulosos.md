# Algoritmos gulosos

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Exemplo: quantas tarefas cabem no tempo

Steph tem $X$ minutos de férias para aprender algoritmos. São $N$ algoritmos, e cada um leva um certo tempo para aprender. Quantos algoritmos ela consegue aprender no, no máximo, dentro do tempo disponível?

$$ X = 15 $$

$$ tempos = {4, 3, 8, 4, 7, 3} $$

Você poderia tentar algumas estratégias para escolher os algoritmos a aprender:

- Na ordem que vieram: $4 + 3 + 8 = 15$ (3 algoritmos)
- Os mais demorados primeiro: $8 + 7 = 15$ (2 algoritmos)
- Os mais rápidos primeiro: $3 + 3 + 4 + 4 = 14$ (4 algoritmos)

A estratégia gulosa de escolher os algoritmos mais rápidos primeiro permite que Steph aprenda o maior número possível de algoritmos dentro do tempo disponível. Isso acontece porque cada algoritmo tem o mesmo "peso", ou seja, cada um conta como uma unidade de aprendizado, e escolher os mais rápidos primeiro maximiza o número total de algoritmos aprendidos.

```cpp
vll a(n);                           // tempo de cada algoritmo   
sort(a.begin(), a.end());           // a chave da ordenação
int usado = 0, cnt = 0;
for (int i = 0; i < n; i++) {
    if (usado + a[i] > X) break;    // não cabe: para
    usado += a[i];
    cnt++;
}
cout << cnt << endl;
```

### Escalonamento, estratégia por estratégia

Vão ocorrer $N$ eventos, cada um com início e fim. Você só assiste um evento por vez - e se for assitir, assiste **inteiro**. Trocar de sala é instantâneo. Qual o máximo de eventos que dá para assistir?

![Eventos representados como intervalos no tempo](../assets/imagens/agendamento-1.svg){ .diagrama }

Algumas estratégias possíveis são:

- Escolher o evento que começa antes primeiro

![Escolher primeiro o que começa antes falha](../assets/imagens/agendamento-2.svg){ .diagrama }

Resulta em *WA*.

- Escolher o evento mais curto primeiro

![Escolher primeiro o mais curto falha](../assets/imagens/agendamento-3.svg){ .diagrama }

Resulta em *WA* e é mais difícil de implementar.

- Escolher o evento que termina antes primeiro

![Escolher primeiro o que termina antes é ótimo](../assets/imagens/agendamento-4.svg){ .diagrama }

Resulta em *AC* e é a estratégia correta. A prova de que essa estratégia funciona é um pouco mais complexa, mas a ideia é que, ao escolher o evento que termina mais cedo, você deixa mais espaço para os próximos eventos, aumentando a chance de assistir a mais eventos no total.

```cpp
int n;                            // número de eventos
cin >> n;
vector<pair<int,int>> ev(n);      // {fim, inicio}
sort(ev.begin(), ev.end());       // o sort ordena pelo fim  
int fimAtual = -1, ans = 0;

for (int i = 0; i < n; i++) {
    int fim = ev[i].first, ini = ev[i].second;
    if (ini >= fimAtual) { fimAtual = fim; ans++; }  // cabe? pega
}
cout << ans << endl;;
```

### Quando o guloso falha: a mochila

Você tem uma mochila com capacidade $W$ e tem $N$ itens. Cada item tem um peso $w_i$ e um valor $v_i$. O objetivo é maximizar o valor total dos itens na mochila sem exceder a capacidade.

Por exemplo, $W = 4$, $N = 4$, e os itens são:

- Item 1: peso = 3, valor = 14
- Item 2: peso = 2, valor = 10
- Item 3: peso = 2, valor = 10
- Item 4: peso = 1, valor = 4

Algumas estratégias gulosas podem ser tentadas, como escolher os itens com maior valor primeiro ou os itens com menor peso primeiro. No entanto, essas estratégias não garantem uma solução ótima para o problema da mochila.

Novamente, uma abordagem de [Programação Dinâmica](../06-programacao-dinamica/fundamentos.md) é necessária para resolver o problema da mochila de forma ótima.

### Prova por AC

Muitas vezes, é extremamente difícil provar que uma estratégia gulosa leva a uma solução ótima. No entanto, se você conseguir implementar a estratégia e ela passar em todos os casos de teste, e possívelmente em outros casos de teste, você pode ter confiança de que a estratégia é correta.

Isso é conhecido como "prova por AC" (Accepted), onde a aceitação do código em todos os casos de teste serve como uma forma de validação da estratégia gulosa.

!!! cuidado "Aviso"
    Um WA pode custar caro na hora da prova, e como a prova por AC não é uma prova formal, é sempre bom tentar entender o porquê de uma estratégia gulosa funcionar ou não para um determinado problema.
