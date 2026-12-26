# Compilando com make

<!-- apostila:inicio -->

O programa `make`, instalado em praticamente todo Linux (inclusive nas máquinas da Maratona), evita digitar a linha de compilação inteira a cada vez. Há duas formas de usá-lo: sem configuração nenhuma, ou com um pequeno arquivo `Makefile` que acrescenta atalhos para depurar e testar.

## Sem Makefile

O `make` já sabe, por uma **regra implícita**, que um executável `A` pode ser gerado a partir de `A.cpp`, usando as opções guardadas na variável de ambiente `CXXFLAGS`. Basta definir essa variável uma vez por terminal (ou no fim do arquivo ` /.bashrc`, para valer em todos):

```bash
export CXXFLAGS="-std=c++17 -O2 -Wall -Wextra -Wshadow"
make A                # roda: g++ -std=c++17 -O2 ... A.cpp -o A
./A < A1.in
```

O `make` só recompila se `A.cpp` foi alterado depois da última compilação; caso contrário, responde `make: 'A' is up to date`. Para forçar a recompilação (por exemplo, depois de mudar as opções), use `make -B A`.

## Com um Makefile

Um `Makefile` na pasta das soluções define regras próprias. O do [Código A.3](#cod-makefile) oferece, para qualquer problema `X`:

| **Comando** | **Efeito** |
|---|---|
| `make A` | compila `A.cpp` com otimização e avisos |
| `make A.dbg` | compila em modo de depuração: sanitizers, STL verificada e `-DLOCAL` |
| `make A.run` | compila (se preciso) e confere os exemplos `A1.in`, `A2.in`, … |
| `make A.drun` | o mesmo, com a versão de depuração |
| `make clean` | apaga os executáveis e as saídas `.res` |

<a id="cod-makefile" class="ancora"></a>

```makefile title="Código A.3 · Makefile para a prova"
--8<-- "A-ambiente-de-prova/Makefile"
```

Cada regra tem a forma `alvo: dependências`, seguida das linhas de comando que geram o alvo. O símbolo `%` é um curinga: a regra `%.dbg: %.cpp` diz como gerar `A.dbg` a partir de `A.cpp`, `B.dbg` a partir de `B.cpp`, e assim por diante. Nos comandos, `$<` é a primeira dependência, `$@` é o alvo e `$*` é o trecho que casou com o curinga (`A`). A regra `%.run: %` depende do executável, então o `make` compila a solução antes de rodar os exemplos, mas só se `A.cpp` mudou.

```bash
make A.run          # compila A.cpp e confere A1.in, A2.in, ...
make A.drun         # o mesmo em modo de depuração (mostra o dbg)
make A.dbg && ./A.dbg < A1.in
make -B A CXXFLAGS="-std=c++17 -O2 -DLOCAL"   # muda as opções uma vez
```

!!! cuidado "Cuidado"

    As linhas de comando de um Makefile **precisam começar com um TAB**, não com espaços. Ao digitar a partir do papel, use a tecla Tab. Ao copiar do PDF, os TABs viram espaços e o `make` reclama com `missing separator`: na versão digital, clique no nome do arquivo no título do [Código A.3](#cod-makefile) para abrir o arquivo original.

!!! dica "Dica"

    O `Makefile` e o `testar.sh` ([Código A.2](compilacao.md#cod-testar-sh)) fazem o mesmo trabalho: na prova, prepare só o que a equipe preferir. Outros ajustes úteis: para recursões muito profundas, rode `ulimit -s unlimited` no terminal antes de executar (aumenta a pilha, como em muitos juízes); para medir o tempo de execução, use `time ./A < A1.in`.

<!-- apostila:fim -->
