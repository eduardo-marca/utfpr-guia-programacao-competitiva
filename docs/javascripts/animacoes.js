/*
 * Animações passo a passo dos algoritmos.
 *
 * Numa página, <!-- animacao:bfs --> vira um quadro com a animação "bfs".
 * Cada entrada de ANIMACOES tem um título e uma função que devolve a lista de
 * passos; cada passo é { desenho: "<svg...>", texto: "o que aconteceu" }.
 * As cores vêm do CSS: classes "ativo", "feito", "fora" e "alvo".
 */
(() => {
  const esc = (s) => String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;");
  const svg = (l, a, dentro) => `<svg viewBox="0 0 ${l} ${a}" role="img" aria-hidden="true">${dentro}</svg>`;
  const texto = (x, y, t, classe = "") => `<text x="${x}" y="${y}" class="${classe}">${esc(t)}</text>`;

  /* Linha de células; classe(i) pinta cada uma. */
  const vetor = (valores, y, { classe = () => "", x = 10, w = 44, indices = true, nome = "" } = {}) =>
    (nome ? texto(x, y - 8, nome, "rotulo esquerda") : "") +
    valores
      .map((v, i) => {
        const cx = x + i * w;
        return (
          `<g class="celula ${classe(i)}"><rect x="${cx}" y="${y}" width="${w}" height="36"/>` +
          texto(cx + w / 2, y + 23, v) +
          "</g>" +
          (indices ? texto(cx + w / 2, y + 50, i, "rotulo") : "")
        );
      })
      .join("");

  const seta = (x, y, t) => `<path class="seta" d="M${x} ${y}v-12m-4 5l4-5 4 5"/>` + texto(x, y + 14, t, "rotulo forte");

  /* Grafo: nos = [[x, y]], arestas = [[u, v, peso]]. */
  const grafo = (nos, arestas, { no = () => "", aresta = () => "", rotulo = () => "", dirigido = false, nome = (i) => i } = {}) => {
    const linhas = arestas
      .map(([u, v, p], i) => {
        const [x1, y1] = nos[u];
        const [x2, y2] = nos[v];
        const d = Math.hypot(x2 - x1, y2 - y1);
        const ux = (x2 - x1) / d;
        const uy = (y2 - y1) / d;
        const fx = x2 - ux * 18;
        const fy = y2 - uy * 18;
        const ponta = dirigido
          ? `<path class="ponta" d="M${fx} ${fy}L${fx - ux * 9 - uy * 5} ${fy - uy * 9 + ux * 5}L${fx - ux * 9 + uy * 5} ${fy - uy * 9 - ux * 5}z"/>`
          : "";
        const peso =
          p === undefined ? "" : `<circle class="fundo" cx="${(x1 + x2) / 2}" cy="${(y1 + y2) / 2}" r="10"/>` + texto((x1 + x2) / 2, (y1 + y2) / 2 + 4, p, "rotulo forte");
        return `<g class="aresta ${aresta(i)}"><line x1="${x1}" y1="${y1}" x2="${dirigido ? fx - ux * 6 : x2}" y2="${dirigido ? fy - uy * 6 : y2}"/>${ponta}${peso}</g>`;
      })
      .join("");
    const pontos = nos
      .map(([x, y], i) => `<g class="no ${no(i)}"><circle cx="${x}" cy="${y}" r="17"/>${texto(x, y + 5, nome(i))}</g>` + texto(x, y > 130 ? y + 31 : y - 23, rotulo(i), "rotulo forte"))
      .join("");
    return linhas + pontos;
  };

  const REDE = [[50, 100], [160, 45], [160, 155], [280, 45], [280, 155], [390, 100]];
  const LIGACOES = [[0, 1], [0, 2], [1, 3], [1, 4], [2, 4], [3, 5], [4, 5]];
  const vizinhos = (n, arestas, dirigido = false) => {
    const adj = Array.from({ length: n }, () => []);
    arestas.forEach(([u, v, p], i) => {
      adj[u].push([v, p, i]);
      if (!dirigido) adj[v].push([u, p, i]);
    });
    return adj;
  };

  const ANIMACOES = {
    "busca-binaria": {
      titulo: "Busca binária: procurando o 23",
      passos() {
        const a = [2, 5, 8, 12, 16, 23, 38, 56, 72, 91];
        const x = 23;
        const passos = [];
        let l = 0;
        let r = a.length - 1;
        const quadro = (m, t, achou) =>
          passos.push({
            desenho: svg(460, 110, vetor(a, 10, { classe: (i) => (i < l || i > r ? "fora" : i === m ? (achou ? "feito" : "ativo") : "") }) + seta(10 + l * 44 + 14, 88, "l") + seta(10 + r * 44 + 30, 88, "r")),
            texto: t,
          });
        quadro(-1, `O vetor está ordenado. O ${x}, se existir, está entre l = ${l} e r = ${r}.`);
        while (l <= r) {
          const m = (l + r) >> 1;
          if (a[m] === x) {
            quadro(m, `a[${m}] = ${a[m]}: encontrado, com ${passos.length} comparações em vez de até ${a.length}.`, true);
            break;
          }
          quadro(m, `O meio é a[${m}] = ${a[m]}, ${a[m] < x ? "menor" : "maior"} que ${x}: tudo ${a[m] < x ? "à esquerda" : "à direita"} dele sai da busca.`);
          if (a[m] < x) l = m + 1;
          else r = m - 1;
        }
        return passos;
      },
    },

    janela: {
      titulo: "Janela deslizante: maior trecho sem repetição",
      passos() {
        const a = [1, 3, 2, 3, 4, 2, 5, 1];
        const passos = [];
        const qtd = {};
        let l = 0;
        let melhor = [0, -1];
        const quadro = (r, t, dup) =>
          passos.push({
            desenho: svg(372, 110, vetor(a, 10, { classe: (i) => (dup !== undefined && i >= l && i <= r && a[i] === dup ? "alvo" : i >= l && i <= r ? "ativo" : "fora") }) + (r >= 0 ? seta(10 + l * 44 + 14, 88, "l") + seta(10 + r * 44 + 30, 88, "r") : "")),
            texto: t,
          });
        quadro(-1, "Queremos o maior trecho contíguo em que nenhum valor se repete.");
        for (let r = 0; r < a.length; r++) {
          qtd[a[r]] = (qtd[a[r]] || 0) + 1;
          if (qtd[a[r]] > 1) {
            quadro(r, `Entra a[${r}] = ${a[r]}, que já estava na janela. O início precisa avançar.`, a[r]);
            while (qtd[a[r]] > 1) qtd[a[l++]]--;
          }
          if (r - l > melhor[1] - melhor[0]) melhor = [l, r];
          quadro(r, `Janela válida de l = ${l} a r = ${r}, com ${r - l + 1} ${r === l ? "elemento" : "elementos"}. Melhor até agora: ${melhor[1] - melhor[0] + 1}.`);
        }
        return passos;
      },
    },

    monotonica: {
      titulo: "Pilha monotônica: o menor anterior",
      passos() {
        const a = [3, 1, 4, 1, 5, 2];
        const passos = [];
        const pilha = [];
        const resp = a.map(() => "");
        const quadro = (i, t, saindo = -1) =>
          passos.push({
            desenho: svg(300, 220, vetor(a, 22, { nome: "vetor a", classe: (k) => (k === i ? "ativo" : k === saindo ? "alvo" : pilha.includes(k) ? "feito" : "") }) + vetor(pilha.map((k) => a[k]), 102, { nome: "pilha (topo à direita)", indices: false, classe: (k) => (pilha[k] === saindo ? "alvo" : "feito") }) + vetor(resp, 170, { nome: "posição do menor anterior", indices: false })),
            texto: t,
          });
        quadro(-1, "Para cada posição, queremos o elemento menor mais próximo à esquerda.");
        a.forEach((v, i) => {
          while (pilha.length && a[pilha[pilha.length - 1]] >= v) {
            const topo = pilha[pilha.length - 1];
            quadro(i, `a[${topo}] = ${a[topo]} não é menor que ${v}. Ele nunca mais será resposta: sai da pilha.`, topo);
            pilha.pop();
          }
          resp[i] = pilha.length ? pilha[pilha.length - 1] : -1;
          pilha.push(i);
          quadro(i, resp[i] < 0 ? `A pilha ficou vazia: a[${i}] = ${v} não tem menor anterior (−1). Empilha.` : `O topo é a[${resp[i]}] = ${a[resp[i]]}, menor que ${v}: é a resposta de ${i}. Empilha.`);
        });
        return passos;
      },
    },

    dsu: {
      titulo: "DSU: união por tamanho e compressão de caminho",
      passos() {
        const n = 7;
        const pai = [...Array(n).keys()];
        const tam = Array(n).fill(1);
        const passos = [];
        const desenha = (ativos = []) => {
          const filhos = pai.map(() => []);
          pai.forEach((p, i) => p !== i && filhos[p].push(i));
          const pos = [];
          let x = 34;
          const coloca = (v, prof) => {
            const ini = x;
            if (!filhos[v].length) x += 56;
            filhos[v].forEach((f) => coloca(f, prof + 1));
            pos[v] = [(ini + x - 56) / 2, 40 + prof * 58];
          };
          pai.forEach((p, i) => p === i && coloca(i, 0));
          const ar = pai.map((p, i) => [i, p]).filter(([i, p]) => i !== p);
          return svg(400, 185, grafo(pos, ar, { dirigido: true, no: (i) => (ativos.includes(i) ? "ativo" : pai[i] === i ? "feito" : "") }));
        };
        const raiz = (v) => (pai[v] === v ? v : raiz(pai[v]));
        passos.push({ desenho: desenha(), texto: "No começo, cada elemento é a raiz do próprio conjunto." });
        [[0, 1], [2, 3], [0, 2], [4, 5], [4, 6], [5, 3]].forEach(([a, b]) => {
          let ra = raiz(a);
          let rb = raiz(b);
          if (tam[ra] < tam[rb]) [ra, rb] = [rb, ra];
          pai[rb] = ra;
          tam[ra] += tam[rb];
          passos.push({ desenho: desenha([a, b]), texto: `unir(${a}, ${b}): a raiz ${rb} passa a apontar para ${ra}. O conjunto fica com ${tam[ra]} elementos.` });
        });
        const v = 6;
        const caminho = [];
        for (let u = v; pai[u] !== u; u = pai[u]) caminho.push(u);
        const r = raiz(v);
        passos.push({ desenho: desenha([...caminho, r]), texto: `find(${v}): sobe por ${caminho.join(", ")} até a raiz ${r}.` });
        caminho.forEach((u) => (pai[u] = r));
        passos.push({ desenho: desenha([v]), texto: "Compressão de caminho: todos os visitados passam a apontar direto para a raiz." });
        return passos;
      },
    },

    segtree: {
      titulo: "Segment tree: soma do intervalo [2, 6]",
      passos() {
        const a = [5, 3, 8, 6, 2, 7, 4, 1];
        const [ql, qr] = [2, 6];
        const nos = [];
        const monta = (v, l, r, prof) => {
          const no = { v, l, r, prof };
          nos[v] = no;
          if (l === r) return (no.s = a[l]);
          const m = (l + r) >> 1;
          return (no.s = monta(2 * v, l, m, prof + 1) + monta(2 * v + 1, m + 1, r, prof + 1));
        };
        monta(1, 0, 7, 0);
        const estado = {};
        const pos = (no) => [((no.l + no.r + 1) / 2) * 56 + 6, 24 + no.prof * 62];
        const desenha = () => {
          let d = "";
          nos.forEach((no) => {
            const [x, y] = pos(no);
            [2 * no.v, 2 * no.v + 1].forEach((f) => {
              if (!nos[f]) return;
              const [fx, fy] = pos(nos[f]);
              d += `<g class="aresta"><line x1="${x}" y1="${y + 14}" x2="${fx}" y2="${fy - 14}"/></g>`;
            });
          });
          nos.forEach((no) => {
            const [x, y] = pos(no);
            d += `<g class="celula ${estado[no.v] || ""}"><rect x="${x - 23}" y="${y - 14}" width="46" height="28" rx="4"/>${texto(x, y + 5, no.s)}</g>` + texto(x, y + 27, no.l === no.r ? no.l : `${no.l}..${no.r}`, "rotulo contorno");
          });
          return svg(460, 246, d);
        };
        const passos = [{ desenho: desenha(), texto: "Cada nó guarda a soma do seu intervalo (embaixo). A consulta começa na raiz." }];
        let soma = 0;
        const consulta = (v) => {
          const { l, r, s } = nos[v];
          if (r < ql || qr < l) {
            estado[v] = "fora";
            passos.push({ desenho: desenha(), texto: `[${l}, ${r}] não toca em [${ql}, ${qr}]: contribui com 0.` });
          } else if (ql <= l && r <= qr) {
            estado[v] = "feito";
            soma += s;
            passos.push({ desenho: desenha(), texto: `[${l}, ${r}] está todo dentro da consulta: usa a soma pronta, ${s}. Total: ${soma}.` });
          } else {
            estado[v] = "ativo";
            passos.push({ desenho: desenha(), texto: `[${l}, ${r}] só cobre parte da consulta: desce para os dois filhos.` });
            consulta(2 * v);
            consulta(2 * v + 1);
          }
        };
        consulta(1);
        passos.push({ desenho: desenha(), texto: `Resposta: ${soma}. Os nós verdes cobrem exatamente [${ql}, ${qr}], sem somar elemento por elemento.` });
        return passos;
      },
    },

    fenwick: {
      titulo: "Fenwick: soma do prefixo até 7 e atualização em 3",
      passos() {
        const a = [0, 2, 1, 4, 3, 5, 2, 6, 1];
        const n = 8;
        const t = Array(n + 1).fill(0);
        for (let i = 1; i <= n; i++) for (let j = i; j <= n; j += j & -j) t[j] += a[i];
        const passos = [];
        const x0 = 20;
        const w = 50;
        const desenha = (marca) => {
          let d = "";
          for (let i = 1; i <= n; i++) {
            const tam = i & -i;
            const y = 20 + Math.log2(tam) * 36;
            d += `<g class="celula ${marca[i] || ""}"><rect x="${x0 + (i - tam) * w + 2}" y="${y}" width="${tam * w - 4}" height="28" rx="4"/>${texto(x0 + (i - tam / 2) * w, y + 19, tam === 1 ? `t[${i}]=${t[i]}` : `t[${i}] = ${t[i]}`, tam === 1 ? "miudo" : "")}</g>`;
          }
          for (let i = 1; i <= n; i++) d += texto(x0 + (i - 0.5) * w, 184, a[i], "forte") + texto(x0 + (i - 0.5) * w, 202, i, "rotulo");
          return svg(440, 210, d);
        };
        const marca = {};
        passos.push({ desenho: desenha(marca), texto: "t[i] guarda a soma dos últimos (i & −i) elementos até i. Embaixo, o vetor original." });
        let s = 0;
        for (let i = 7; i > 0; i -= i & -i) {
          s += t[i];
          marca[i] = "feito";
          passos.push({ desenho: desenha(marca), texto: `Soma t[${i}] = ${t[i]}; total ${s}. Tira o último bit 1 de ${i} (${i.toString(2)}₂): vai para ${i - (i & -i)}.` });
        }
        passos.push({ desenho: desenha(marca), texto: `Chegou a 0: a soma dos 7 primeiros é ${s}, com 3 parcelas.` });
        const m2 = {};
        a[3] += 5;
        for (let i = 3; i <= n; i += i & -i) {
          t[i] += 5;
          m2[i] = "ativo";
          passos.push({ desenho: desenha(m2), texto: `Somar 5 na posição 3: atualiza t[${i}]. Soma o último bit 1: ${i + (i & -i) > n ? "passou de 8, terminou." : `vai para ${i + (i & -i)}.`}` });
        }
        return passos;
      },
    },

    bfs: {
      titulo: "BFS a partir do vértice 0",
      passos() {
        const adj = vizinhos(6, LIGACOES);
        const dist = Array(6).fill(-1);
        const usadas = new Set();
        const passos = [];
        const fila = [0];
        dist[0] = 0;
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 262, grafo(REDE, LIGACOES, { no: (i) => (i === u ? "ativo" : fila.includes(i) ? "alvo" : dist[i] >= 0 ? "feito" : ""), aresta: (i) => (usadas.has(i) ? "feito" : ""), rotulo: (i) => (dist[i] >= 0 ? `d = ${dist[i]}` : "") }) + vetor(fila, 216, { nome: "fila (sai pela esquerda)", indices: false, classe: () => "alvo" })),
            texto: t,
          });
        quadro(-1, "A origem entra na fila com distância 0.");
        while (fila.length) {
          const u = fila.shift();
          const novos = [];
          adj[u].forEach(([v, , i]) => {
            if (dist[v] >= 0) return;
            dist[v] = dist[u] + 1;
            usadas.add(i);
            fila.push(v);
            novos.push(v);
          });
          quadro(u, `Sai ${u} da fila. ${novos.length ? `Entram os vizinhos novos: ${novos.join(" e ")}, com distância ${dist[u] + 1}.` : "Todos os vizinhos já foram visitados."}`);
        }
        quadro(-1, "Fila vazia. As arestas destacadas formam a árvore de caminhos mínimos.");
        return passos;
      },
    },

    dfs: {
      titulo: "DFS a partir do vértice 0",
      passos() {
        const adj = vizinhos(6, LIGACOES);
        const visto = Array(6).fill(false);
        const pilha = [];
        const usadas = new Set();
        const passos = [];
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 262, grafo(REDE, LIGACOES, { no: (i) => (i === u ? "ativo" : pilha.includes(i) ? "alvo" : visto[i] ? "feito" : ""), aresta: (i) => (usadas.has(i) ? "feito" : "") }) + vetor(pilha, 216, { nome: "pilha de chamadas", indices: false, classe: () => "alvo" })),
            texto: t,
          });
        const dfs = (u) => {
          visto[u] = true;
          pilha.push(u);
          quadro(u, `Entra em ${u} e procura um vizinho ainda não visitado.`);
          adj[u].forEach(([v, , i]) => {
            if (visto[v]) return;
            usadas.add(i);
            dfs(v);
          });
          pilha.pop();
          quadro(pilha[pilha.length - 1] ?? -1, pilha.length ? `${u} não tem mais vizinhos novos: volta para ${pilha[pilha.length - 1]}.` : `${u} terminou: todos os vértices alcançáveis foram visitados.`);
        };
        dfs(0);
        return passos;
      },
    },

    topologica: {
      titulo: "Ordenação topológica com o algoritmo de Kahn",
      passos() {
        const nos = [[50, 50], [50, 150], [170, 100], [290, 50], [290, 150], [390, 100]];
        const ar = [[0, 2], [1, 2], [2, 3], [2, 4], [0, 3], [3, 5], [4, 5]];
        const adj = vizinhos(6, ar, true);
        const grau = Array(6).fill(0);
        ar.forEach(([, v]) => grau[v]++);
        const ordem = [];
        const tirada = new Set();
        const fila = [0, 1];
        const passos = [];
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 258, grafo(nos, ar, { dirigido: true, no: (i) => (i === u ? "ativo" : fila.includes(i) ? "alvo" : ordem.includes(i) ? "feito" : ""), aresta: (i) => (tirada.has(i) ? "fora" : ""), rotulo: (i) => (ordem.includes(i) ? "" : `grau ${grau[i]}`) }) + vetor(ordem, 212, { nome: "ordem", indices: false, classe: () => "feito" })),
            texto: t,
          });
        quadro(-1, "Os vértices 0 e 1 têm grau de entrada 0: nenhuma tarefa precisa vir antes deles.");
        while (fila.length) {
          const u = fila.shift();
          ordem.push(u);
          const livres = [];
          adj[u].forEach(([v, , i]) => {
            tirada.add(i);
            if (--grau[v] === 0) {
              fila.push(v);
              livres.push(v);
            }
          });
          quadro(u, `${u} entra na ordem e as suas arestas somem. ${livres.length ? `Grau 0 agora: ${livres.join(" e ")}.` : "Nenhum vértice novo ficou com grau 0."}`);
        }
        quadro(-1, "Todos os 6 vértices saíram, então o grafo não tem ciclo e a ordem é válida.");
        return passos;
      },
    },

    dijkstra: {
      titulo: "Dijkstra a partir do vértice 0",
      passos() {
        const nos = [[50, 110], [170, 50], [170, 170], [290, 110], [395, 110]];
        const ar = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [3, 4, 3]];
        const adj = vizinhos(5, ar);
        const d = [0, Infinity, Infinity, Infinity, Infinity];
        const pai = Array(5).fill(-1);
        const fechado = Array(5).fill(false);
        const passos = [];
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 210, grafo(nos, ar, { no: (i) => (i === u ? "ativo" : fechado[i] ? "feito" : d[i] < Infinity ? "alvo" : ""), aresta: (i) => (pai.includes(i) ? "feito" : ""), rotulo: (i) => (d[i] < Infinity ? `d = ${d[i]}` : "d = ∞") })),
            texto: t,
          });
        quadro(-1, "Só a origem tem distância conhecida: 0. As outras começam em infinito.");
        for (;;) {
          let u = -1;
          d.forEach((x, i) => !fechado[i] && x < Infinity && (u < 0 || x < d[u]) && (u = i));
          if (u < 0) break;
          fechado[u] = true;
          const m = [];
          adj[u].forEach(([v, p, i]) => {
            if (d[u] + p < d[v]) {
              m.push(`d[${v}] = ${d[u]} + ${p} = ${d[u] + p}${d[v] < Infinity ? ` (era ${d[v]})` : ""}`);
              d[v] = d[u] + p;
              pai[v] = i;
            }
          });
          quadro(u, `${u} é o aberto mais próximo: d = ${d[u]} é definitivo. ${m.length ? `Melhora: ${m.join("; ")}.` : "Nada melhora."}`);
        }
        quadro(-1, "Pronto. As arestas destacadas formam a árvore de caminhos mínimos.");
        return passos;
      },
    },

    kruskal: {
      titulo: "Kruskal: as arestas da mais leve para a mais pesada",
      passos() {
        const pesos = [4, 1, 3, 2, 6, 5, 7];
        const ar = LIGACOES.map(([u, v], i) => [u, v, pesos[i]]);
        const pai = [...Array(6).keys()];
        const raiz = (v) => (pai[v] === v ? v : raiz(pai[v]));
        const estado = {};
        const passos = [];
        const quadro = (t) => passos.push({ desenho: svg(440, 200, grafo(REDE, ar, { aresta: (i) => estado[i] || "" })), texto: t });
        quadro("Ordenamos as arestas por peso e tentamos incluir uma de cada vez.");
        let total = 0;
        ar.map((_, i) => i)
          .sort((a, b) => pesos[a] - pesos[b])
          .forEach((i) => {
            const [u, v, p] = ar[i];
            if (raiz(u) !== raiz(v)) {
              pai[raiz(u)] = raiz(v);
              estado[i] = "feito";
              total += p;
              quadro(`Aresta ${u}–${v}, peso ${p}: liga duas componentes, entra. Custo ${total}.`);
            } else {
              estado[i] = "fora";
              quadro(`Aresta ${u}–${v}, peso ${p}: ${u} e ${v} já estão ligados, formaria um ciclo. Fica de fora.`);
            }
          });
        quadro(`Árvore geradora mínima com 5 arestas e custo ${total}.`);
        return passos;
      },
    },

    mochila: {
      titulo: "Mochila 0/1 com capacidade 6",
      passos() {
        const itens = [[1, 3], [2, 4], [3, 8], [4, 9]];
        const W = 6;
        const dp = [Array(W + 1).fill(0), ...itens.map(() => Array(W + 1).fill(""))];
        const w = 44;
        const passos = [];
        const quadro = (t, i, c, orig = []) => {
          let d = "";
          for (let j = 0; j <= W; j++) d += texto(132 + j * w, 16, j, "rotulo");
          dp.forEach((linha, k) => {
            d += texto(4, 44 + k * 34, k ? `peso ${itens[k - 1][0]}, valor ${itens[k - 1][1]}` : "nenhum item", "rotulo esquerda");
            linha.forEach((v, j) => {
              const cl = k === i && j === c ? "ativo" : orig.some(([a, b]) => a === k && b === j) ? "alvo" : "";
              d += `<g class="celula ${cl}"><rect x="${110 + j * w}" y="${24 + k * 34}" width="${w}" height="34"/>${texto(132 + j * w, 46 + k * 34, v)}</g>`;
            });
          });
          passos.push({ desenho: svg(424, 200, d), texto: t });
        };
        quadro("Linhas: itens já considerados. Colunas: capacidade. Sem itens, o valor é 0.");
        itens.forEach(([p, v], k) => {
          const i = k + 1;
          for (let c = 0; c <= W; c++) {
            const sem = dp[i - 1][c];
            if (c < p) {
              dp[i][c] = sem;
              if (c === p - 1) quadro(`Item de peso ${p}: não cabe em capacidade menor que ${p}. Copia a linha de cima.`, i, c, [[i - 1, c]]);
              continue;
            }
            const com = dp[i - 1][c - p] + v;
            dp[i][c] = Math.max(sem, com);
            quadro(`Capacidade ${c}: sem o item, ${sem}; com ele, ${dp[i - 1][c - p]} + ${v} = ${com}. Fica ${dp[i][c]}.`, i, c, [[i - 1, c], [i - 1, c - p]]);
          }
        });
        quadro(`O melhor valor com capacidade ${W} é ${dp[itens.length][W]}.`, itens.length, W);
        return passos;
      },
    },

    kmp: {
      titulo: "KMP: buscando ababc em ababcabababc",
      passos() {
        const t = [..."ababcabababc"];
        const p = [..."ababc"];
        const pi = [0, 0, 1, 2, 0];
        const passos = [];
        const w = 34;
        const quadro = (i, k, txt, tipo) =>
          passos.push({
            desenho: svg(430, 130, vetor(t, 10, { w, classe: (j) => (j === i ? tipo : j >= i - k && j < i ? "feito" : "") }) + vetor(p, 82, { w, x: 10 + (i - k) * w, indices: false, classe: (j) => (j < k ? "feito" : j === k ? tipo : "") })),
            texto: txt,
          });
        let k = 0;
        for (let i = 0; i < t.length; i++) {
          while (k && t[i] !== p[k]) {
            quadro(i, k, `t[${i}] = ${t[i]} não é ${p[k]}. Dos ${k} caracteres casados, os ${pi[k - 1]} últimos também são o começo do padrão: ele desliza e o texto não volta.`, "alvo");
            k = pi[k - 1];
          }
          if (t[i] === p[k]) {
            quadro(i, k, `t[${i}] = ${t[i]} casa com p[${k}]. São ${k + 1} de ${p.length}.`, "ativo");
            k++;
          } else quadro(i, k, `t[${i}] = ${t[i]} não é ${p[0]}, e nada estava casado: segue para o próximo.`, "alvo");
          if (k === p.length) {
            passos[passos.length - 1].texto = `Todos os ${p.length} casaram: ocorrência na posição ${i - k + 1}.`;
            k = pi[k - 1];
          }
        }
        return passos;
      },
    },

    crivo: {
      titulo: "Crivo de Eratóstenes até 50",
      passos() {
        const n = 50;
        const estado = Array(n + 1).fill("");
        estado[1] = "fora";
        const passos = [];
        const quadro = (t) => {
          let d = "";
          for (let i = 1; i <= n; i++) {
            const x = 6 + ((i - 1) % 10) * 42;
            const y = 6 + Math.floor((i - 1) / 10) * 34;
            d += `<g class="celula ${estado[i]}"><rect x="${x}" y="${y}" width="38" height="30" rx="4"/>${texto(x + 19, y + 20, i)}</g>`;
          }
          passos.push({ desenho: svg(430, 180, d), texto: t });
        };
        quadro("Todos começam como candidatos a primo, menos o 1.");
        for (let p = 2; p * p <= n; p++) {
          if (estado[p] === "fora") continue;
          estado[p] = "feito";
          const novos = [];
          for (let m = p * p; m <= n; m += p) {
            if (estado[m] !== "fora") novos.push(m);
            estado[m] = "alvo";
          }
          quadro(`${p} é primo. Risca os múltiplos a partir de ${p}² = ${p * p}; ${novos.length} ainda não estavam riscados.`);
          for (let m = p * p; m <= n; m += p) estado[m] = "fora";
        }
        for (let i = 2; i <= n; i++) if (!estado[i]) estado[i] = "feito";
        quadro(`O próximo seria 11, e 11² já passa de ${n}: quem sobrou é primo. São ${estado.filter((e) => e === "feito").length}.`);
        return passos;
      },
    },

    fecho: {
      titulo: "Fecho convexo: a parte de baixo, com o algoritmo de Andrew",
      passos() {
        const pts = [[40, 150], [90, 60], [130, 185], [180, 110], [230, 200], [290, 90], [330, 170], [390, 120]];
        const pilha = [];
        const passos = [];
        const quadro = (atual, t, sai = -1) => {
          const cam = pilha.map((i) => pts[i].join(",")).join(" ");
          const tent = atual >= 0 && pilha.length ? `<line class="tentativa" x1="${pts[pilha[pilha.length - 1]][0]}" y1="${pts[pilha[pilha.length - 1]][1]}" x2="${pts[atual][0]}" y2="${pts[atual][1]}"/>` : "";
          passos.push({
            desenho: svg(430, 235, `<polyline class="caminho" points="${cam}"/>${tent}` + pts.map(([x, y], i) => `<g class="no pequeno ${i === sai ? "alvo" : i === atual ? "ativo" : pilha.includes(i) ? "feito" : ""}"><circle cx="${x}" cy="${y}" r="7"/></g>` + texto(x, y - 13, i, "rotulo forte")).join("")),
            texto: t,
          });
        };
        /* y cresce para baixo na tela, então invertemos o sinal */
        const cruz = (a, b, c) => -((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]));
        quadro(-1, "Os pontos já estão ordenados pelo x. Vamos montar a parte de baixo do fecho.");
        pts.forEach((p, i) => {
          while (pilha.length >= 2 && cruz(pts[pilha[pilha.length - 2]], pts[pilha[pilha.length - 1]], p) <= 0) {
            const topo = pilha[pilha.length - 1];
            quadro(i, `Ir de ${pilha[pilha.length - 2]} para ${topo} e depois ${i} vira à direita: ${topo} não está no fecho e sai.`, topo);
            pilha.pop();
          }
          pilha.push(i);
          quadro(i, `${i} entra. Todas as curvas até aqui são à esquerda.`);
        });
        quadro(-1, `Parte de baixo pronta: ${pilha.join(", ")}. A de cima é igual, da direita para a esquerda.`);
        return passos;
      },
    },
  };

  const monta = (caixa) => {
    const anim = ANIMACOES[caixa.dataset.animacao];
    if (!anim) return;
    const passos = anim.passos();
    let atual = 0;
    let relogio = null;
    caixa.innerHTML =
      `<p class="animacao__titulo">${esc(anim.titulo)}</p><div class="animacao__desenho"></div>` +
      '<p class="animacao__texto" aria-live="polite"></p><div class="animacao__controles">' +
      '<button type="button" data-acao="volta">Voltar</button><button type="button" data-acao="toca">Reproduzir</button>' +
      '<button type="button" data-acao="avanca">Avançar</button>' +
      `<input type="range" min="0" max="${passos.length - 1}" value="0" aria-label="Passo"><output></output></div>`;
    const parte = (s) => caixa.querySelector(s);
    const [volta, toca, avanca] = caixa.querySelectorAll("button");
    const barra = parte("input");
    const mostra = (i) => {
      atual = Math.max(0, Math.min(passos.length - 1, i));
      parte(".animacao__desenho").innerHTML = passos[atual].desenho;
      parte(".animacao__texto").textContent = passos[atual].texto;
      parte("output").textContent = `${atual + 1} de ${passos.length}`;
      barra.value = atual;
      volta.disabled = atual === 0;
      avanca.disabled = atual === passos.length - 1;
    };
    const para = () => {
      clearInterval(relogio);
      relogio = null;
      toca.textContent = "Reproduzir";
    };
    volta.addEventListener("click", () => (para(), mostra(atual - 1)));
    avanca.addEventListener("click", () => (para(), mostra(atual + 1)));
    barra.addEventListener("input", () => (para(), mostra(+barra.value)));
    toca.addEventListener("click", () => {
      if (relogio) return para();
      if (atual === passos.length - 1) mostra(0);
      toca.textContent = "Pausar";
      relogio = setInterval(() => {
        mostra(atual + 1);
        if (atual === passos.length - 1) para();
      }, 1800);
    });
    mostra(0);
  };

  document.addEventListener("DOMContentLoaded", () => document.querySelectorAll(".animacao").forEach(monta));
})();
