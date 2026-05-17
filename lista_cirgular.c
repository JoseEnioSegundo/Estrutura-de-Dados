#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h> // getch, funciona em Windows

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
    if (!inicio) {
        inicio = novo;
        novo->prox = novo->ant = novo;
        return;
    }
    No *at = inicio;
    
    do {
        if (strcmp(n, at->nome) < 0) break;
        at = at->prox;
    } while (at != inicio);
    // inserir antes de at
    novo->prox = at;
    novo->ant = at->ant;
    at->ant->prox = novo;
    at->ant = novo;
    if (strcmp(n, inicio->nome) < 0) inicio = novo;
}

void retirar(const char *n) {
    if (!inicio) return;
    No *at = inicio;
    do {
        if (strcmp(at->nome, n) == 0) break;
        at = at->prox;
    } while (at != inicio);
    if (strcmp(at->nome, n) != 0) return; // não achou
    if (at->prox == at) { free(at); inicio = NULL; return; }
    at->ant->prox = at->prox;
    at->prox->ant = at->ant;
    if (at == inicio) inicio = at->prox;
    free(at);
}

void exibir_com_rotacao() {
    if (!inicio) return;
    No *pos = inicio;
    int tecla;
    while (1) {
        system("cls"); // limpa tela no Windows
        No *p = pos;
        printf("Mostrando 3 nos (ESC para sair)\n\n");
        for (int i=0;i<3;i++) {
            printf("Nome: %s | Idade: %d | Renda: %.2f | Pri: %s\n",
                   p->nome, p->idade, p->renda, p->prioritario ? "Sim":"Nao");
            p = p->prox;
        }
        tecla = getch();
        if (tecla == 27) break; // ESC
        if (tecla == 0 || tecla == 224) { // setas
            tecla = getch();
            if (tecla == 77) { // seta direita
                pos = pos->prox;
            } else if (tecla == 75) { // seta esquerda
                pos = pos->ant;
            }
        }
    }
}

int main() {
    inserir("Carlos",30,2500.0,0);
    inserir("Ana",25,3000.0,1);
    inserir("Bruno",28,1800.5,0);
    inserir("Daniela",40,5000.0,1);
    exibir_com_rotacao();
    printf("\nRetirar Ana e exibir novamente\n");
    retirar("Ana");
    exibir_com_rotacao();
    return 0;
}
