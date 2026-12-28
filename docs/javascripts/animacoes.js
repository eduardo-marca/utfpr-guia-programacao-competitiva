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
  const grafo = (nos, arestas, { no = () => "", aresta = () => "", rotulo = () => "", dirigido = false, raio = 10, nome = (i) => i } = {}) => {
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
          p === undefined ? "" : `<circle class="fundo" cx="${(x1 + x2) / 2}" cy="${(y1 + y2) / 2}" r="${raio}"/>` + texto((x1 + x2) / 2, (y1 + y2) / 2 + 4, p, "rotulo forte");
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
  const NOS_DAG = [[50, 50], [50, 150], [170, 100], [290, 50], [290, 150], [390, 100]];
  const DAG = [[0, 2], [1, 2], [2, 3], [2, 4], [0, 3], [3, 5], [4, 5]];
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

    lazy: {
      titulo: "Lazy propagation: duas somas em intervalo e uma consulta",
      passos() {
        const a = [2, 1, 3, 4, 5, 2, 6, 1];
        const nos = [];
        const junta = (v) => (nos[v].s = nos[2 * v].s + nos[2 * v + 1].s);
        const monta = (v, l, r, prof) => {
          nos[v] = { v, l, r, prof, s: a[l], marca: 0 };
          if (l === r) return;
          const m = (l + r) >> 1;
          monta(2 * v, l, m, prof + 1);
          monta(2 * v + 1, m + 1, r, prof + 1);
          junta(v);
        };
        monta(1, 0, 7, 0);
        let estado = {};
        const passos = [];
        const pos = (no) => [((no.l + no.r + 1) / 2) * 56 + 6, 24 + no.prof * 62];
        const quadro = (t, extra = {}) => {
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
            d += `<g class="celula ${extra[no.v] || estado[no.v] || ""}"><rect x="${x - 23}" y="${y - 14}" width="46" height="28" rx="4"/>${texto(x, y + 5, no.s)}</g>` + texto(x, y + 27, no.l === no.r ? no.l : `${no.l}..${no.r}`, "rotulo contorno");
            if (no.marca) d += `<g class="celula ativo"><rect x="${x + 25}" y="${y - 10}" width="28" height="20" rx="10"/>${texto(x + 39, y + 4, `+${no.marca}`, "miudo forte")}</g>`;
          });
          passos.push({ desenho: svg(460, 246, d), texto: t });
        };
        const nome = ({ l, r }) => (l === r ? `[${l}]` : `[${l}, ${r}]`);
        /* A folha não tem filhos: a marca dela não seria usada. */
        const aplica = (v, x) => {
          const no = nos[v];
          no.s += x * (no.r - no.l + 1);
          if (no.l < no.r) no.marca += x;
        };
        const desce = (v) => {
          const x = nos[v].marca;
          if (!x) return false;
          aplica(2 * v, x);
          aplica(2 * v + 1, x);
          nos[v].marca = 0;
          quadro(`${nome(nos[v])} é coberto só em parte e tem a marca +${x}. Antes de descer, a marca passa para os dois filhos.`, { [v]: "ativo", [2 * v]: "alvo", [2 * v + 1]: "alvo" });
          return true;
        };
        const fora = (no, l, r) => no.r < l || r < no.l;
        const dentro = (no, l, r) => l <= no.l && no.r <= r;
        const somar = (l, r, x) => {
          estado = {};
          const mudou = [];
          const vai = (v) => {
            const no = nos[v];
            if (fora(no, l, r)) {
              estado[v] = "fora";
              quadro(`${nome(no)} não toca em [${l}, ${r}]: nada muda.`);
            } else if (dentro(no, l, r)) {
              const [antes, marca, k] = [no.s, no.marca, no.r - no.l + 1];
              aplica(v, x);
              estado[v] = "feito";
              quadro(`${nome(no)} está todo dentro: a soma vai de ${antes} para ${antes} + ${k}·${x} = ${no.s}. ${marca ? `A marca nova se junta à antiga: ${marca} + ${x} = ${no.marca}.` : `A marca +${x} avisa que os filhos estão atrasados, e paramos aqui.`}`);
            } else {
              estado[v] = "ativo";
              if (!desce(v)) quadro(`somar(${l}, ${r}, ${x}): ${nome(no)} é coberto só em parte e não tem marca. Desce para os dois filhos.`);
              vai(2 * v);
              vai(2 * v + 1);
              junta(v);
              mudou.push(v);
            }
          };
          vai(1);
          estado = {};
          quadro(`Na volta, cada nó aberto é recalculado pelos filhos: ${mudou.map((v) => `${nome(nos[v])} = ${nos[v].s}`).join(", ")}.`, Object.fromEntries(mudou.map((v) => [v, "alvo"])));
        };
        quadro("Cada nó guarda a soma do seu intervalo. Vamos somar 5 em [0, 5], somar 2 em [2, 3] e consultar [1, 3].");
        somar(0, 5, 5);
        somar(2, 3, 2);
        const [ql, qr] = [1, 3];
        let total = 0;
        estado = {};
        const consulta = (v) => {
          const no = nos[v];
          if (fora(no, ql, qr)) {
            estado[v] = "fora";
            quadro(`${nome(no)} não toca em [${ql}, ${qr}]: contribui com 0.`);
          } else if (dentro(no, ql, qr)) {
            estado[v] = "feito";
            total += no.s;
            quadro(`${nome(no)} está todo dentro: usa ${no.s}. ${no.marca ? `A marca +${no.marca} pode ficar, porque a soma deste nó já está certa. ` : ""}Total: ${total}.`);
          } else {
            estado[v] = "ativo";
            if (!desce(v)) quadro(`soma(${ql}, ${qr}): ${nome(no)} é coberto só em parte e não tem marca. Desce para os dois filhos.`);
            consulta(2 * v);
            consulta(2 * v + 1);
          }
        };
        consulta(1);
        quadro(`Resposta: ${total}. As marcas que sobraram só descem se alguma operação precisar passar por elas.`);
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
        const ar = DAG;
        const adj = vizinhos(6, ar, true);
        const grau = Array(6).fill(0);
        ar.forEach(([, v]) => grau[v]++);
        const ordem = [];
        const tirada = new Set();
        const fila = [0, 1];
        const passos = [];
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 258, grafo(NOS_DAG, ar, { dirigido: true, no: (i) => (i === u ? "ativo" : fila.includes(i) ? "alvo" : ordem.includes(i) ? "feito" : ""), aresta: (i) => (tirada.has(i) ? "fora" : ""), rotulo: (i) => (ordem.includes(i) ? "" : `grau ${grau[i]}`) }) + vetor(fila, 212, { w: 34, nome: "fila (sai pela esquerda)", indices: false, classe: () => "alvo" }) + vetor(ordem, 212, { x: 226, w: 34, nome: "ordem", indices: false, classe: () => "feito" })),
            texto: t,
          });
        quadro(-1, "Os vértices 0 e 1 têm grau de entrada 0: nada precisa vir antes deles. Os dois entram na fila.");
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
          quadro(u, `Sai ${u} da fila e entra na ordem. ${adj[u].length ? `As arestas dele somem, e o grau de ${adj[u].map(([v]) => v).join(" e ")} diminui.` : "Ele não tem arestas de saída."} ${livres.length ? `Chega a 0 e entra na fila: ${livres.join(" e ")}.` : ""}`);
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
        const pq = [[0, 0]];
        const ordena = () => pq.sort((x, y) => x[0] - y[0] || x[1] - y[1]);
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 278, grafo(nos, ar, { no: (i) => (i === u ? "ativo" : fechado[i] ? "feito" : d[i] < Infinity ? "alvo" : ""), aresta: (i) => (pai.includes(i) ? "feito" : ""), rotulo: (i) => (d[i] < Infinity ? `d = ${d[i]}` : "d = ∞") }) + vetor(pq.map(([x, v]) => `${x}, ${v}`), 232, { w: 56, nome: "fila de prioridade (distância, vértice)", indices: false, classe: (i) => (fechado[pq[i][1]] ? "fora" : "alvo") })),
            texto: t,
          });
        quadro(-1, "Só a origem tem distância conhecida: 0. As outras começam em infinito.");
        while (pq.length) {
          const [x, u] = pq.shift();
          if (x > d[u]) {
            quadro(-1, `Sai (${x}, ${u}), mas ${u} já foi fechado com d = ${d[u]}. É um registro velho: ignora.`);
            continue;
          }
          fechado[u] = true;
          const m = [];
          adj[u].forEach(([v, p, i]) => {
            if (d[u] + p < d[v]) {
              m.push(`d[${v}] = ${d[u]} + ${p} = ${d[u] + p}${d[v] < Infinity ? ` (era ${d[v]})` : ""}`);
              d[v] = d[u] + p;
              pai[v] = i;
              pq.push([d[v], v]);
            }
          });
          ordena();
          quadro(u, `Sai (${x}, ${u}), o menor da fila: d[${u}] = ${d[u]} é definitivo. ${m.length ? `Melhora: ${m.join("; ")}.` : "Nada melhora."}`);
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
        const fila = ar.map((_, i) => i).sort((a, b) => pesos[a] - pesos[b]);
        const partes = () => {
          const g = {};
          pai.forEach((_, v) => (g[raiz(v)] ??= []).push(v));
          return Object.values(g).map((c) => `{${c.join(", ")}}`).join("  ");
        };
        const quadro = (t, atual = -1) =>
          passos.push({ desenho: svg(440, 292, grafo(REDE, ar, { aresta: (i) => (i === atual && estado[i] === "fora" ? "candidata" : estado[i] || "") }) + texto(10, 210, `componentes: ${partes()}`, "esquerda") + vetor(fila.map((i) => `${ar[i][0]}–${ar[i][1]}`), 242, { w: 60, nome: "arestas em ordem de peso", indices: false, classe: (k) => (fila[k] === atual ? "ativo" : estado[fila[k]] || "") })), texto: t });
        quadro("Ordenamos as arestas por peso e tentamos incluir uma de cada vez.");
        let total = 0;
        fila.forEach((i) => {
          const [u, v, p] = ar[i];
          if (raiz(u) !== raiz(v)) {
            pai[raiz(u)] = raiz(v);
            estado[i] = "feito";
            total += p;
            quadro(`Aresta ${u}–${v}, peso ${p}: liga duas componentes, entra. Custo ${total}.`, i);
          } else {
            estado[i] = "fora";
            quadro(`Aresta ${u}–${v}, peso ${p}: ${u} e ${v} já estão ligados, formaria um ciclo. Fica de fora.`, i);
          }
        });
        quadro(`Árvore geradora mínima com 5 arestas e custo ${total}.`);
        return passos;
      },
    },

    lca: {
      titulo: "LCA de 12 e 9 com binary lifting",
      passos() {
        const pai = [0, 0, 0, 1, 1, 3, 4, 2, 5, 6, 8, 10, 11];
        const xs = [110, 100, 220, 60, 140, 60, 140, 220, 60, 140, 60, 60, 60];
        const LOG = 4;
        const prof = [];
        pai.forEach((p, v) => (prof[v] = v ? prof[p] + 1 : 0));
        const up = [pai];
        for (let j = 1; j < LOG; j++) up[j] = pai.map((_, v) => up[j - 1][up[j - 1][v]]);
        const nos = xs.map((x, v) => [x, 24 + prof[v] * 46]);
        const ar = pai.map((p, v) => [p, v]).slice(1);
        const passos = [];
        const linhas = [];
        let a = 12;
        let b = 9;
        /* Salto: curva por fora da árvore, cheia se foi feito e tracejada se foi recusado. */
        const salto = (u, v, lado, aceito) => {
          const [x1, y1] = nos[u];
          const [x2, y2] = nos[v];
          const cx = lado < 0 ? Math.min(x1, x2) - 50 : Math.max(x1, x2) + 50;
          return `<path class="salto ${aceito ? "" : "recusado"}" d="M${x1 + lado * 17} ${y1}Q${cx} ${(y1 + y2) / 2} ${x2 + lado * 17} ${y2}"/>`;
        };
        const quadro = (t, { saltos = "", alvos = [], fim = -1, trilha = [] } = {}) => {
          let d = grafo(nos, ar, { no: (i) => (i === fim ? "feito" : i === a || i === b ? "ativo" : alvos.includes(i) ? "alvo" : ""), aresta: (i) => (trilha.includes(i + 1) ? "feito" : "") }) + saltos;
          if (fim < 0) d += texto(nos[a][0] + 27, nos[a][1] + 5, "a", "forte") + texto(nos[b][0] - 27, nos[b][1] + 5, "b", "forte");
          d += texto(268, 30, `a = ${a}, profundidade ${prof[a]}`, "esquerda") + texto(268, 52, `b = ${b}, profundidade ${prof[b]}`, "esquerda");
          ["salto", "a iria a", "b iria a", "sobe?"].forEach((c, k) => (d += texto(290 + k * 46, 100, c, "rotulo")));
          for (let k = 0; k < LOG; k++) {
            const linha = linhas[k] || [1 << (LOG - 1 - k), "", "", ""];
            const cl = k === linhas.length - 1 && fim < 0 ? "ativo" : "";
            linha.forEach((c, i) => (d += `<g class="celula ${cl}"><rect x="${267 + i * 46}" y="${110 + k * 34}" width="46" height="34"/>${texto(290 + i * 46, 132 + k * 34, c)}</g>`));
          }
          passos.push({ desenho: svg(456, 370, d), texto: t });
        };
        const [u, v] = [a, b];
        quadro("Para cada vértice, a tabela up guarda o ancestral a 1, 2, 4 e 8 passos. Queremos o ancestral comum mais profundo de a e b.");
        const dif = prof[a] - prof[b];
        for (let j = 0; j < LOG; j++) {
          if (!((dif >> j) & 1)) continue;
          const w = up[j][a];
          quadro(`Primeiro, igualar as profundidades: a precisa subir ${dif} = 1 + 2. Salto de ${1 << j}: ${a} vai para ${w}.`, { saltos: salto(a, w, -1, true), alvos: [w] });
          a = w;
        }
        quadro(`a e b estão na profundidade ${prof[a]} e são diferentes. Agora os dois sobem juntos, tentando do maior salto para o menor.`);
        for (let j = LOG - 1; j >= 0; j--) {
          const [x, y] = [up[j][a], up[j][b]];
          const sobe = x !== y;
          linhas.push([1 << j, x, y, sobe ? "sim" : "não"]);
          quadro(
            sobe
              ? `Salto de ${1 << j}: ${x} e ${y} são diferentes, então o LCA está acima deles. Os dois sobem.`
              : `Salto de ${1 << j}: os dois cairiam em ${x}${1 << j > prof[a] ? " (quem passa da raiz fica nela)" : ""}. É um ancestral comum, mas talvez não o mais profundo: ninguém sobe.`,
            { saltos: salto(a, x, -1, sobe) + salto(b, y, 1, sobe), alvos: [x, y] },
          );
          if (sobe) [a, b] = [x, y];
        }
        const c = pai[a];
        const trilha = [];
        [u, v].forEach((w) => {
          for (; w !== c; w = pai[w]) trilha.push(w);
        });
        quadro(`Acabaram os saltos: ${a} e ${b} são filhos diferentes do LCA, que é o pai deles, ${c}. A distância entre ${u} e ${v} é ${prof[u]} + ${prof[v]} − 2·${prof[c]} = ${trilha.length}.`, { fim: c, trilha });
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
      titulo: "Fecho convexo com o algoritmo de Andrew",
      passos() {
        const pts = [[40, 150], [90, 60], [130, 185], [180, 110], [230, 200], [290, 90], [330, 170], [390, 120]];
        const pilha = [];
        let pronta = [];
        const passos = [];
        const quadro = (atual, t, sai = -1) => {
          const cam = pilha.map((i) => pts[i].join(",")).join(" ");
          const tent = atual >= 0 && pilha.length ? `<line class="tentativa" x1="${pts[pilha[pilha.length - 1]][0]}" y1="${pts[pilha[pilha.length - 1]][1]}" x2="${pts[atual][0]}" y2="${pts[atual][1]}"/>` : "";
          passos.push({
            desenho: svg(430, 235, `<polyline class="caminho" points="${pronta.map((i) => pts[i].join(",")).join(" ")}"/><polyline class="caminho" points="${cam}"/>${tent}` + pts.map(([x, y], i) => `<g class="no pequeno ${i === sai ? "alvo" : i === atual ? "ativo" : pilha.includes(i) || pronta.includes(i) ? "feito" : ""}"><circle cx="${x}" cy="${y}" r="7"/></g>` + texto(x, y - 13, i, "rotulo forte")).join("")),
            texto: t,
          });
        };
        /* y cresce para baixo na tela, então invertemos o sinal */
        const cruz = (a, b, c) => -((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]));
        quadro(-1, "Os pontos já estão ordenados pelo x. Vamos montar a parte de baixo do fecho.");
        const percorre = (ordem) =>
          ordem.forEach((i) => {
            while (pilha.length >= 2 && cruz(pts[pilha[pilha.length - 2]], pts[pilha[pilha.length - 1]], pts[i]) <= 0) {
              const topo = pilha[pilha.length - 1];
              quadro(i, `Ir de ${pilha[pilha.length - 2]} para ${topo} e depois ${i} vira à direita: ${topo} não está nesta parte do fecho e sai.`, topo);
              pilha.pop();
            }
            pilha.push(i);
            quadro(i, `${i} entra. Todas as curvas até aqui são à esquerda.`);
          });
        const indices = pts.map((_, i) => i);
        percorre(indices);
        pronta = pilha.splice(0);
        quadro(-1, `Parte de baixo pronta: ${pronta.join(", ")}. Agora a de cima, da direita para a esquerda, com a mesma regra.`);
        percorre([...indices].reverse());
        const fecho = [...pronta.slice(0, -1), ...pilha.slice(0, -1)];
        quadro(-1, `As duas partes se fecham. O fecho, no sentido anti-horário, é ${fecho.join(", ")}.`);
        return passos;
      },
    },

    prefixo: {
      titulo: "Função de prefixo de aabaaab",
      passos() {
        const s = [..."aabaaab"];
        const pi = s.map(() => "");
        const passos = [];
        const quadro = (i, k, t, tipo) =>
          passos.push({
            desenho: svg(330, 184, vetor(s, 22, { nome: "s", classe: (j) => (j === i || j === k ? tipo : j < k || (j >= i - k && j < i) ? "feito" : "") }) + (i > 0 ? seta(10 + k * 44 + 14, 100, "k") + seta(10 + i * 44 + 30, 100, "i") : "") + vetor(pi, 144, { nome: "π", indices: false, classe: (j) => (j === i && pi[j] !== "" ? "ativo" : "") })),
            texto: t,
          });
        pi[0] = 0;
        quadro(-1, -1, "π[i] é o tamanho da maior borda de s[0..i]: um começo que também é final. Com uma letra só, π[0] = 0.");
        for (let i = 1; i < s.length; i++) {
          let k = pi[i - 1];
          while (k && s[i] !== s[k]) {
            quadro(i, k, `A borda anterior tinha ${k}, mas s[${i}] = ${s[i]} não é s[${k}] = ${s[k]}. Tenta a próxima borda, de tamanho π[${k - 1}] = ${pi[k - 1]}.`, "alvo");
            k = pi[k - 1];
          }
          const igual = s[i] === s[k];
          pi[i] = igual ? k + 1 : 0;
          quadro(i, k, igual ? `s[${i}] = s[${k}] = ${s[i]}: a borda de tamanho ${k} cresce para ${k + 1}.` : `s[${i}] = ${s[i]} não é s[0] = ${s[0]}, e não há borda menor: π[${i}] = 0.`, igual ? "ativo" : "alvo");
        }
        return passos;
      },
    },

    z: {
      titulo: "Função Z de aabaabaax",
      passos() {
        const s = [..."aabaabaax"];
        const n = s.length;
        const z = s.map(() => "");
        const passos = [];
        let [l, r] = [0, 0];
        const quadro = (i, t) =>
          passos.push({
            desenho: svg(
              416,
              184,
              (r > l ? `<path class="salto" d="M${11 + l * 44} 30v-10H${9 + r * 44}v10"/>` + texto(10 + ((l + r) / 2) * 44, 14, `[${l}, ${r})`, "rotulo forte") : "") +
                vetor(s, 34, { classe: (j) => (i > 0 && (j < z[i] || (j >= i && j < i + z[i])) ? "feito" : j === i ? "ativo" : "") }) +
                vetor(z, 116, { nome: "z", classe: (j) => (j === i ? "ativo" : "") }),
            ),
            texto: t,
          });
        z[0] = 0;
        quadro(-1, "z[i] diz quantas letras, a partir de i, repetem o começo de s. Por convenção, z[0] = 0.");
        for (let i = 1; i < n; i++) {
          let ini = 0;
          let conta = `${i} está fora da caixa: compara a partir do zero.`;
          if (i < r) {
            ini = Math.min(r - i, z[i - l]);
            conta = `${i} está na caixa [${l}, ${r}), cópia do começo: já valem min(${r - i}, z[${i - l}]) = ${ini}.`;
          }
          let k = ini;
          while (i + k < n && s[k] === s[i + k]) k++;
          z[i] = k;
          const cresce = i + k > r;
          if (cresce) [l, r] = [i, i + k];
          quadro(i, `${conta} ${k > ini ? `Mais ${k - ini} ${k - ini === 1 ? "letra igual" : "letras iguais"}: ` : "A próxima letra não casa: "}z[${i}] = ${k}.${cresce ? ` A caixa passa a ser [${l}, ${r}).` : ""}`);
        }
        return passos;
      },
    },

    trie: {
      titulo: "Trie com casa, caso, cama e co",
      passos() {
        /* nó: [x, nível, pai, letra], na ordem em que é criado */
        const nos = [[200, 0], [200, 1, 0, "c"], [140, 2, 1, "a"], [80, 3, 2, "s"], [40, 4, 3, "a"], [120, 4, 3, "o"], [210, 3, 2, "m"], [210, 4, 6, "a"], [290, 2, 1, "o"]];
        const passa = nos.map(() => 0);
        const fim = nos.map(() => 0);
        let criados = 1;
        const passos = [];
        const desce = (v, ch) => nos.findIndex((x, i) => i < criados && x[2] === v && x[3] === ch);
        const quadro = (t, caminho = [], palavra = "", pos = -1) => {
          const vis = nos.slice(0, criados);
          const ar = vis.map(([, , p, ch], i) => [p, i, ch]).slice(1);
          passos.push({
            desenho: svg(
              430,
              296,
              grafo(vis.map(([x, nv]) => [x, 24 + nv * 62]), ar, { no: (i) => (i === caminho[caminho.length - 1] ? "ativo" : caminho.includes(i) ? "alvo" : fim[i] ? "feito" : ""), nome: (i) => passa[i], aresta: (i) => (caminho.includes(i + 1) ? "feito" : "") }) +
                vis.map(([x, nv], i) => (fim[i] ? texto(x + 32, 29 + nv * 62, "fim", "rotulo forte") : "")).join("") +
                vetor([...palavra], 20, { x: 300, w: 30, indices: false, classe: (i) => (i === pos ? "ativo" : i < pos ? "feito" : "") }),
            ),
            texto: t,
          });
        };
        quadro("Começa só com a raiz. O número dentro do nó diz quantas palavras passam por ele.");
        ["casa", "caso", "cama", "co"].forEach((p) => {
          let v = 0;
          passa[0]++;
          const cam = [0];
          [...p].forEach((ch, i) => {
            let u = desce(v, ch);
            const novo = u < 0;
            if (novo) u = criados++;
            passa[u]++;
            cam.push(u);
            v = u;
            const ultimo = i === p.length - 1;
            if (ultimo) fim[u]++;
            quadro(`Insere ${p}: ${novo ? `não havia aresta ${ch}, então cria um nó` : `a aresta ${ch} já existe, é só descer`}.${ultimo ? " A palavra termina aqui." : ""}`, cam, p, i);
          });
        });
        const cam = [0];
        [..."cas"].forEach((ch) => cam.push(desce(cam[cam.length - 1], ch)));
        quadro(`Quantas palavras começam com cas? Desce c, a, s e lê o número do nó: ${passa[cam[3]]}. Nenhuma palavra foi percorrida.`, cam, "cas", 2);
        return passos;
      },
    },

    heap: {
      titulo: "Fila de prioridade por dentro: um heap de máximo",
      passos() {
        const h = [];
        const passos = [];
        const pos = [[200, 28], [110, 86], [290, 86], [60, 144], [160, 144]];
        const quadro = (t, ativos = [], alvos = []) => {
          const cl = (i) => (ativos.includes(i) ? "ativo" : alvos.includes(i) ? "alvo" : "");
          passos.push({
            desenho: svg(400, 252, grafo(pos.slice(0, h.length), h.map((_, i) => [(i - 1) >> 1, i]).slice(1), { no: cl, nome: (i) => h[i] }) + vetor(h, 192, { x: 90, nome: "o mesmo heap, guardado num vetor", classe: cl })),
            texto: t,
          });
        };
        quadro("A priority_queue guarda uma árvore em que nenhum pai é menor que os filhos. Vamos inserir 5, 1, 8, 3 e 9.");
        [5, 1, 8, 3, 9].forEach((x) => {
          h.push(x);
          let i = h.length - 1;
          quadro(`push(${x}): entra na última posição${i ? "" : ", que é a raiz"}.`, [i]);
          while (i && h[(i - 1) >> 1] < h[i]) {
            const p = (i - 1) >> 1;
            [h[p], h[i]] = [h[i], h[p]];
            quadro(`${h[p]} é maior que o pai, ${h[i]}: os dois trocam de lugar.`, [p], [i]);
            i = p;
          }
        });
        quadro(`top(): o maior está sempre na raiz, ${h[0]}. A consulta custa O(1).`, [0]);
        const saiu = h[0];
        h[0] = h.pop();
        quadro(`pop(): sai o ${saiu}, e o último elemento, ${h[0]}, vai para a raiz.`, [0]);
        for (let i = 0; ; ) {
          let f = 2 * i + 1;
          if (f >= h.length) break;
          if (f + 1 < h.length && h[f + 1] > h[f]) f++;
          if (h[f] <= h[i]) break;
          [h[f], h[i]] = [h[i], h[f]];
          quadro(`${h[f]} é menor que o maior filho, ${h[i]}: os dois trocam.`, [f], [i]);
          i = f;
        }
        quadro(`Pronto: o novo maior, ${h[0]}, está na raiz. Cada operação percorre no máximo a altura da árvore, O(log n).`, [0]);
        return passos;
      },
    },

    "merge-sort": {
      titulo: "Merge sort contando inversões",
      passos() {
        const a = [5, 2, 7, 1, 8, 3, 6, 4];
        const n = a.length;
        const passos = [];
        let total = 0;
        let tmp = a.map(() => "");
        const quadro = (l, m, r, i, j, t) =>
          passos.push({
            desenho: svg(372, 196, vetor(a, 22, { nome: "a", classe: (k) => (k < l || k >= r ? "fora" : (k === i && i < m) || k === j ? "ativo" : (k < m ? k < i : k < j) ? "fora" : "") }) + (r > l ? `<path class="salto" d="M${10 + m * 44} 16v48"/>` : "") + vetor(tmp, 104, { nome: "resultado da intercalação", indices: false, classe: (k) => (tmp[k] === "" ? "" : "feito") }) + texto(10, 178, `inversões: ${total}`, "forte esquerda")),
            texto: t,
          });
        quadro(0, 0, 0, -1, -1, "O vetor é dividido ao meio até sobrar um elemento em cada parte. O trabalho acontece na volta, ao intercalar.");
        passos[0].desenho = svg(372, 196, vetor(a, 22, { nome: "a" }) + vetor(tmp, 104, { nome: "resultado da intercalação", indices: false }) + texto(10, 178, "inversões: 0", "forte esquerda"));
        const ordena = (l, r) => {
          if (r - l <= 1) return;
          const m = (l + r) >> 1;
          ordena(l, m);
          ordena(m, r);
          tmp = a.map(() => "");
          const detalhe = r - l === n;
          const antes = [a.slice(l, m), a.slice(m, r)];
          if (detalhe) quadro(l, m, r, l, m, `As metades [${antes[0].join(", ")}] e [${antes[1].join(", ")}] estão ordenadas. Compara sempre o menor que resta de cada uma.`);
          let [i, j, k, inv] = [l, m, l, 0];
          while (i < m || j < r) {
            if (j === r || (i < m && a[i] <= a[j])) {
              tmp[k++] = a[i++];
              if (detalhe) quadro(l, m, r, i, j, `${a[i - 1]} vem da esquerda. Nenhuma inversão nova.`);
            } else {
              const q = m - i;
              inv += q;
              total += q;
              tmp[k++] = a[j++];
              if (detalhe) quadro(l, m, r, i, j, q ? `${a[j - 1]} vem da direita e passa na frente de ${q} ${q === 1 ? "elemento" : "elementos"} da esquerda: +${q} ${q === 1 ? "inversão" : "inversões"}.` : `A esquerda acabou: ${a[j - 1]} é copiado.`);
            }
          }
          if (!detalhe) quadro(l, m, r, -1, -1, `Intercala [${antes[0].join(", ")}] com [${antes[1].join(", ")}]: [${tmp.slice(l, r).join(", ")}]. ${inv ? `+${inv} ${inv === 1 ? "inversão" : "inversões"}.` : "Nenhuma inversão."}`);
          for (let x = l; x < r; x++) a[x] = tmp[x];
        };
        ordena(0, n);
        passos.push({ desenho: svg(372, 196, vetor(a, 22, { nome: "a", classe: () => "feito" }) + texto(10, 178, `inversões: ${total}`, "forte esquerda")), texto: `Vetor ordenado, com ${total} inversões contadas sem comparar todos os pares.` });
        return passos;
      },
    },

    lis: {
      titulo: "LIS em O(n log n)",
      passos() {
        const a = [3, 1, 4, 1, 5, 9, 2, 6];
        const fim = [];
        const idx = [];
        const ant = a.map(() => "");
        const passos = [];
        const quadro = (t, i = -1, k = -1, lis = []) =>
          passos.push({
            desenho: svg(372, 226, vetor(a, 22, { nome: "a", classe: (j) => (lis.includes(j) ? "feito" : j === i ? "ativo" : "") }) + vetor(ant, 100, { nome: "índice do anterior na subsequência", indices: false, classe: (j) => (lis.includes(j) ? "feito" : j === i ? "ativo" : "") }) + vetor(fim, 162, { nome: "fim[k]: menor final de uma crescente de tamanho k + 1", classe: (j) => (j === k ? "ativo" : "") })),
            texto: t,
          });
        quadro("Terminar com um valor menor deixa mais espaço para crescer. Por isso guardamos, para cada tamanho, só o menor final possível.");
        a.forEach((x, i) => {
          let k = fim.findIndex((f) => f >= x);
          const cresce = k < 0;
          if (cresce) k = fim.length;
          const velho = fim[k];
          fim[k] = x;
          idx[k] = i;
          ant[i] = k ? idx[k - 1] : "–";
          quadro(cresce ? `${x} é maior que todos os finais: a maior subsequência passa a ter tamanho ${k + 1}.` : velho === x ? `O primeiro final ≥ ${x} é o próprio ${x}, na posição ${k}: o valor não muda.` : `O primeiro final ≥ ${x} é ${velho}, na posição ${k}. Troca por ${x}, que é melhor. O tamanho não muda.`, i, k);
        });
        const lis = [];
        for (let i = idx[idx.length - 1]; i !== "–"; i = ant[i]) lis.unshift(i);
        quadro(`Para montar a resposta, comece no último de fim e siga os anteriores: ${lis.map((i) => a[i]).join(", ")}. O vetor fim não é a subsequência.`, -1, -1, lis);
        return passos;
      },
    },

    "base-xor": {
      titulo: "Base XOR com 6, 10, 12 e 13",
      passos() {
        const B = 4;
        const base = Array(B).fill(0);
        const passos = [];
        const bits = (x) => [...x.toString(2).padStart(B, "0")];
        const quadro = (t, x, nome, bit = -1, usada = -1) => {
          let d = "";
          for (let b = B - 1; b >= 0; b--) d += texto(142 + (B - 1 - b) * 44, 14, `bit ${b}`, "rotulo");
          d += texto(10, 45, nome, "esquerda forte") + vetor(bits(x), 22, { x: 120, indices: false, classe: (i) => (B - 1 - i === bit ? "ativo" : "") }) + texto(325, 45, `= ${x}`);
          for (let b = B - 1; b >= 0; b--) {
            const y = 78 + (B - 1 - b) * 40;
            d += texto(10, y + 23, `base[${b}]`, "esquerda") + vetor(base[b] ? bits(base[b]) : Array(B).fill(""), y, { x: 120, indices: false, classe: (i) => (b === usada ? "alvo" : base[b] && B - 1 - i === b ? "feito" : "") });
            if (base[b]) d += texto(325, y + 23, `= ${base[b]}`);
          }
          passos.push({ desenho: svg(360, 242, d), texto: t });
        };
        quadro("Cada linha da base guarda um número cujo bit 1 mais alto é o da linha. A base começa vazia.", 0, "x");
        [6, 10, 12, 13].forEach((orig) => {
          let x = orig;
          let entrou = false;
          quadro(`Insere ${orig}. Olha os bits do mais alto para o mais baixo.`, x, "x");
          for (let i = B - 1; i >= 0 && !entrou; i--) {
            if (!((x >> i) & 1)) continue;
            if (!base[i]) {
              base[i] = x;
              entrou = true;
              quadro(`O bit ${i} está ligado e base[${i}] está vazia: ${x} entra ali.`, x, "x", i);
            } else {
              const y = x ^ base[i];
              quadro(`O bit ${i} está ligado e base[${i}] existe: x = ${x} ⊕ ${base[i]} = ${y}. O bit ${i} some.`, y, "x", i, i);
              x = y;
            }
          }
          if (!entrou) quadro(`x chegou a 0: ${orig} já era XOR de outros da base. Nada entra.`, 0, "x");
        });
        const tam = base.filter(Boolean).length;
        let r = 0;
        for (let i = B - 1; i >= 0; i--) {
          if (!base[i]) continue;
          const y = r ^ base[i];
          const melhor = y > r;
          quadro(`Maior XOR: com base[${i}], ${r} viraria ${y}. ${melhor ? "Aumenta, então usa." : "Diminui, então não usa."}`, melhor ? y : r, "maior", i, i);
          if (melhor) r = y;
        }
        quadro(`O maior XOR é ${r}. Com ${tam} números na base, há 2^${tam} = ${1 << tam} valores possíveis.`, r, "maior");
        return passos;
      },
    },

    distintos: {
      titulo: "Valores distintos com as consultas em ordem de r",
      passos() {
        const a = [1, 2, 1, 3, 2];
        const qs = [[0, 2], [2, 3], [1, 4], [2, 4]];
        const marca = a.map(() => 0);
        const ultima = {};
        const resp = qs.map(() => "?");
        const passos = [];
        const quadro = (t, r, q = -1, tirou = -1) =>
          passos.push({
            desenho: svg(400, 194, vetor(a, 22, { nome: "a", classe: (i) => (i > r ? "fora" : i === r && q < 0 ? "ativo" : "") }) + vetor(marca, 112, { nome: "marca: 1 na última ocorrência", indices: false, classe: (i) => (q >= 0 && i >= qs[q][0] && i <= qs[q][1] ? "feito" : i === tirou ? "alvo" : i === r && q < 0 ? "ativo" : "") }) + texto(262, 14, "consultas", "rotulo esquerda") + qs.map(([l, k], i) => texto(262, 40 + i * 26, `${i === q ? "▸ " : ""}[${l}, ${k}] → ${resp[i]}`, `esquerda ${i === q ? "forte" : ""}`)).join("")),
            texto: t,
          });
        quadro("As consultas são lidas todas antes e ordenadas pelo fim r. Vamos avançar r da esquerda para a direita.", -1);
        let feita = 0;
        a.forEach((x, r) => {
          const p = ultima[x];
          if (p !== undefined) marca[p] = 0;
          marca[r] = 1;
          ultima[x] = r;
          quadro(p === undefined ? `r = ${r}: o valor ${x} aparece pela primeira vez. Marca a posição ${r}.` : `r = ${r}: o valor ${x} já estava marcado em ${p}. A marca passa para ${r}, a ocorrência mais recente.`, r, -1, p);
          for (; feita < qs.length && qs[feita][1] === r; feita++) {
            const [l] = qs[feita];
            resp[feita] = marca.slice(l, r + 1).reduce((s, v) => s + v, 0);
            quadro(`Consulta [${l}, ${r}]: a soma das marcas é ${resp[feita]}. Cada valor do trecho conta uma vez só.`, r, feita);
          }
        });
        return passos;
      },
    },

    "topologica-dfs": {
      titulo: "Ordenação topológica com DFS",
      passos() {
        const adj = vizinhos(6, DAG, true);
        const visto = Array(6).fill(false);
        const usadas = new Set();
        const pilha = [];
        const ordem = [];
        const passos = [];
        const quadro = (u, t) =>
          passos.push({
            desenho: svg(440, 258, grafo(NOS_DAG, DAG, { dirigido: true, no: (i) => (i === u ? "ativo" : pilha.includes(i) ? "alvo" : ordem.includes(i) ? "feito" : ""), aresta: (i) => (usadas.has(i) ? "feito" : "") }) + vetor(pilha, 212, { w: 34, nome: "chamadas abertas", indices: false, classe: () => "alvo" }) + vetor([...Array(6 - ordem.length).fill(""), ...ordem], 212, { x: 226, w: 34, nome: "ordem (preenchida do fim)", indices: false, classe: (i) => (i >= 6 - ordem.length ? "feito" : "") })),
            texto: t,
          });
        const dfs = (u, de) => {
          visto[u] = true;
          pilha.push(u);
          quadro(u, de === undefined ? `Começa uma DFS em ${u}.` : `De ${de}, visita ${u}, que ainda não foi visto.`);
          adj[u].forEach(([v, , i]) => {
            if (visto[v]) return;
            usadas.add(i);
            dfs(v, u);
          });
          pilha.pop();
          ordem.unshift(u);
          quadro(u, adj[u].length ? `${u} termina: todos os seus sucessores (${adj[u].map(([v]) => v).join(", ")}) já estão na ordem. Entra antes deles.` : `${u} termina: não tem sucessores. Ocupa a última posição livre.`);
        };
        for (let v = 0; v < 6; v++) if (!visto[v]) dfs(v);
        quadro(-1, `Ordem pronta: ${ordem.join(", ")}. É diferente da de Kahn, e as duas são válidas.`);
        return passos;
      },
    },

    "bellman-ford": {
      titulo: "Bellman-Ford com um peso negativo",
      passos() {
        const nos = [[50, 110], [190, 45], [190, 175], [300, 45], [400, 110]];
        const ar = [[3, 4, 2], [1, 3, 3], [2, 1, -3], [0, 2, 4], [0, 1, 6]];
        const n = 5;
        const d = [0, Infinity, Infinity, Infinity, Infinity];
        const passos = [];
        const ver = (x) => String(x).replace("-", "−");
        const quadro = (t, e = -1, melhorou = false) =>
          passos.push({
            desenho: svg(440, 272, grafo(nos, ar.map(([u, v, p]) => [u, v, ver(p)]), { dirigido: true, no: (i) => (e >= 0 && i === ar[e][1] ? (melhorou ? "ativo" : "alvo") : ""), aresta: (i) => (i === e ? "feito" : ""), rotulo: (i) => (d[i] < Infinity ? `d = ${ver(d[i])}` : "d = ∞") }) + vetor(ar.map(([u, v]) => `${u}→${v}`), 230, { w: 60, nome: "arestas, na ordem da lista", indices: false, classe: (i) => (i === e ? "ativo" : "") })),
            texto: t,
          });
        quadro("A cada rodada, tentamos melhorar o destino de todas as arestas, na ordem da lista. A ordem aqui é ruim de propósito.");
        for (let k = 1; k <= n; k++) {
          let mudou = false;
          ar.forEach(([u, v, p], e) => {
            if (d[u] + p >= d[v]) return;
            const antes = d[v];
            d[v] = d[u] + p;
            mudou = true;
            quadro(`Rodada ${k}, aresta ${u}→${v}: d[${v}] = ${ver(d[u])} ${p < 0 ? "−" : "+"} ${Math.abs(p)} = ${ver(d[v])}${antes < Infinity ? `, melhor que ${ver(antes)}` : ""}.`, e, true);
          });
          if (!mudou) quadro(k === n ? `Foram n − 1 = ${n - 1} rodadas. Numa rodada extra nada melhora: não há ciclo negativo, e as distâncias são definitivas.` : `Rodada ${k}: nada melhora, e podemos parar.`);
          if (!mudou) break;
        }
        return passos;
      },
    },

    prim: {
      titulo: "Prim a partir do vértice 0",
      passos() {
        const pesos = [4, 1, 3, 2, 6, 5, 7];
        const ar = LIGACOES.map(([u, v], i) => [u, v, pesos[i]]);
        const dentro = new Set([0]);
        const usada = new Set();
        const passos = [];
        let custo = 0;
        const saem = () => ar.map((_, i) => i).filter((i) => dentro.has(ar[i][0]) !== dentro.has(ar[i][1]));
        const quadro = (t, novo = -1) => {
          const c = saem();
          passos.push({ desenho: svg(440, 200, grafo(REDE, ar, { no: (i) => (i === novo ? "ativo" : dentro.has(i) ? "feito" : ""), aresta: (i) => (usada.has(i) ? "feito" : c.includes(i) ? "candidata" : dentro.has(ar[i][0]) ? "fora" : "") })), texto: t });
        };
        quadro("A árvore começa só com o 0. As arestas tracejadas saem dela: são as candidatas.");
        while (dentro.size < 6) {
          const e = saem().reduce((m, i) => (pesos[i] < pesos[m] ? i : m));
          const [u, v, p] = ar[e];
          const novo = dentro.has(u) ? v : u;
          const opcoes = saem().map((i) => pesos[i]).sort((x, y) => x - y);
          dentro.add(novo);
          usada.add(e);
          custo += p;
          quadro(`${opcoes.length > 1 ? `Entre os pesos ${opcoes.join(", ")}, o menor é ${p}` : `Só há uma candidata, de peso ${p}`}: entra a aresta ${u}–${v}, e com ela o vértice ${novo}. Custo ${custo}.`, novo);
        }
        quadro(`Todos entraram: custo ${custo}, o mesmo do Kruskal neste grafo.`);
        return passos;
      },
    },

    scc: {
      titulo: "Componentes fortemente conexas com Tarjan",
      passos() {
        const nos = [[50, 55], [160, 55], [105, 155], [265, 55], [375, 55], [320, 155], [420, 155]];
        const ar = [[0, 1], [1, 2], [2, 0], [1, 3], [3, 4], [4, 5], [5, 3], [4, 6]];
        const adj = vizinhos(7, ar, true);
        const tin = Array(7).fill(-1);
        const low = Array(7).fill(0);
        const comp = Array(7).fill(-1);
        const pilha = [];
        const usada = new Set();
        const passos = [];
        let [t, nc] = [0, 0];
        const quadro = (u, txt, sai = [], volta = -1) =>
          passos.push({
            desenho: svg(456, 262, grafo(nos, ar, { dirigido: true, no: (i) => (i === u && comp[i] < 0 ? "ativo" : sai.includes(i) || comp[i] >= 0 ? "feito" : pilha.includes(i) ? "alvo" : ""), aresta: (i) => (i === volta ? "candidata" : usada.has(i) ? "feito" : ""), rotulo: (i) => (comp[i] >= 0 ? `comp ${comp[i]}` : tin[i] >= 0 ? `${tin[i]} / ${low[i]}` : "") }) + vetor(pilha, 216, { nome: "pilha de vértices sem componente", indices: false, classe: () => "alvo" })),
            texto: txt,
          });
        const dfs = (u) => {
          tin[u] = low[u] = t++;
          pilha.push(u);
          quadro(u, `Entra em ${u}: tin = low = ${tin[u]}, e ${u} vai para a pilha.${u ? "" : " Junto de cada vértice, lemos tin / low."}`);
          adj[u].forEach(([v, , e]) => {
            if (tin[v] < 0) {
              usada.add(e);
              dfs(v);
              const antes = low[u];
              low[u] = Math.min(low[u], low[v]);
              if (low[u] < antes) quadro(u, `Volta de ${v} para ${u}: a subárvore alcança mais alto, então low[${u}] = ${low[u]}.`);
            } else if (comp[v] < 0) {
              low[u] = Math.min(low[u], tin[v]);
              quadro(u, `A aresta ${u}→${v} chega a um vértice que ainda está na pilha: low[${u}] = tin[${v}] = ${low[u]}.`, [], e);
            }
          });
          if (low[u] === tin[u]) {
            const sai = pilha.splice(pilha.indexOf(u));
            sai.forEach((v) => (comp[v] = nc));
            quadro(u, `low[${u}] = tin[${u}]: ninguém daqui volta para antes de ${u}. ${sai.length > 1 ? `Saem da pilha ${sai.join(", ")}, que formam` : `${u} sai da pilha e forma sozinho`} a componente ${nc}.`, sai);
            nc++;
          }
        };
        dfs(0);
        quadro(-1, `São ${nc} componentes. A primeira a sair foi um sumidouro: elas saem em ordem topológica inversa.`);
        return passos;
      },
    },

    pontes: {
      titulo: "Pontes e articulações com tin e low",
      passos() {
        const nos = [[50, 60], [50, 160], [140, 110], [240, 110], [330, 60], [330, 160], [420, 60]];
        const ar = [[0, 1], [1, 2], [0, 2], [2, 3], [3, 4], [4, 5], [3, 5], [4, 6]];
        const adj = vizinhos(7, ar);
        const tin = Array(7).fill(-1);
        const low = Array(7).fill(0);
        const arvore = new Set();
        const ponte = new Set();
        const corte = new Set();
        const fim = new Set();
        const passos = [];
        let t = 0;
        const quadro = (u, txt, volta = -1) =>
          passos.push({
            desenho: svg(460, 206, grafo(nos, ar, { no: (i) => (i === u ? "ativo" : corte.has(i) ? "alvo" : fim.has(i) ? "feito" : ""), aresta: (i) => (ponte.has(i) ? "corte" : i === volta ? "candidata" : arvore.has(i) ? "feito" : ""), rotulo: (i) => (tin[i] >= 0 ? `${tin[i]} / ${low[i]}` : "") })),
            texto: txt,
          });
        const dfs = (u, pai) => {
          tin[u] = low[u] = t++;
          quadro(u, `Entra em ${u}: tin = low = ${tin[u]}.${u ? "" : " Junto de cada vértice, lemos tin / low."}`);
          let filhos = 0;
          adj[u].forEach(([v, , e]) => {
            if (e === pai) return;
            if (tin[v] < 0) {
              arvore.add(e);
              dfs(v, e);
              filhos++;
              low[u] = Math.min(low[u], low[v]);
              const p = low[v] > tin[u];
              const c = low[v] >= tin[u] && (pai >= 0 || filhos > 1);
              if (p) ponte.add(e);
              if (c) corte.add(u);
              const conta = `De volta a ${u}, vindo de ${v}: low[${v}] = ${low[v]} e tin[${u}] = ${tin[u]}.`;
              quadro(u, p ? `${conta} Como ${low[v]} > ${tin[u]}, ${u}–${v} é ponte${c ? `, e ${u} é articulação` : ""}.` : c ? `${conta} A subárvore de ${v} não passa de ${u}: ${u} é articulação, mas ${u}–${v} não é ponte.` : `${conta} Há um desvio, e ${u}–${v} não é ponte.${pai < 0 ? " A raiz só é articulação se tiver dois filhos." : ""}`);
            } else if (tin[v] < tin[u]) {
              low[u] = Math.min(low[u], tin[v]);
              quadro(u, `A aresta ${u}–${v} volta a um ancestral: low[${u}] = tin[${v}] = ${low[u]}.`, e);
            }
          });
          fim.add(u);
        };
        dfs(0, -1);
        quadro(-1, `Pontes, tracejadas: ${[...ponte].map((e) => ar[e].join("–")).sort().join(" e ")}. Articulações: ${[...corte].sort().join(", ")}.`);
        return passos;
      },
    },

    "euler-tour": {
      titulo: "Euler tour: a subárvore vira um intervalo",
      passos() {
        const nos = [[180, 28], [100, 92], [270, 92], [50, 156], [150, 156], [270, 156], [150, 220]];
        const ar = [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [4, 6]];
        const valor = [2, 5, 1, 3, 4, 6, 7];
        const filhos = nos.map((_, v) => ar.filter(([p]) => p === v).map(([, f]) => f));
        const tin = nos.map(() => -1);
        const tout = nos.map(() => -1);
        const ordem = [];
        const passos = [];
        const quadro = (u, t, sub = []) =>
          passos.push({
            desenho: svg(420, 346, grafo(nos, ar, { no: (i) => (sub.includes(i) ? "feito" : i === u ? "ativo" : tin[i] >= 0 && tout[i] < 0 ? "alvo" : "") }) + nos.map(([x, y], i) => (tin[i] < 0 ? "" : texto(x + 22, y + 5, `[${tin[i]}, ${tout[i] < 0 ? "?" : tout[i]})`, "rotulo forte esquerda contorno"))).join("") + vetor(nos.map((_, i) => ordem[i] ?? ""), 280, { x: 56, nome: "vértice em cada posição", classe: (i) => (sub.includes(ordem[i]) ? "feito" : u >= 0 && ordem[i] === u ? "ativo" : "") })),
            texto: t,
          });
        quadro(-1, "Uma DFS dá a cada vértice a próxima posição livre do vetor. Ao lado de cada um, escrevemos [tin, tout).");
        const dfs = (u) => {
          tin[u] = ordem.length;
          ordem.push(u);
          if (!filhos[u].length) {
            tout[u] = ordem.length;
            quadro(u, `Entra em ${u} na posição ${tin[u]}. É folha: já sai, com tout = ${tout[u]}.`);
            return;
          }
          quadro(u, `Entra em ${u} na posição ${tin[u]}. O tout só será conhecido na saída.`);
          filhos[u].forEach(dfs);
          tout[u] = ordem.length;
          quadro(u, `Sai de ${u}: a próxima posição livre é ${tout[u]}, então tout[${u}] = ${tout[u]}.`);
        };
        dfs(0);
        const sub = ordem.slice(tin[1], tout[1]);
        quadro(-1, `A subárvore de 1 é {${[...sub].sort().join(", ")}} e ocupa as posições de ${tin[1]} a ${tout[1] - 1}, sem buracos. Somar a subárvore é somar um intervalo.`, sub);
        quadro(-1, `6 está abaixo de 1? tin[1] = ${tin[1]} ≤ tin[6] = ${tin[6]} < tout[1] = ${tout[1]}: sim. E 5? tin[5] = ${tin[5]} não é menor que ${tout[1]}: não.`, sub);
        return passos;
      },
    },

    "edmonds-karp": {
      titulo: "Fluxo máximo de 0 a 7 com Edmonds-Karp",
      passos() {
        const nos = [[40, 105], [140, 45], [120, 165], [210, 165], [300, 165], [235, 45], [330, 45], [415, 105]];
        const ar = [[0, 1, 4], [0, 2, 3], [1, 4, 3], [1, 5, 2], [2, 3, 2], [3, 4, 3], [4, 7, 3], [5, 6, 4], [6, 7, 2]];
        const f = ar.map(() => 0);
        const passos = [];
        let total = 0;
        const quadro = (t, { cam = [], alcanca = [], corte = [] } = {}) =>
          passos.push({
            desenho: svg(456, 206, grafo(nos, ar.map(([u, v, c], i) => [u, v, `${f[i]}/${c}`]), { dirigido: true, raio: 14, no: (i) => (cam.some(({ de, para }) => de === i || para === i) ? "ativo" : alcanca.includes(i) ? "feito" : ""), aresta: (i) => (corte.includes(i) ? "corte" : cam.some((p) => p.e === i && p.volta) ? "candidata" : cam.some((p) => p.e === i) ? "feito" : "") })),
            texto: t,
          });
        quadro("Cada aresta mostra fluxo/capacidade. Queremos levar o máximo do vértice 0 até o 7.");
        for (;;) {
          const veio = Array(8).fill(null);
          const fila = [0];
          for (const u of fila)
            ar.forEach(([a, b, c], e) => {
              const passo = a === u && f[e] < c ? { de: a, para: b, e, volta: false, resta: c - f[e] } : b === u && f[e] > 0 ? { de: b, para: a, e, volta: true, resta: f[e] } : null;
              if (!passo || passo.para === 0 || veio[passo.para]) return;
              veio[passo.para] = passo;
              fila.push(passo.para);
            });
          if (!veio[7]) {
            const corte = ar.map((_, e) => e).filter((e) => fila.includes(ar[e][0]) && !fila.includes(ar[e][1]));
            quadro(`A BFS não chega mais ao 7: fluxo máximo ${total}. As arestas tracejadas, todas cheias, são um corte mínimo: ${corte.map((e) => ar[e][2]).join(" + ")} = ${corte.reduce((s, e) => s + ar[e][2], 0)}.`, { alcanca: fila, corte });
            return passos;
          }
          const cam = [];
          for (let v = 7; v; v = veio[v].de) cam.unshift(veio[v]);
          const g = Math.min(...cam.map((p) => p.resta));
          const volta = cam.find((p) => p.volta);
          quadro(`BFS: o caminho com menos arestas é ${[0, ...cam.map((p) => p.para)].join(", ")}. ${volta ? `De ${volta.de} para ${volta.para} ele anda ao contrário (tracejado), desfazendo fluxo. ` : ""}O gargalo é ${g}.`, { cam });
          cam.forEach((p) => (f[p.e] += p.volta ? -g : g));
          total += g;
          quadro(`${volta ? `O fluxo de ${volta.para} para ${volta.de} cai para ${f[volta.e]}, e o das outras arestas do caminho` : "O fluxo de cada aresta do caminho"} aumenta ${g}. Total: ${total}.`, { cam });
        }
      },
    },

    kuhn: {
      titulo: "Emparelhamento com o algoritmo de Kuhn",
      passos() {
        const nos = [0, 1, 2, 3].map((i) => [130, 30 + i * 58]).concat([0, 1, 2, 3].map((i) => [310, 30 + i * 58]));
        const nome = (i) => (i < 4 ? i : "abcd"[i - 4]);
        const ar = [[0, 4], [0, 5], [1, 4], [2, 5], [2, 6], [2, 7], [3, 6]];
        const par = {};
        const passos = [];
        let vis = new Set();
        let pilha = [];
        const quadro = (t, tentando = -1) =>
          passos.push({
            desenho: svg(440, 236, grafo(nos, ar, { nome, no: (i) => (pilha.includes(i) ? "ativo" : vis.has(i) ? "alvo" : ""), aresta: (i) => (i === tentando ? "candidata" : par[ar[i][1]] === ar[i][0] ? "feito" : "") })),
            texto: t,
          });
        quadro("À esquerda, quatro pessoas; à direita, o que cada uma aceita. Tentamos emparelhar uma pessoa por vez.");
        const tenta = (u) => {
          pilha.push(u);
          for (let e = 0; e < ar.length; e++) {
            const [a, v] = ar[e];
            if (a !== u || vis.has(v)) continue;
            vis.add(v);
            const dono = par[v];
            if (dono === undefined) quadro(`${u} tenta ${nome(v)}, que está livre.`, e);
            else quadro(`${u} tenta ${nome(v)}, que é de ${dono}. Será que ${dono} consegue outro?`, e);
            if (dono === undefined || tenta(dono)) {
              par[v] = u;
              return true;
            }
          }
          pilha.pop();
          quadro(`${u} não tem outra opção ainda não testada.${pilha.length ? ` Volta para ${pilha[pilha.length - 1]}, que tenta o próximo.` : ""}`);
          return false;
        };
        let total = 0;
        for (let u = 0; u < 4; u++) {
          vis = new Set();
          pilha = [];
          const ok = tenta(u);
          const mudou = pilha.length > 1;
          if (ok) total++;
          vis = new Set();
          pilha = [];
          quadro(ok ? `${mudou ? "Deu certo: cada um do caminho trocou de par" : `${u} fica com ele`}. Pares: ${Object.entries(par).map(([v, p]) => `${p}${nome(+v)}`).sort().join(", ")}.` : `${u} fica sem par.`);
        }
        quadro(`São ${total} pares. Ninguém que já tinha par ficou sem: só houve trocas.`);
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
