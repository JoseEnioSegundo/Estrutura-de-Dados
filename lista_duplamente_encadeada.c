#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char nome[51];
    int idade;
    double renda;
    int prioritario;
    struct No *ant;
    struct No *prox;
} No;

No *inicio = NULL;

No* criar_no(const char *n, int id, double r, int p) {
    No *x = (No*)malloc(sizeof(No));
    strcpy(x->nome, n);
    x->idade = id;
    x->renda = r;
    x->prioritario = p;
    x->ant = x->prox = NULL;
    return x;
}

void inserir(const char *n, int id, double r, int p) {
    No *novo = criar_no(n,id,r,p);
    if (!inicio) { inicio = novo; return; }
    No *at = inicio;
    while (at && strcmp(at->nome, n) < 0) at = at->prox;
    if (at == inicio) { // insere no inicio
        novo->prox = inicio;
        inicio->ant = novo;
        inicio = novo;
    } else if (at == NULL) { // insere no fim
        No *fim = inicio;
        while (fim->prox) fim = fim->prox;
        fim->prox = novo;
        novo->ant = fim;
    } else { // insere antes de at
        novo->prox = at;
        novo->ant = at->ant;
        at->ant->prox = novo;
        at->ant = novo;
    }
}

void retirar(const char *n) {
    No *at = inicio;
    while (at && strcmp(at->nome, n) != 0) at = at->prox;
    if (!at) return;
    if (at->ant) at->ant->prox = at->prox;
    else inicio = at->prox;
    if (at->prox) at->prox->ant = at->ant;
    free(at);
}

void listar() {
    No *at = inicio;
    printf("Lista duplamente encadeada:\n");
    while (at) {
        printf("Nome: %s | Idade: %d | Renda: %.2f | Pri: %s\n",
               at->nome, at->idade, at->renda, at->prioritario ? "Sim":"Nao");
        at = at->prox;
    }
}

int main() {
    inserir("Carlos",30,2500.0,0);
    inserir("Ana",25,3000.0,1);
    inserir("Bruno",28,1800.5,0);
    listar();
    printf("\nRetirar Ana\n\n");
    retirar("Ana");
    listar();
    return 0;
}
