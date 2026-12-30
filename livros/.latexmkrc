# Configuração do latexmk (usada por "make" ou diretamente: latexmk)
$pdf_mode = 1;                     # pdfLaTeX
$out_dir  = 'build';               # arquivos auxiliares e PDF em build/
$bibtex_use = 2;                   # roda biber quando necessário
# Índice remissivo. O latexmk roda o makeindex dentro de build/, então o
# estilo precisa de caminho absoluto.
use Cwd qw(getcwd);
$makeindex = 'makeindex -s "' . getcwd() . '/config/indice.ist" %O -o %D %S';
# %P = %S, precedido do código de -pretex (variações do Makefile)
$pdflatex = 'pdflatex -interaction=nonstopmode -file-line-error -synctex=1 %O %P';
@default_files = ('apostila.tex');   # "make todos" compila também os outros livros

# \include grava um .aux por capítulo dentro da pasta de saída; as
# subpastas precisam existir antes da compilação. Cada variação da
# apostila tem a sua pasta (o Makefile usa -outdir): se compartilhassem
# os .aux dos capítulos, uma variação forçaria a outra a recompilar.
use File::Path qw(make_path);
foreach my $o ('build', 'build/limpo', 'build/impressao') {
    foreach my $d (glob('capitulos/*'), glob('apendices/*')) {
        make_path("$o/$d") if -d $d;
    }
}
# Editoriais Comentados (make editoriais): build/editoriais/editoriais/<id>
foreach my $d ('editoriais', glob('editoriais/*')) {
    make_path("build/editoriais/$d") if -d $d;
}
# Livro de exercícios (make pratica): build/pratica/pratica/NN-nome
foreach my $d (glob('pratica/*')) {
    make_path("build/pratica/$d") if -d $d;
}
