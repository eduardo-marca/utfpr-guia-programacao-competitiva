# Conteúdo do site

O site segue a organização da apostila de programação competitiva: os mesmos 16 capítulos, na mesma ordem e com a mesma numeração. Cada seção da apostila é uma página.

## Onde fica cada coisa

| Pasta ou arquivo | O que tem |
|---|---|
| `docs/NN-capitulo/` | as páginas de cada capítulo |
| `docs/a-…`, `b-…`, `c-…` | os apêndices: ambiente de prova, tabelas e glossário |
| `docs/praticar/` | trilhas de treino, lista de problemas, simulados e assuntos das provas |
| `docs/data/topicos.yml` | nível, resumo e técnicas de cada página |
| `docs/data/problemas-site.yml` | problemas que só existem no site |
| `docs/data/trilhas.yml` | tópicos e problemas de cada etapa da trilha |
| `docs/data/capitulos.yml`, `problemas.yml`, `simulados.yml`, `maratona.yml` | gerados a partir da apostila; não edite |
| `docs/data/editoriais.yml` | links para editoriais de cada problema |
| `docs/editoriais/problemas/`, `codigos/editoriais/problemas/` | editoriais escritos para o site, um por problema |
| o resto de `docs/editoriais/` e `codigos/editoriais/`, `docs/data/editoriais-comentados.yml` | gerados a partir dos Editoriais Comentados; não edite, exceto `docs/editoriais/index.md` |
| `docs/editoriais/sbcAAAA/`, `finalAAAA/`, `codigos/editoriais/` das mesmas provas, `docs/data/provas-comentadas.yml` | as provas da Maratona comentadas, geradas a partir da apostila; não edite |
| `docs/javascripts/animacoes.js` | as animações passo a passo |
| `codigos/` | os códigos da apostila, incluídos nas páginas; não edite |
| `scripts/site_hooks.py` | monta cabeçalhos, índices e listas de problemas |
| `scripts/trilhas.py`, `docs/javascripts/treino.js` | a trilha com progresso e a página Meu treino |
| `docs/javascripts/conta.js`, `conta-firebase.js` | a [conta e a sincronização](contas.md) do progresso |
| `scripts/importar_apostila.py` | traz o conteúdo da apostila para o site |

## O que vem da apostila

Em cada página, o trecho entre estes dois comentários é gerado:

```markdown
<!-- apostila:inicio -->
Teoria, códigos e figuras da apostila.
<!-- apostila:fim -->
```

!!! cuidado "Não edite entre os comentários"
    A próxima importação apaga o que for escrito ali. Achou um erro nesse trecho? Avise em uma *issue* do repositório: a correção é feita na apostila e volta para o site.

O que está **fora** dos comentários é só do site e nunca é apagado. É ali que entram simulações, explicações alternativas e exemplos extras, na seção `## Exemplos e detalhes`.

## Atualizar a partir da apostila

A atualização é automática. Quando o conteúdo da `main` da apostila muda, uma automação naquele repositório importa tudo e abre um *pull request* aqui, na branch `apostila/atualizacao`. O site só muda quando alguém revisa e faz o merge.

- Se outra mudança entrar na apostila antes do merge, o mesmo *pull request* é atualizado. O que você tiver editado nele fora dos comentários é mantido.
- Uma seção nova entra sozinha no menu e em `docs/data/topicos.yml`, com nível e resumo provisórios. Confira os dois no próprio *pull request* e, para mostrar problemas na página, acrescente `tecnicas`.
- Se uma seção sai da apostila, a página continua no site e o *pull request* avisa.

Quem tem acesso ao repositório da apostila também pode importar no próprio computador, com os dois repositórios na mesma pasta:

```bash
python scripts/importar_apostila.py ../Apostila-Maratona
```

O comando precisa de `pandoc`, `pdflatex` e `pdftocairo`. Use `--sem-figuras` para pular as figuras. Depois, rode `mkdocs serve` e revise a diferença com `git diff`. A automação usa o pandoc 3.1.3, do Ubuntu 24.04; outra versão pode mudar a formatação de páginas que não foram alteradas.

