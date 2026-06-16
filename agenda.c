/*
 * Agenda de Contatos - Arvore Binaria de Busca (ABB)
 *
 * Compile:  gcc -std=c11 -o agenda agenda.c
 * Execute:  ./agenda
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Tamanho maximo dos campos */
#define MAX_NOME    100
#define MAX_TEL      20
#define MAX_EMAIL   100

/* Cada no guarda os dados de um contato e aponta para os filhos */
typedef struct No {
    char nome[MAX_NOME];
    char telefone[MAX_TEL];
    char email[MAX_EMAIL];
    struct No *esquerda;
    struct No *direita;
} No;

/* A arvore em si: guarda a raiz, o total de contatos e o ultimo inserido */
typedef struct {
    No   *raiz;
    char  ultimo[MAX_NOME];
    int   total;
} ABB;


/* -------------------------------------------------------
 *  Utilitarios de string
 * ------------------------------------------------------- */

/* Converte string para minusculo in-place */
void strToLower(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

/* Capitaliza cada palavra: "ana souza" -> "Ana Souza" */
void capitalizar(char *dest, const char *src) {
    int novaP = 1;
    int i = 0;
    for (; *src; src++, i++) {
        if (*src == ' ') {
            dest[i] = ' ';
            novaP = 1;
        } else if (novaP) {
            dest[i] = (char)toupper((unsigned char)*src);
            novaP = 0;
        } else {
            dest[i] = (char)tolower((unsigned char)*src);
        }
    }
    dest[i] = '\0';
}

/* Pega as duas primeiras iniciais do nome em maiusculo */
void iniciais(char *dest, const char *nome) {
    int count = 0;
    int novaP = 1;
    dest[0] = '\0';
    for (; *nome && count < 2; nome++) {
        if (*nome == ' ') {
            novaP = 1;
        } else if (novaP) {
            dest[count++] = (char)toupper((unsigned char)*nome);
            novaP = 0;
        }
    }
    dest[count] = '\0';
}

/* Remove espacos do inicio e do fim da string */
void trim(char *s) {
    char *p = s;
    while (isspace((unsigned char)*p)) p++;
    memmove(s, p, strlen(p) + 1);
    int len = (int)strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';
}

/* Le uma linha do teclado sem incluir o Enter */
void lerLinha(char *buf, int tam) {
    if (fgets(buf, tam, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

/* Compara dois nomes ignorando maiusculas/minusculas */
int cmpNomes(const char *a, const char *b) {
    char la[MAX_NOME], lb[MAX_NOME];
    strncpy(la, a, MAX_NOME - 1); la[MAX_NOME-1] = '\0';
    strncpy(lb, b, MAX_NOME - 1); lb[MAX_NOME-1] = '\0';
    strToLower(la);
    strToLower(lb);
    return strcmp(la, lb);
}


/* -------------------------------------------------------
 *  Criacao de no
 * ------------------------------------------------------- */
No *criarNo(const char *nome, const char *tel, const char *email) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) { fprintf(stderr, "Erro: memoria insuficiente.\n"); exit(1); }
    strncpy(novo->nome,     nome,  MAX_NOME  - 1);  novo->nome[MAX_NOME-1]   = '\0';
    strncpy(novo->telefone, tel,   MAX_TEL   - 1);  novo->telefone[MAX_TEL-1] = '\0';
    strncpy(novo->email,    email, MAX_EMAIL - 1);  novo->email[MAX_EMAIL-1]  = '\0';
    novo->esquerda = NULL;
    novo->direita  = NULL;
    return novo;
}


/* -------------------------------------------------------
 *  Insercao na ABB
 * ------------------------------------------------------- */

/* Funcao recursiva - desce na arvore ate achar o lugar certo */
No *_inserir(No *no, const char *nome, const char *tel, const char *email, int *ok) {
    if (!no) {
        *ok = 1;
        return criarNo(nome, tel, email);
    }
    int c = cmpNomes(nome, no->nome);
    if (c < 0)
        no->esquerda = _inserir(no->esquerda, nome, tel, email, ok);
    else if (c > 0)
        no->direita  = _inserir(no->direita,  nome, tel, email, ok);
    else
        *ok = 0; /* nome ja existe, nao insere */
    return no;
}

/* Interface publica para inserir um contato */
int abbInserir(ABB *abb, const char *nome, const char *tel, const char *email) {
    int ok = 0;
    abb->raiz = _inserir(abb->raiz, nome, tel, email, &ok);
    if (ok) {
        strncpy(abb->ultimo, nome, MAX_NOME - 1);
        abb->ultimo[MAX_NOME-1] = '\0';
        abb->total++;
    }
    return ok;
}


/* -------------------------------------------------------
 *  Busca na ABB
 * ------------------------------------------------------- */
No *abbBuscar(No *no, const char *nome) {
    if (!no) return NULL;
    int c = cmpNomes(nome, no->nome);
    if (c == 0) return no;
    if (c < 0)  return abbBuscar(no->esquerda, nome);
    return abbBuscar(no->direita, nome);
}


/* -------------------------------------------------------
 *  Auxiliares para encontrar o menor e o maior no
 * ------------------------------------------------------- */

/* Vai sempre para a esquerda ate o fim */
No *menorNo(No *no) {
    while (no->esquerda) no = no->esquerda;
    return no;
}

/* Vai sempre para a direita ate o fim */
No *maiorNo(No *no) {
    while (no->direita) no = no->direita;
    return no;
}


/* -------------------------------------------------------
 *  Remocao na ABB
 * ------------------------------------------------------- */
No *_remover(No *no, const char *nome, int *ok) {
    if (!no) return NULL;
    int c = cmpNomes(nome, no->nome);
    if (c < 0) {
        no->esquerda = _remover(no->esquerda, nome, ok);
    } else if (c > 0) {
        no->direita = _remover(no->direita, nome, ok);
    } else {
        *ok = 1;
        /* sem filhos: remove direto */
        if (!no->esquerda && !no->direita) {
            free(no);
            return NULL;
        }
        /* so filho direito */
        if (!no->esquerda) {
            No *tmp = no->direita;
            free(no);
            return tmp;
        }
        /* so filho esquerdo */
        if (!no->direita) {
            No *tmp = no->esquerda;
            free(no);
            return tmp;
        }
        /* dois filhos: substitui pelo sucessor (menor da subarvore direita) */
        No *suc = menorNo(no->direita);
        strncpy(no->nome,     suc->nome,     MAX_NOME  - 1);
        strncpy(no->telefone, suc->telefone, MAX_TEL   - 1);
        strncpy(no->email,    suc->email,    MAX_EMAIL - 1);
        no->direita = _remover(no->direita, suc->nome, &(int){0});
    }
    return no;
}

int abbRemover(ABB *abb, const char *nome) {
    int ok = 0;
    abb->raiz = _remover(abb->raiz, nome, &ok);
    if (ok) {
        abb->total--;
        /* se o removido era o ultimo, atualiza o campo */
        if (strcmp(abb->ultimo, nome) == 0) {
            if (abb->raiz) {
                No *m = maiorNo(abb->raiz);
                strncpy(abb->ultimo, m->nome, MAX_NOME - 1);
            } else {
                abb->ultimo[0] = '\0';
            }
        }
    }
    return ok;
}


/* -------------------------------------------------------
 *  Percurso em ordem (A-Z)
 * ------------------------------------------------------- */
void _emOrdem(No *no, void (*callback)(No *, void *), void *ctx) {
    if (!no) return;
    _emOrdem(no->esquerda, callback, ctx);
    callback(no, ctx);
    _emOrdem(no->direita,  callback, ctx);
}

void abbEmOrdem(ABB *abb, void (*callback)(No *, void *), void *ctx) {
    _emOrdem(abb->raiz, callback, ctx);
}


/* -------------------------------------------------------
 *  Liberar toda a memoria da arvore
 * ------------------------------------------------------- */
void _liberarArvore(No *no) {
    if (!no) return;
    _liberarArvore(no->esquerda);
    _liberarArvore(no->direita);
    free(no);
}

void abbLiberar(ABB *abb) {
    _liberarArvore(abb->raiz);
    abb->raiz = NULL;
    abb->total = 0;
    abb->ultimo[0] = '\0';
}


/* -------------------------------------------------------
 *  Validacoes de entrada
 * ------------------------------------------------------- */

/* Nome precisa ter pelo menos duas palavras com 2+ letras cada */
int validarNome(const char *nome) {
    int palavras = 0, emPalavra = 0, lenAtual = 0;
    if (!nome || !*nome) return 0;
    for (const char *p = nome; *p; p++) {
        if (isalpha((unsigned char)*p) || *p == '\'' || *p == '-') {
            emPalavra = 1;
            lenAtual++;
        } else if (*p == ' ') {
            if (emPalavra && lenAtual >= 2) palavras++;
            emPalavra = 0;
            lenAtual  = 0;
        } else {
            return 0; /* caractere invalido */
        }
    }
    if (emPalavra && lenAtual >= 2) palavras++;
    return palavras >= 2;
}

/* Aceita telefone com 10 ou 11 digitos, DDD nao pode comecar com 0 */
int validarTelefone(const char *tel) {
    char digits[20];
    int n = 0;
    for (const char *p = tel; *p && n < 19; p++)
        if (isdigit((unsigned char)*p)) digits[n++] = *p;
    digits[n] = '\0';
    if (n != 10 && n != 11) return 0;
    if (digits[0] < '1') return 0;
    return 1;
}

/* E-mail e opcional; se informado, precisa ter @ e ponto depois */
int validarEmail(const char *email) {
    if (!email || !*email) return 1;
    const char *at = strchr(email, '@');
    if (!at || at == email) return 0;
    const char *dot = strchr(at + 1, '.');
    if (!dot || dot == at + 1 || *(dot + 1) == '\0') return 0;
    return 1;
}

/* Formata os digitos no padrao (XX) XXXXX-XXXX */
void mascaraTel(const char *entrada, char *saida) {
    char d[20];
    int n = 0;
    for (const char *p = entrada; *p && n < 11; p++)
        if (isdigit((unsigned char)*p)) d[n++] = *p;
    d[n] = '\0';

    if (n == 11)
        sprintf(saida, "(%c%c) %c%c%c%c%c-%c%c%c%c",
            d[0],d[1], d[2],d[3],d[4],d[5],d[6], d[7],d[8],d[9],d[10]);
    else if (n == 10)
        sprintf(saida, "(%c%c) %c%c%c%c-%c%c%c%c",
            d[0],d[1], d[2],d[3],d[4],d[5], d[6],d[7],d[8],d[9]);
    else
        strcpy(saida, entrada);
}


/* -------------------------------------------------------
 *  Cores ANSI para o terminal
 * ------------------------------------------------------- */
#define COR_RESET   "\033[0m"
#define COR_AZUL    "\033[1;34m"
#define COR_VERDE   "\033[1;32m"
#define COR_VERM    "\033[1;31m"
#define COR_AMAR    "\033[1;33m"
#define COR_CINZA   "\033[0;90m"
#define COR_BRANCO  "\033[1;37m"
#define COR_CIANO   "\033[1;36m"
#define COR_MAGENTA "\033[1;35m"
#define BG_AZUL     "\033[44m"
#define BG_RESET    "\033[49m"

/* Limpa a tela */
void limparTela(void) {
    printf("\033[2J\033[H");
}

/* Desenha uma linha horizontal colorida */
void linha(int largura, const char *cor) {
    printf("%s", cor);
    for (int i = 0; i < largura; i++) printf("-");
    printf("%s\n", COR_RESET);
}

/* Cabecalho exibido no topo de cada tela */
void imprimirHeader(ABB *abb) {
    char ini_buf[4];
    iniciais(ini_buf, abb->total > 0 && abb->raiz ? abb->raiz->nome : "");

    printf("\n");
    printf("%s+==========================================+%s\n", COR_AZUL, COR_RESET);
    printf("%s|%s      " COR_BRANCO "MINHA AGENDA DE CONTATOS" COR_RESET "          %s|%s\n", COR_AZUL, COR_RESET, COR_AZUL, COR_RESET);
    printf("%s+==========================================+%s\n", COR_AZUL, COR_RESET);

    /* Conta quantas letras iniciais distintas existem na agenda */
    int letras = 0;
    {
        char vistas[26] = {0};
        void contarLetras(No *no) {
            if (!no) return;
            contarLetras(no->esquerda);
            int idx = toupper((unsigned char)no->nome[0]) - 'A';
            if (idx >= 0 && idx < 26 && !vistas[idx]) { vistas[idx] = 1; letras++; }
            contarLetras(no->direita);
        }
        contarLetras(abb->raiz);
    }

    char ini_ultimo[4] = "-";
    if (abb->ultimo[0]) iniciais(ini_ultimo, abb->ultimo);

    printf("%s|%s  " COR_CIANO "Total: %s%-4d%s" COR_RESET
           "  " COR_VERDE "Letras: %s%-3d%s" COR_RESET
           "  " COR_AMAR  "Ultimo: %s%-4s%s" COR_RESET
           "  %s|%s\n",
           COR_AZUL, COR_RESET,
           COR_BRANCO, abb->total, COR_RESET,
           COR_BRANCO, letras,     COR_RESET,
           COR_BRANCO, ini_ultimo, COR_RESET,
           COR_AZUL, COR_RESET);

    printf("%s+==========================================+%s\n\n", COR_AZUL, COR_RESET);
}

/* Exibe um contato na lista, com separador por letra inicial */
void imprimirContato(No *no, void *ctx) {
    char *letraAtual = (char *)ctx;

    char primeiraLetra = (char)toupper((unsigned char)no->nome[0]);
    if (primeiraLetra != *letraAtual) {
        *letraAtual = primeiraLetra;
        printf("\n  %s%c%s  %s--------------------------------%s\n",
               COR_AZUL, primeiraLetra, COR_RESET,
               COR_CINZA, COR_RESET);
    }

    char ini_buf[4];
    iniciais(ini_buf, no->nome);

    /* Avatar com as iniciais */
    printf("  %s[%s]%s  ", COR_AZUL, ini_buf, COR_RESET);

    /* Nome e telefone na mesma linha */
    printf("%s%-28s%s  %s%s%s\n",
           COR_BRANCO, no->nome, COR_RESET,
           COR_CINZA,  no->telefone, COR_RESET);

    /* E-mail so aparece se foi informado */
    if (no->email[0]) {
        printf("         %s%s%s\n", COR_CINZA, no->email, COR_RESET);
    }
}

/* Lista todos os contatos em ordem A-Z */
void listarContatos(ABB *abb) {
    if (abb->total == 0) {
        printf("\n  %sAgenda vazia.%s\n", COR_CINZA, COR_RESET);
        printf("  %sUse a opcao 1 para adicionar o primeiro contato.%s\n\n", COR_CINZA, COR_RESET);
        return;
    }
    char letraAtual = '\0';
    abbEmOrdem(abb, imprimirContato, &letraAtual);
    printf("\n");
}


/* -------------------------------------------------------
 *  Busca com destaque do trecho encontrado
 * ------------------------------------------------------- */
typedef struct { const char *query; int encontrados; } CtxBusca;

void imprimirContatoBusca(No *no, void *ctx) {
    CtxBusca *b = (CtxBusca *)ctx;
    char nomeLower[MAX_NOME], queryLower[MAX_NOME];
    strncpy(nomeLower,  no->nome, MAX_NOME - 1); strToLower(nomeLower);
    strncpy(queryLower, b->query, MAX_NOME - 1); strToLower(queryLower);

    if (!strstr(nomeLower, queryLower)) return; /* nao bate com a busca */

    b->encontrados++;
    char ini_buf[4];
    iniciais(ini_buf, no->nome);

    printf("  %s[%s]%s  ", COR_AZUL, ini_buf, COR_RESET);

    /* Destaca a parte do nome que casou com a busca */
    char *encontrado = strstr(nomeLower, queryLower);
    if (encontrado) {
        int antes = (int)(encontrado - nomeLower);
        int tamQ  = (int)strlen(queryLower);
        printf("%s%.*s%s", COR_BRANCO, antes, no->nome, COR_RESET);
        printf("%s\033[7m%.*s\033[27m%s", COR_AZUL, tamQ, no->nome + antes, COR_RESET);
        printf("%s%s%s", COR_BRANCO, no->nome + antes + tamQ, COR_RESET);
    } else {
        printf("%s%s%s", COR_BRANCO, no->nome, COR_RESET);
    }

    printf("  %s%s%s\n", COR_CINZA, no->telefone, COR_RESET);
    if (no->email[0])
        printf("         %s%s%s\n", COR_CINZA, no->email, COR_RESET);
}

void buscarContato(ABB *abb) {
    char query[MAX_NOME];
    printf("\n  %sDigite o nome (ou parte) para buscar:%s ", COR_CIANO, COR_RESET);
    lerLinha(query, MAX_NOME);
    trim(query);

    if (!query[0]) { printf("  %sBusca cancelada.%s\n", COR_CINZA, COR_RESET); return; }

    printf("\n  %sResultados para \"%s\":%s\n", COR_CINZA, query, COR_RESET);
    linha(44, COR_CINZA);

    CtxBusca ctx = { query, 0 };
    abbEmOrdem(abb, imprimirContatoBusca, &ctx);

    if (ctx.encontrados == 0)
        printf("  %sNenhum contato encontrado.%s\n", COR_CINZA, COR_RESET);
    else
        printf("\n  %s%d contato(s) encontrado(s).%s\n", COR_VERDE, ctx.encontrados, COR_RESET);
}


/* -------------------------------------------------------
 *  Adicionar novo contato
 * ------------------------------------------------------- */
void adicionarContato(ABB *abb) {
    char buf[MAX_NOME];
    char nome[MAX_NOME], tel[MAX_TEL], telFmt[MAX_TEL], email[MAX_EMAIL];

    printf("\n");
    linha(44, COR_AZUL);
    printf("  %sNOVO CONTATO%s\n", COR_AZUL, COR_RESET);
    linha(44, COR_AZUL);

    /* Coleta o nome */
    while (1) {
        printf("  %sNome completo:%s ", COR_CIANO, COR_RESET);
        lerLinha(buf, MAX_NOME);
        trim(buf);
        if (!*buf) { printf("  %sNome e obrigatorio.%s\n", COR_VERM, COR_RESET); continue; }
        if (!validarNome(buf)) {
            printf("  %sInforme nome e sobrenome (so letras, minimo 2 palavras).%s\n", COR_VERM, COR_RESET);
            continue;
        }
        capitalizar(nome, buf);
        printf("  %sNome valido.%s\n", COR_VERDE, COR_RESET);
        break;
    }

    /* Coleta o telefone */
    while (1) {
        printf("  %sTelefone %s(ex: 11999990000 ou (11) 99999-0000)%s: ", COR_CIANO, COR_CINZA, COR_RESET);
        lerLinha(buf, MAX_TEL);
        trim(buf);
        if (!*buf) { printf("  %sTelefone e obrigatorio.%s\n", COR_VERM, COR_RESET); continue; }
        mascaraTel(buf, telFmt);
        if (!validarTelefone(buf)) {
            printf("  %sFormato invalido. Ex: (11) 99999-0000%s\n", COR_VERM, COR_RESET);
            continue;
        }
        strncpy(tel, telFmt, MAX_TEL - 1); tel[MAX_TEL-1] = '\0';
        printf("  %sTelefone: %s%s\n", COR_VERDE, tel, COR_RESET);
        break;
    }

    /* Coleta o e-mail (campo opcional) */
    while (1) {
        printf("  %sE-mail %s(opcional - Enter para pular)%s: ", COR_CIANO, COR_CINZA, COR_RESET);
        lerLinha(buf, MAX_EMAIL);
        trim(buf);
        if (!*buf) { email[0] = '\0'; printf("  %s(sem e-mail)%s\n", COR_CINZA, COR_RESET); break; }
        if (!validarEmail(buf)) {
            printf("  %sE-mail invalido.%s\n", COR_VERM, COR_RESET);
            continue;
        }
        strncpy(email, buf, MAX_EMAIL - 1); email[MAX_EMAIL-1] = '\0';
        strToLower(email);
        printf("  %sE-mail valido.%s\n", COR_VERDE, COR_RESET);
        break;
    }

    /* Tenta inserir na arvore */
    if (!abbInserir(abb, nome, tel, email)) {
        printf("\n  %s\"%s\" ja existe na agenda.%s\n\n", COR_VERM, nome, COR_RESET);
    } else {
        printf("\n  %s%s adicionado com sucesso!%s\n\n", COR_VERDE, nome, COR_RESET);
    }
}


/* -------------------------------------------------------
 *  Remover contato
 * ------------------------------------------------------- */
void removerContato(ABB *abb) {
    char buf[MAX_NOME];
    printf("\n  %sREMOVER CONTATO%s\n", COR_VERM, COR_RESET);
    printf("  %sDigite o nome exato:%s ", COR_CIANO, COR_RESET);
    lerLinha(buf, MAX_NOME);
    trim(buf);

    if (!*buf) { printf("  %sCancelado.%s\n", COR_CINZA, COR_RESET); return; }

    /* Verifica se o contato existe antes de perguntar confirmacao */
    No *encontrado = abbBuscar(abb->raiz, buf);
    if (!encontrado) {
        printf("  %s\"%s\" nao encontrado.%s\n\n", COR_VERM, buf, COR_RESET);
        return;
    }

    printf("  %sConfirma remocao de %s\"%s\"%s%s? (s/N): %s",
           COR_AMAR, COR_BRANCO, encontrado->nome, COR_RESET, COR_AMAR, COR_RESET);
    char conf[4];
    lerLinha(conf, 4);
    if (conf[0] != 's' && conf[0] != 'S') {
        printf("  %sCancelado.%s\n\n", COR_CINZA, COR_RESET);
        return;
    }

    abbRemover(abb, encontrado->nome);
    printf("  %s\"%s\" removido.%s\n\n", COR_VERDE, buf, COR_RESET);
}


/* -------------------------------------------------------
 *  Listar em ordem inversa (Z-A)
 * ------------------------------------------------------- */
void _emOrdemInversa(No *no, void (*callback)(No *, void *), void *ctx) {
    if (!no) return;
    _emOrdemInversa(no->direita, callback, ctx);
    callback(no, ctx);
    _emOrdemInversa(no->esquerda, callback, ctx);
}

void listarInverso(ABB *abb) {
    if (abb->total == 0) {
        printf("\n  %sAgenda vazia.%s\n\n", COR_CINZA, COR_RESET);
        return;
    }
    printf("\n  %sLista Z-A:%s\n\n", COR_AZUL, COR_RESET);
    char letraAtual = '\0';
    _emOrdemInversa(abb->raiz, imprimirContato, &letraAtual);
    printf("\n");
}


/* -------------------------------------------------------
 *  Visualizacao grafica da arvore no terminal
 * ------------------------------------------------------- */
void _imprimirArvore(No *no, int nivel, const char *prefixo, int ehDireito) {
    if (!no) return;
    char novoPrefixo[256];

    printf("%s", prefixo);
    printf("%s", ehDireito ? "\\-- " : "|-- ");

    char ini_buf[4];
    iniciais(ini_buf, no->nome);
    printf("%s[%s] %s%s\n", COR_AZUL, ini_buf, no->nome, COR_RESET);

    /* Monta o prefixo para os filhos deste no */
    snprintf(novoPrefixo, sizeof(novoPrefixo), "%s%s",
             prefixo, ehDireito ? "    " : "|   ");

    if (no->esquerda || no->direita) {
        if (no->esquerda)
            _imprimirArvore(no->esquerda, nivel + 1, novoPrefixo, !no->direita);
        if (no->direita)
            _imprimirArvore(no->direita,  nivel + 1, novoPrefixo, 1);
    }
}

void visualizarArvore(ABB *abb) {
    printf("\n  %sESTRUTURA DA ARVORE BINARIA:%s\n\n", COR_VERDE, COR_RESET);
    if (!abb->raiz) {
        printf("  %s(arvore vazia)%s\n\n", COR_CINZA, COR_RESET);
        return;
    }
    char ini_buf[4];
    iniciais(ini_buf, abb->raiz->nome);
    printf("  %s[%s] %s%s  %s<- raiz%s\n",
           COR_AZUL, ini_buf, abb->raiz->nome, COR_RESET,
           COR_CINZA, COR_RESET);

    if (abb->raiz->esquerda)
        _imprimirArvore(abb->raiz->esquerda, 1, "  ", !abb->raiz->direita);
    if (abb->raiz->direita)
        _imprimirArvore(abb->raiz->direita,  1, "  ", 1);
    printf("\n");
}


/* -------------------------------------------------------
 *  Menu principal
 * ------------------------------------------------------- */
void imprimirMenu(void) {
    printf("  %s+-------------------------------------+%s\n", COR_AZUL, COR_RESET);
    printf("  %s|%s  %s1%s  Adicionar contato                %s|%s\n", COR_AZUL, COR_RESET, COR_VERDE,  COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s2%s  Listar contatos (A-Z)            %s|%s\n", COR_AZUL, COR_RESET, COR_CIANO,  COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s3%s  Listar contatos (Z-A)            %s|%s\n", COR_AZUL, COR_RESET, COR_CIANO,  COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s4%s  Buscar contato                   %s|%s\n", COR_AZUL, COR_RESET, COR_AMAR,   COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s5%s  Remover contato                  %s|%s\n", COR_AZUL, COR_RESET, COR_VERM,   COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s6%s  Visualizar arvore                %s|%s\n", COR_AZUL, COR_RESET, COR_MAGENTA,COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s|%s  %s0%s  Sair                             %s|%s\n", COR_AZUL, COR_RESET, COR_CINZA,  COR_RESET, COR_AZUL, COR_RESET);
    printf("  %s+-------------------------------------+%s\n", COR_AZUL, COR_RESET);
    printf("\n  %sEscolha:%s ", COR_BRANCO, COR_RESET);
}

/* Aguarda o usuario pressionar Enter para continuar */
void pausar(void) {
    printf("  %sPressione Enter para continuar...%s", COR_CINZA, COR_RESET);
    char buf[4];
    lerLinha(buf, 4);
}


/* -------------------------------------------------------
 *  Contatos de exemplo para demonstracao
 * ------------------------------------------------------- */
void carregarExemplos(ABB *abb) {
    abbInserir(abb, "Ana Souza",       "(11) 91234-5678", "ana@email.com");
    abbInserir(abb, "Bruno Lima",      "(21) 98765-4321", "bruno@email.com");
    abbInserir(abb, "Carlos Mendes",   "(31) 93344-5566", "");
    abbInserir(abb, "Diana Ferreira",  "(41) 97788-9900", "diana@email.com");
    abbInserir(abb, "Eduardo Santos",  "(51) 92233-4455", "");
    abbInserir(abb, "Fernanda Costa",  "(61) 95566-7788", "fernanda@email.com");
    abbInserir(abb, "Gabriel Rocha",   "(71) 94455-6677", "");
    abbInserir(abb, "Helena Alves",    "(81) 93322-1100", "helena@email.com");
    abbInserir(abb, "Igor Pereira",    "(91) 99988-7766", "igor@email.com");
    abbInserir(abb, "Julia Martins",   "(85) 91122-3344", "");
}


/* -------------------------------------------------------
 *  Funcao principal
 * ------------------------------------------------------- */
int main(void) {
    ABB abb = { NULL, "", 0 };

    limparTela();
    printf("\n  %sAGENDA DE CONTATOS - C + Arvore Binaria%s\n\n", COR_AZUL, COR_RESET);
    printf("  %sDeseja carregar contatos de exemplo para demo? (s/N):%s ", COR_CIANO, COR_RESET);
    char resp[4];
    lerLinha(resp, 4);
    if (resp[0] == 's' || resp[0] == 'S') {
        carregarExemplos(&abb);
        printf("  %s10 contatos de exemplo carregados.%s\n", COR_VERDE, COR_RESET);
        pausar();
    }

    char opcao[4];
    int rodando = 1;

    while (rodando) {
        limparTela();
        imprimirHeader(&abb);
        imprimirMenu();
        lerLinha(opcao, 4);
        trim(opcao);

        switch (opcao[0]) {
            case '1':
                adicionarContato(&abb);
                pausar();
                break;
            case '2':
                limparTela();
                imprimirHeader(&abb);
                printf("  %sLista A-Z (%d contato%s):%s\n",
                       COR_AZUL, abb.total, abb.total != 1 ? "s" : "", COR_RESET);
                listarContatos(&abb);
                pausar();
                break;
            case '3':
                limparTela();
                imprimirHeader(&abb);
                listarInverso(&abb);
                pausar();
                break;
            case '4':
                buscarContato(&abb);
                pausar();
                break;
            case '5':
                removerContato(&abb);
                pausar();
                break;
            case '6':
                limparTela();
                visualizarArvore(&abb);
                pausar();
                break;
            case '0':
                rodando = 0;
                break;
            default:
                printf("  %sOpcao invalida.%s\n", COR_AMAR, COR_RESET);
                pausar();
        }
    }

    /* Libera toda a memoria antes de sair */
    abbLiberar(&abb);
    printf("\n  %sAte mais!%s\n\n", COR_AZUL, COR_RESET);
    return 0;
}
