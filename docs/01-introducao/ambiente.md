# Ambiente de competição

<!-- apostila:inicio -->

Na Maratona, os computadores usam Linux, com editores como Vim, Emacs e VS Code e os compiladores das linguagens permitidas. Para C++, o compilador é o **g++** (GCC). O fluxo de trabalho de cada problema é:

1.  criar o arquivo da solução (`A.cpp`) a partir do template;

2.  salvar os exemplos do enunciado em arquivos (`A1.in`, `A1.out`, …);

3.  compilar e testar com os exemplos;

4.  enviar pelo sistema da prova (o BOCA, na Maratona).

O [Apêndice A](../a-ambiente-de-prova/index.md) traz tudo o que é preciso para esse fluxo: o template ([Código A.1](../a-ambiente-de-prova/template.md#cod-template)), as opções de compilação, um script que compila e confere todos os exemplos com um único comando ([Código A.2](../a-ambiente-de-prova/compilacao.md#cod-testar-sh)) e a configuração do editor. Para compilar e executar manualmente:

```bash
g++ -std=c++17 -O2 -Wall A.cpp -o A    # compila
./A < A1.in                            # lê a entrada do arquivo
./A < A1.in > minha.out                # e grava a saída em outro
diff -b minha.out A1.out               # compara (ignorando espaços)
```

Com o programa `make`, a compilação fica ainda mais curta: `make A` compila `A.cpp` sem digitar as opções, e um pequeno *Makefile* acrescenta atalhos para compilar em modo de depuração e conferir todos os exemplos ([Seção A.3](../a-ambiente-de-prova/make.md)).

!!! dica "Dica"

    O redirecionamento `<` faz o programa ler do arquivo como se fosse o teclado: não é preciso (nem se deve) abrir arquivos no código, a menos que o enunciado peça.

<!-- apostila:fim -->
