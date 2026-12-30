/* Fórmulas: as mesmas macros da apostila (\bigO, \floor, \mdc...). */
window.MathJax = {
  tex: {
    inlineMath: [["\\(", "\\)"]],
    displayMath: [["\\[", "\\]"]],
    processEscapes: true,
    macros: {
      bigO: ["\\mathcal{O}\\!\\left(#1\\right)", 1],
      bigTheta: ["\\Theta\\!\\left(#1\\right)", 1],
      bigOmega: ["\\Omega\\!\\left(#1\\right)", 1],
      floor: ["\\lfloor #1 \\rfloor", 1],
      ceil: ["\\lceil #1 \\rceil", 1],
      abs: ["\\lvert #1 \\rvert", 1],
      Floor: ["\\left\\lfloor #1 \\right\\rfloor", 1],
      Ceil: ["\\left\\lceil #1 \\right\\rceil", 1],
      Abs: ["\\left\\lvert #1 \\right\\rvert", 1],
      mdc: "\\operatorname{mdc}",
      mmc: "\\operatorname{mmc}",
      Mod: ["\\ (\\mathrm{mod}\\ #1)", 1],
      N: "\\mathbb{N}",
      Z: "\\mathbb{Z}",
      R: "\\mathbb{R}",
    },
  },
  chtml: { mtextInheritFont: true },
  startup: { pageReady: () => MathJax.startup.defaultPageReady().then(marcaLargas) },
  options: { ignoreHtmlClass: ".*|", processHtmlClass: "arithmatex" },
};

/* Em telas estreitas, a fórmula mais larga que o texto ganha rolagem própria. */
function marcaLargas() {
  const formulas = [...document.querySelectorAll("span.arithmatex")];
  formulas.forEach((f) => f.classList.remove("arithmatex--larga"));
  const largas = formulas.filter((f) => f.offsetWidth > (f.closest("p, li, td, th, figcaption, div")?.clientWidth ?? Infinity));
  largas.forEach((f) => f.classList.add("arithmatex--larga"));
}
window.addEventListener("resize", marcaLargas);

/* Problemas resolvidos: guardados no navegador e, para quem entra com uma conta,
   sincronizados por conta.js, que escuta o evento "progresso". */
const Resolvidos = {
  chave: "guia-utfpr:resolvidos",
  le() {
    try {
      return new Set(JSON.parse(localStorage.getItem(this.chave)) || []);
    } catch {
      return new Set();
    }
  },
  grava(conjunto) {
    try {
      localStorage.setItem(this.chave, JSON.stringify([...conjunto]));
    } catch {
      /* navegação privada: as marcas valem só nesta página */
    }
    document.dispatchEvent(new Event("progresso"));
  },
  /* Lê de novo antes de gravar: outra aba pode ter mudado as marcas. */
  marca(url, feito) {
    const conjunto = this.le();
    if (feito) conjunto.add(url);
    else conjunto.delete(url);
    this.grava(conjunto);
    document.querySelectorAll(".problema__feito").forEach((caixa) => {
      if (caixa.dataset.problema === url) caixa.checked = feito;
    });
  },
};