!!! nota "O que não vai para o site"
    As soluções comentadas do livro de exercícios ficam só no PDF, menos as das provas da Maratona, que viram [editoriais](../editoriais/index.md#provas-da-maratona). Do resto, o site traz os nomes, os links, os níveis e as técnicas dos problemas, os simulados com o gabarito (só técnica e nível) e a seção "O que cai na Maratona".

    Quando uma prova nova entra na tabela de "O que cai na Maratona", acrescente o endereço dela no Codeforces em `PROVAS`, em `scripts/site_hooks.py`, e na tabela do fim da página, com o link dos editoriais.

## Acrescentar um problema

Coloque o problema em `docs/data/problemas-site.yml`, na página em que ele deve aparecer:

```yaml
05-estruturas-de-dados/dsu:
  - nome: Road Construction
    url: https://cses.fi/problemset/task/1676
    juiz: CSES 1676
    nivel: 2
    tecnica: DSU com tamanho dos conjuntos
    objetivo: Manter o número de componentes e o tamanho da maior.
```

Se o problema já está na lista da apostila, bastam `url` e `objetivo`: o objetivo aparece junto dos dados que já existem.

| `nivel` | Dificuldade | Referência no Codeforces |
|---|---|---|
| 1 | Iniciante | até 1200 |
| 2 | Fácil | 1300 a 1600 |
| 3 | Médio | 1700 a 2000 |
| 4 | Difícil | 2100 ou mais |

## Acrescentar um editorial

O link aparece junto do problema em todas as páginas do site. Os editoriais ficam em `docs/data/editoriais.yml`, ligados pela URL do problema, e a importação da apostila não mexe nesse arquivo:

```yaml
https://cses.fi/problemset/task/1676:
  - url: https://usaco.guide/problems/cses-1676-road-construction/solution
    fonte: USACO Guide
    idioma: en
```

- Abra o link antes e confira se ele explica **aquele** problema. Só o código, sem explicação, não ajuda quem travou.
- Prefira, nesta ordem: um texto bem explicado em português, o editorial oficial e o de outra fonte. Um problema pode ter mais de um.
- `idioma` é `pt`, `en`, `es`, `ru` ou `ja`.
- Para um texto que está no próprio site, troque `url` por `pagina`, com o caminho dentro de `docs/` e sem `.md`.

### Escrever um editorial

Os editoriais escritos para o site ficam em `docs/editoriais/problemas/`, um arquivo por problema, com o nome `juiz-código` (`cses-1646.md`, `beecrowd-2963.md`). O código fica em `codigos/editoriais/problemas/`, com o mesmo nome, e as figuras em `docs/assets/figuras/editoriais/problemas/`. Nenhuma importação mexe nessas pastas.

Copie um dos que já existem e troque o conteúdo. O começo do arquivo diz de que problema ele trata:

```markdown
---
title: "Static Range Sum Queries"
description: "Editorial em português de Static Range Sum Queries, do CSES."
problema: https://cses.fi/problemset/task/1646
---

# Static Range Sum Queries

<!-- editorial:problema -->
```

O problema precisa estar na lista do site: dela vêm o nível, a técnica e o nome do juiz. O link aparece sozinho em todas as páginas em que o problema está, sem mexer em `editoriais.yml`.

- Escreva para quem já programa em C++ e travou: mostre como chegar à ideia, por que a tentativa ingênua falha e por que a solução está correta.
- Siga a ordem dos outros: enunciado resumido com os limites, duas ou três dicas, solução com um exemplo passo a passo, complexidade, código, erros comuns, a página do guia que ensina a técnica e o que foi testado.
- Resuma o enunciado com as suas palavras e confira os limites na página do problema ou no caderno da prova. Não copie nem traduza outros editoriais; se consultar um, dê o crédito e o link.
- Teste o código nos exemplos oficiais e, quando der, contra uma força bruta. Só diga que passou no juiz se você enviou.

Os **Editoriais Comentados** entram sozinhos, sem passar por esse arquivo. Eles vêm de outro repositório, e quem tem acesso atualiza com:

```bash
python scripts/importar_editoriais.py ../Editoriais-Comentados ../Apostila-Maratona
```

Correções nesses textos são feitas no repositório de origem.

As **provas da Maratona** vêm da apostila, junto com o resto do conteúdo dela. Uma prova nova no apêndice de provas do livro de exercícios vira sozinha uma página em [Editoriais comentados](../editoriais/index.md#provas-da-maratona).

## Mudar a trilha

Os tópicos de cada etapa ficam em `docs/data/trilhas.yml`, na ordem de estudo. Os problemas recomendados são escolhidos sozinhos: até três por página, primeiro os essenciais e depois os mais fáceis. Se a escolha não ficar boa, liste os endereços em `problemas`, no fim do mesmo arquivo:

```yaml
problemas:
  05-estruturas-de-dados/dsu:
  - https://cses.fi/problemset/task/1676  # Road Construction
```

O problema precisa estar na lista do site. O texto de cada etapa fica em `docs/praticar/trilhas.md`.

## Criar uma página

Use uma página nova só quando o assunto não couber em uma seção que já existe:

1. Crie `docs/NN-capitulo/nome.md`, começando por `# Título`.
2. Acrescente a página em `docs/data/topicos.yml`, com `nivel` (`essencial`, `importante` ou `avancado`) e `resumo`.
3. Acrescente a página ao menu, em `mkdocs.yml`.

Explique na ordem da apostila: um problema concreto, a ideia principal, o funcionamento, a complexidade, o código, um exemplo e as armadilhas. Os códigos são em C++17 e usam as abreviações do [template](../a-ambiente-de-prova/index.md) (`ll`, `vi`, `all`, `sz`).

## Figuras e animações

- Prefira SVG com fundo transparente e traço preto. No modo escuro, a classe `diagrama` inverte as cores:

    ```markdown
    ![Grafo com quatro vértices](../assets/imagens/simple.svg){ .diagrama }
    ```

- Descreva a figura no texto alternativo, para quem usa leitor de tela.
- Não use só a cor para diferenciar elementos.
- Para mostrar uma animação, escreva `<!-- animacao:NOME -->`, com o nome dela em `docs/javascripts/animacoes.js`. Cada animação é uma lista de passos, cada um com um desenho e uma frase.
- Para que ela apareça no meio do texto da apostila, junto da explicação, escreva o comentário logo depois do título e diga antes de que lugar ela entra. Pode ser o `id` de um código ou figura, ou o começo de uma linha entre aspas:

    ```markdown
    <!-- animacao:prim antes:cod-prim -->
    <!-- animacao:trie antes:"## Trie binária" -->
    ```

    O comentário fica fora do trecho importado, então a importação não o apaga. Se o lugar deixar de existir, a animação volta para o topo da página e o `mkdocs build` avisa. Quem faz isso é `scripts/posiciona_animacoes.py`.
