# Teorema de Sprague-Grundy

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Exemplo: duas pilhas com retiradas restritas

Considere em cada pilha as retiradas `{1,3,4}`. Os Grundy values iniciais são:

| Tamanho | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Grundy | 0 | 1 | 0 | 1 | 2 | 3 | 2 | 0 |

Para pilhas de tamanhos 4 e 5, o XOR é $2\oplus3=1$, então a posição é vencedora. O alvo para a segunda pilha é $3\oplus1=2$; ela pode ir de 5 para 4 removendo uma pedra. O novo XOR é $2\oplus2=0$.

Não faça XOR dos tamanhos (`4 xor 5`) — isso seria Nim comum. Faça XOR dos Grundy numbers, que codificam as regras reais de retirada.

### Receita para problemas

1. Verifique que é um jogo imparcial, normal e sem ciclos.
2. Identifique as componentes independentes e confirme que uma jogada mexe em apenas uma delas.
3. Defina o Grundy de uma componente por `mex` dos sucessores.
4. Se uma jogada a divide em partes, use XOR dos Grundy das partes como valor do sucessor.
5. Faça XOR dos valores iniciais. Zero significa derrota com jogo perfeito.

!!! cuidado "Hipóteses do teorema"
    Sprague–Grundy não vale diretamente para jogos misère, jogos com pontuação, jogos com informação incompleta ou jogos em que uma jogada altera duas componentes. Nesses casos, use a análise específica do problema.

Para calcular os valores de cada componente, consulte Números de Grundy. Para a exceção da última jogada perdedora, siga para [Jogos Misère](variacoes.md).