document.addEventListener("DOMContentLoaded", () => {
  const caixas = document.querySelectorAll(".problema__feito");

  const formulario = document.getElementById("filtros");
  const filtra = () => {
    if (!formulario) return;
    const f = formulario.elements;
    const semAcento = (s) => s.toLowerCase().normalize("NFD").replace(/[\u0300-\u036f]/g, "");
    const palavras = semAcento(f.texto.value).split(/\s+/).filter(Boolean);
    let visiveis = 0;
    let resolvidos = 0;
    document.querySelectorAll(".grupo-problemas").forEach((grupo) => {
      let noGrupo = 0;
      grupo.querySelectorAll(".problema").forEach((item) => {
        const d = item.dataset;
        const feito = item.querySelector(".problema__feito").checked;
        const texto = semAcento(d.texto);
        const mostra =
          (!f.capitulo.value || d.capitulo === f.capitulo.value) &&
          (!f.nivel.value || d.nivel === f.nivel.value) &&
          (!f.editorial.value || (f.editorial.value === "pt" ? d.editorial === "pt" : d.editorial !== "")) &&
          (!f.situacao.value || (f.situacao.value === "feito") === feito) &&
          palavras.every((p) => texto.includes(p));
        item.hidden = !mostra;
        noGrupo += mostra;
        resolvidos += mostra && feito;
      });
      grupo.hidden = !noGrupo;
      visiveis += noGrupo;
    });
    document.getElementById("filtros-total").textContent = visiveis
      ? `${visiveis} ${visiveis === 1 ? "problema" : "problemas"}, ${resolvidos} ${resolvidos === 1 ? "resolvido" : "resolvidos"}`
      : "Nenhum problema com esses filtros. Limpe a busca ou escolha outro nível.";
  };

  const marcaCaixas = () => {
    const feitos = Resolvidos.le();
    caixas.forEach((caixa) => {
      caixa.checked = feitos.has(caixa.dataset.problema);
    });
  };
  marcaCaixas();
  document.addEventListener("change", (e) => {
    if (!e.target.matches(".problema__feito")) return;
    Resolvidos.marca(e.target.dataset.problema, e.target.checked);
    filtra();
  });

  if (formulario) {
    formulario.addEventListener("input", filtra);
    formulario.addEventListener("submit", (e) => e.preventDefault());
    filtra();
  }

  /* Ao voltar para a página ou marcar em outra aba ou aparelho, tudo acompanha. */
  window.addEventListener("storage", () => {
    marcaCaixas();
    filtra();
  });
  encheBaloes();
  window.addEventListener("pageshow", (e) => e.persisted && encheBaloes());
  window.addEventListener("storage", encheBaloes);
});

/* Quadro da página inicial: a cor sobe na proporção dos problemas resolvidos do
   capítulo. O primeiro já cobre o bico do balão, para o começo ser visível,
   e o topo só fecha com o último. */
function encheBaloes() {
  const VAZIO = 58;
  const NUMERO = 24; /* pouco acima da base do número */
  const BICO = 40;
  const QUASE = 6;
  const CHEIO = 0;
  const feitos = Resolvidos.le();
  document.querySelectorAll(".capitulo__dados[data-urls]").forEach((dados) => {
    const urls = dados.dataset.urls.split(" ").filter(Boolean);
    const n = urls.filter((u) => feitos.has(u)).length;
    const completo = n > 0 && n === urls.length;
    const nivel = completo ? CHEIO : n ? BICO - (BICO - QUASE) * (n / urls.length) : VAZIO;
    const capitulo = dados.closest(".capitulo");
    capitulo.querySelector(".balao__nivel").setAttribute("y", nivel);
    capitulo.classList.toggle("capitulo--numero-coberto", nivel < NUMERO);
    capitulo.classList.toggle("capitulo--completo", completo);
    dados.dataset.total ??= dados.textContent;
    const resolvidos = completo ? "todos resolvidos" : `${n} ${n === 1 ? "resolvido" : "resolvidos"}`;
    dados.textContent = n ? `${dados.dataset.total}, ${resolvidos}` : dados.dataset.total;
  });
}

/* Índice da página: o item de uma prova fechada também abre a prova. */
function abreDestino() {
  const alvo = document.getElementById(decodeURIComponent(location.hash.slice(1)));
  if (alvo?.matches("details.contest")) alvo.open = true;
}
document.addEventListener("click", (e) => {
  const link = e.target.closest?.('.md-nav--secondary a[href^="#"]');
  if (link) setTimeout(abreDestino);
});
window.addEventListener("hashchange", abreDestino);
document.addEventListener("DOMContentLoaded", abreDestino);
