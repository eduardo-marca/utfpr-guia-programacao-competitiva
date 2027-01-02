# Conteúdo do site

O site e os livros em PDF ficam no mesmo repositório. A teoria, os códigos, as figuras e as listas são escritos uma vez só, nos livros, e o site é gerado a partir deles. Por isso ele segue a organização da apostila: os mesmos 16 capítulos, na mesma ordem e com a mesma numeração. Cada seção da apostila é uma página.

## Onde corrigir

| O que mudar | Onde |
|---|---|
| Teoria, códigos e figuras de um capítulo | `livros/capitulos/` e `livros/apendices/` |
| Exercícios de cada seção ("Para praticar esta seção") | a caixa `praticasecao` no fim da seção, em `livros/capitulos/` |
| Lista de problemas por nível, soluções da Prática Comentada e exercícios de papel | `livros/pratica/NN-capitulo/` |
| Simulados | `livros/pratica/A-listas-mistas/` |
| Provas da Maratona e "O que cai na Maratona" | `livros/pratica/B-provas-sbc/` |
| Editoriais de contests do AtCoder e do Codeforces | `livros/editoriais/` |
| Editorial de um problema da lista | `docs/editoriais/problemas/`, com o código em `codigos/editoriais/problemas/` |
| Exemplos, explicações extras e animações | a própria página, em `docs/` |
| Nível, resumo e técnicas de cada página | `docs/data/topicos.yml` |
| Problemas que só existem no site | `docs/data/problemas-site.yml` |
| Links para editoriais de fora | `docs/data/editoriais.yml` |
| Trilhas | `docs/data/trilhas.yml` e `docs/praticar/trilhas.md` |
| Animações passo a passo | `docs/javascripts/animacoes.js` |
| Cabeçalhos, índices e listas de problemas | `scripts/site_hooks.py` |
| Trilha com progresso e Meu treino | `scripts/trilhas.py` e `docs/javascripts/treino.js` |
| [Conta e sincronização](contas.md) do progresso | `docs/javascripts/conta.js` e `conta-firebase.js` |

Os livros têm regras próprias de escrita, de código e de testes. Leia `livros/INSTRUCOES.md` antes de mexer neles.

## O que vem dos livros

Em `docs/`, a página de uma seção tem o título, o que foi escrito para o site e estes dois comentários:

```markdown
<!-- apostila:inicio -->
<!-- apostila:fim -->
```

Na montagem do site, o texto da apostila entra entre eles. Não escreva nada ali. O que está **fora** dos comentários é só do site: simulações, explicações alternativas e exemplos extras, na seção `## Exemplos e detalhes`.

Quem gera o texto é este comando, rodado na raiz do repositório:

```bash
python scripts/importar.py
```

- Rode antes do primeiro `mkdocs serve` e depois de mudar algo em `livros/`. No GitHub, ele roda sozinho em cada *pull request* e em cada publicação.
- Ele precisa do `pandoc` e, para as figuras, de `pdflatex` e `pdftocairo`. Só as figuras que mudaram são desenhadas de novo. Use `--sem-figuras` para pular essa parte.
- O que ele gera não vai para o Git: a lista está no `.gitignore`.
- O GitHub usa o pandoc 3.1.3, do Ubuntu 24.04. Outra versão pode mudar um pouco a formatação no seu computador.

!!! nota "Seção nova na apostila"
    O comando acrescenta a página ao menu (`mkdocs.yml`) e a `docs/data/topicos.yml`, com nível e resumo provisórios. Confira os dois, acrescente `tecnicas` para mostrar problemas na página e inclua essas mudanças no commit: sem elas, a verificação do *pull request* falha. O mesmo vale quando o título de uma seção muda. Se uma seção sai da apostila, a página continua no site, e o comando avisa.

!!! nota "O que vem da Prática Comentada"
    - As soluções das provas da Maratona viram [editoriais](../editoriais/index.md#provas-da-maratona), uma página por problema.
    - As dos capítulos 1 a 16 também, em `docs/editoriais/pratica/`, mas só quando o problema não tem um editorial em `docs/editoriais/problemas/`. Se você escrever um ali, ele toma o lugar do que veio do livro.
    - Os exercícios de papel vão para uma [página só](../praticar/papel.md), e cada seção mostra os links dos seus.
    - A linha "Testes" de cada solução vem do primeiro comentário do `.test.cpp`, que deve começar com "Compara", "Confere" ou "Verifica".
    - Os textos que abrem os capítulos ficam só no PDF.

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

O link aparece junto do problema em todas as páginas do site. Os editoriais ficam em `docs/data/editoriais.yml`, ligados pela URL do problema, e a geração a partir dos livros não mexe nesse arquivo:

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

Os editoriais escritos para o site ficam em `docs/editoriais/problemas/`, um arquivo por problema, com o nome `juiz-código` (`cses-1646.md`, `beecrowd-2963.md`). O código fica em `codigos/editoriais/problemas/`, com o mesmo nome, e as figuras em `docs/assets/figuras/editoriais/problemas/`. A geração a partir dos livros não mexe nessas pastas. Antes de começar, veja se o problema já tem solução em `livros/pratica/`: um erro corrigido em um lugar deve ser corrigido no outro.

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

Os **Editoriais Comentados** (`livros/editoriais/`), as **provas da Maratona** (`livros/pratica/B-provas-sbc/`) e as soluções dos capítulos da Prática Comentada entram sozinhos, sem passar por esse arquivo. Um contest ou uma prova nova vira sozinha uma página em [Editoriais comentados](../editoriais/index.md).

## Mudar a trilha

Os tópicos de cada etapa ficam em `docs/data/trilhas.yml`, na ordem de estudo. Os problemas recomendados são escolhidos sozinhos: os exercícios da seção, quando ela tem, ou até três problemas da página, primeiro os essenciais e depois os mais fáceis. Se a escolha não ficar boa, liste os endereços em `problemas`, no fim do mesmo arquivo:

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

    Se o lugar deixar de existir, a animação volta para o topo da página e o `mkdocs build` avisa. Quem faz isso é `scripts/posiciona_animacoes.py`.
