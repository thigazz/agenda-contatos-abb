# Agenda de Contatos — Árvore Binária de Busca

Agenda de contatos implementada com ABB (Árvore Binária de Busca) em duas versões: terminal em C e interface web em HTML/JS.

Projeto acadêmico — Estruturas de Dados, Universidade São Francisco (USF).

---

## Versões

**agenda.c** — implementação em C, roda no terminal com interface colorida (ANSI).

**agenda.html** — mesma lógica em JavaScript, interface web mobile-first. Abre direto no navegador, sem instalação.

---

## O que está implementado

A ABB foi feita do zero nas duas versões, com inserção, busca e remoção completa (incluindo o caso de dois filhos, com substituição pelo sucessor). Percurso em ordem para listagem A-Z e Z-A.

Na versão C tem também uma visualização da estrutura da árvore impressa no terminal.

Na versão web: busca em tempo real, agrupamento por letra, sidebar alfabética, máscara de telefone com validação de DDD e ordenação alternável.

---

## Como rodar

**Versão C**

```bash
gcc -std=c11 -o agenda agenda.c
./agenda
```

**Versão Web**

Abrir o arquivo `agenda.html` no navegador.

---

## Autor

Thiago Gonçalves — Engenharia de Computação, USF  
[LinkedIn](https://www.linkedin.com/in/thigazz) · [GitHub](https://github.com/thigazz)
