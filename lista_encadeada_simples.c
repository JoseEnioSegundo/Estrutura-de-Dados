#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char nome[51];
    int idade;
    double renda;
    int prioritario; // 0 falso, 1 verdadeiro
    struct No *prox;
} No;

No *inicio = NULL;

No* criar_no(const char *n, int id, double r, int p) {
    No *x = (No*)malloc(sizeof(No));
    strcpy(x->nome, n);
    x->idade = id;
    x->renda = r;
    x->prioritario = p;
    x->prox = NULL;
    return x;
}

void inserir(const char *n, int id, double r, int p) {
    No *novo = criar_no(n,id,r,p);
    if (inicio == NULL || strcmp(n, inicio->nome) < 0) {
        novo->prox = inicio;
        inicio = novo;
        return;
    }
    No *at = inicio;
    while (at->prox && strcmp(at->prox->nome, n) < 0) at = at->prox;
    novo->prox = at->prox;
    at->prox = novo;
}

void retirar(const char *n) {
    if (!inicio) return;
    if (strcmp(inicio->nome, n) == 0) {
        No *t = inicio;
        inicio = inicio->prox;
        free(t);
        return;
    }
    No *at = inicio;
    while (at->prox && strcmp(at->prox->nome, n) != 0) at = at->prox;
    if (at->prox) {
        No *t = at->prox;
        at->prox = t->prox;
        free(t);
    }
}

void listar() {
    No *at = inicio;
    printf("Lista:\n");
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
    printf("\nRetirar Bruno\n\n");
    retirar("Bruno");
    listar();
    return 0;
}
