---
description: Os assuntos de oito provas da Maratona SBC, de 2023 a 2026, por capítulo do guia, e o que eles dizem sobre o que treinar.
---

# O que cai na Maratona

!!! cuidado "Vai treinar com uma destas provas?"

    Faça a prova antes de ler: as tabelas entregam o assunto de cada problema. Os endereços e os editoriais estão [no fim da página](#provas).

<!-- apostila:inicio -->

Esta seção junta oito provas, de 2023 a 2026: quatro primeiras fases ($52$ problemas) e quatro Finais ($50$). Cada letra é um problema, na linha do capítulo com a teoria da *nossa* solução. Um problema que mistura dois assuntos aparece em duas linhas, e por isso os totais somam mais que $102$. A última coluna conta só os problemas de ★☆☆☆ a ★★★☆, os que a maioria das equipes tem chance de resolver.

<!-- maratona:provas -->

**O que a tabela diz.**

-   **Os fundamentos decidem a abertura.** Dos $41$ problemas de ★☆☆☆ e ★★☆☆, $25$ só pedem os Capítulos [1](../01-introducao/index.md), [2](../02-cpp-e-stl/index.md), [3](../03-tecnicas-fundamentais/index.md), [4](../04-paradigmas/index.md) e [16](../16-topicos-adicionais/index.md): leitura, STL, prefixos, busca binária, gulosos e observação.

-   **Programação dinâmica é o assunto mais frequente**, com $18$ problemas, e aparece em todas as provas. Nove deles vão até ★★★☆, tantos quanto nas técnicas fundamentais.

-   **Grafos caíram mais na primeira fase:** $10$ dos $14$, com Dijkstra em três e trilha euleriana em dois. A trilha euleriana voltou na Final de 2025.

-   **Estruturas de dados pesam mais na Final**, com $8$ problemas em $50$, contra $4$ em $52$ na primeira fase.

-   **Binomiais modulares** aparecem em quatro das oito provas. É a fórmula que mais compensa ter pronta.

-   **Fluxo, matrizes, strings e geometria** somam $16$ problemas, e $10$ deles são de ★★★★. Basta uma pessoa da equipe em cada um. A geometria aparece mais na Final: $5$ dos seus $7$ problemas.

-   **Jogos apareceram uma vez**, na Final de 2023, e sem Nim nem Grundy: bastava uma estratégia de resposta. Saibam o básico, Nim incluído, e deixem o resto para depois.

!!! cuidado "Cuidado"

    São só oito provas, e a classificação é nossa: outra solução levaria a outro capítulo. Usem a tabela para escolher por onde *começar*, e não para riscar assuntos. Um tema ausente até aqui pode cair na próxima.

## As provas de 2022 confirmam? { #2022 }

Para testar as conclusões, classificamos também as duas provas de 2022, que têm $27$ problemas e não entraram na conta acima. Os cadernos estão em <https://scorelatam.naquadah.com.br/subbr-2022/maratona.pdf> e <https://scorelatam.naquadah.com.br/latam-2022/contest.pdf>. Aqui **não programamos as soluções**: a técnica vem da leitura dos enunciados e, na Final, também do editorial. Por isso não damos nível, e sim a porcentagem das equipes brasileiras que resolveram cada problema ($540$ na primeira fase e $60$ na Final).

|  | **Primeira fase de 2022** | **Brasil** | **Cap.** | **Técnica** |
|---|---|---|---|---|
| **I** | Interceptando Informações | 98% | 1 | leitura |
| **A** | Achando os Monótonos… | 89% | 1 | laço; blocos iguais |
| **J** | Jogando 23 | 43% | 1 | simulação; casos |
| **E** | Estourando Balões | 26% | 2 | `map`; guloso |
| **D** | Deslocando Partículas | 21% | 3 | representação binária |
| **F** | Forca Multidimensional | 17% | 2 | `map` de palavras |
| **N** | Números Virados | 8% | 3 | janela deslizante; dois conjuntos |
| **H** | Habilitando a Movimentação | 7% | 7 | componentes fortemente conexas |
| **C** | Cortes a Laser | 4% | 7 | *flood fill* na grade |
| **L** | Listando Caminhos Tediosos | 2% | 8 | *small to large* |
| **B** | Brincando com Pedras | 1% | 6, 13 | Nim; DP em dígitos binários |
| **G** | Geometria Triangular | 1% | 6 | DP em árvores |
| **M** | Maratona de Amarelinha | 1% | 10, 16 | Möbius; busca binária paralela |
| **K** | Kalel, o Sapo Saltador | 0% | 12 | recorrência linear; polinômios |

|  | **Final de 2022** | **Brasil** | **Cap.** | **Técnica** |
|---|---|---|---|---|
| **D** | Daily Trips | 100% | 1 | simulação |
| **I** | Italian Calzone & Pasta Corner | 72% | 7 | BFS a partir de cada célula |
| **E** | Empty Squares | 55% | 16 | casos pequenos; observação |
| **M** | Maze in Bolt | 52% | 7 | BFS em estados |
| **A** | Asking for Money | 28% | 7 | BFS a partir de cada vértice |
| **C** | City Folding | 25% | 16 | inverter o processo |
| **H** | Horse Race | 13% | 4 | guloso |
| **K** | Kind Baker | 12% | 16 | construção; bits |
| **B** | Board Game | 10% | 6, 16 | Li Chao tree; busca binária paralela |
| **L** | Lazy Printing | 10% | 14 | guloso; períodos |
| **F** | Favorite Tree | 5% | 6, 9 | DP em árvores; emparelhamento |
| **G** | Gravitational Wave Detector | 3% | 15 | soma de Minkowski |
| **J** | Joining a Marathon | 0% | 5 | eventos no tempo; *segment tree* |

A próxima tabela compara a fração dos problemas que usa cada capítulo. Em $27$ problemas, um só já vale quase quatro pontos percentuais: diferenças pequenas não querem dizer nada.

|  | **Capítulo** | **1ª fase** | **Final** | **Total** | **2022** | **2023–2026** |
|---|---|---|---|---|---|---|
| 1 | Introdução | A I J | D | 4 | 15% | 5% |
| 2 | C++ e STL | E F | – | 2 | 7% | 6% |
| 3 | Técnicas fundamentais | D N | – | 2 | 7% | 11% |
| 4 | Paradigmas | – | H | 1 | 4% | 8% |
| 5 | Estruturas de dados | – | J | 1 | 4% | 12% |
| 6 | Programação dinâmica | B G | B F | 4 | 15% | 18% |
| 7 | Grafos | C H | A I M | 5 | 19% | 14% |
| 8 | Árvores | L | – | 1 | 4% | 5% |
| 9 | Fluxo | – | F | 1 | 4% | 3% |
| 10 | Teoria dos números | M | – | 1 | 4% | 9% |
| 11 | Combinatória | – | – | 0 | 0% | 10% |
| 12 | Matrizes e polinômios | K | – | 1 | 4% | 2% |
| 13 | Jogos | B | – | 1 | 4% | 1% |
| 14 | Strings | – | L | 1 | 4% | 4% |
| 15 | Geometria | – | G | 1 | 4% | 7% |
| 16 | Tópicos adicionais | M | B C E K | 5 | 19% | 14% |

-   **Confirmam:** os fundamentos abrem a prova. Dos $11$ problemas que pelo menos $20\%$ das equipes resolveram, $8$ só pedem os Capítulos [1](../01-introducao/index.md), [2](../02-cpp-e-stl/index.md), [3](../03-tecnicas-fundamentais/index.md), [4](../04-paradigmas/index.md) e [16](../16-topicos-adicionais/index.md). Os outros três se resolvem com BFS.

-   **Confirmam:** programação dinâmica aparece nas dez provas, e fluxo, matrizes, strings e geometria, juntos, ocupam uma fração parecida: $15\%$ em 2022 e $16\%$ depois. Em 2022, no máximo $10\%$ das equipes resolveram cada um desses quatro.

-   **Não confirmam:** grafos não são assunto só da primeira fase. Em 2022 a Final teve três e a primeira fase, dois. Treinem para as duas.

-   **Ficam em dúvida:** combinatória não apareceu em 2022, e estruturas de dados, só uma vez. Com tão poucos problemas, isso pode ser acaso. Valem as provas recentes, em que as duas são frequentes.

<!-- apostila:fim -->

## Onde estão as provas { #provas }

As oito provas da primeira tabela estão no Codeforces, com juiz automático. É preciso entrar na sua conta para abrir os links. Na tabela, cada letra leva direto ao problema.

| Ano | Primeira fase | Final Brasileira |
|---|---|---|
| 2023 | [gym 104555](https://codeforces.com/gym/104555), [editoriais](../editoriais/sbc2023/index.md) | [gym 104736](https://codeforces.com/gym/104736), [editoriais](../editoriais/final2023/index.md) |
| 2024 | [gym 105327](https://codeforces.com/gym/105327), [editoriais](../editoriais/sbc2024/index.md) | [gym 105505](https://codeforces.com/gym/105505), [editoriais](../editoriais/final2024/index.md) |
| 2025 | [gym 106073](https://codeforces.com/gym/106073), [editoriais](../editoriais/sbc2025/index.md) | [gym 106178](https://codeforces.com/gym/106178), [editoriais](../editoriais/final2025/index.md) |
| 2026 | [gym 106679](https://codeforces.com/gym/106679), [editoriais](../editoriais/sbc2026/index.md) | [gym 106849](https://codeforces.com/gym/106849), [editoriais](../editoriais/final2026/index.md) |

A Final Brasileira usa a prova do Regional Latino-Americano do ICPC, com enunciados em inglês.
