#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int dia, mes, ano;
} Data;

typedef struct {
    char nome[50];
    Data data;
} Pessoa;

typedef struct no {
    Pessoa p;
    struct no *prox;
} No;

typedef struct {
    No *topo;
    int tam;
} Pilha;

void CriarPilha(Pilha *p) {
    p->topo = NULL;
    p->tam = 0;
}

Pessoa LerPessoas() {
    Pessoa p;
    printf("\nDigite nome e data de nascimento dd mm aaaa:\n");
    scanf("%49[^\n] %d %d %d", p.nome, &p.data.dia, &p.data.mes, &p.data.ano);
    return p;
}

void ImprimirPessoa(Pessoa p) {
    printf("\nNome: %s\nData: %2d/%2d/%4d\n", p.nome, p.data.dia, p.data.mes, p.data.ano);
}

void push(Pilha *p) {

    No *novo = malloc(sizeof(No));

    if(novo) {
        novo->p = LerPessoas();
        novo->prox = p->topo;
        p->topo = novo;
        p->tam++;
    } else {
        printf("Erro ao alocar memoria...\n");
    }  
}

No* pop(Pilha *p) {

    if(p->topo != NULL ) {

        No *remover = p->topo;
        p->topo = remover->prox;
        p->tam--;
        return remover;
    } else {
        printf("Pilha ja esta vazia! ");
    } 
        
        return NULL;
}

void ImprimirPilha(Pilha *p) {
    No *aux = p->topo;
    printf("\n----------- PILHA Tam: %d -----------\n", p->tam);
        while(aux) {
            ImprimirPessoa(aux->p);
            aux = aux->prox;
        }
    printf("\n----------- FIM PILHA -----------\n");
}

int main(int argc, char const *argv[]) {
    
    No *remover;
    Pilha p;
    CriarPilha(&p);
    int opcao = -1;

    do {
        printf("\n0 - Sair\n1 - Empilhar\n2 - Desempilhar\n3 - Imprimir\n");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                push(&p);
                break;
            case 2:
                remover = pop(&p);
                if(remover) {
                    printf("\nElemento Removido com sucesso:");
                    ImprimirPessoa(remover->p);
                    free(remover);
                } 
                break;
            case 3:
                ImprimirPilha(&p);
                break;
        }

    } while(opcao!=0);

    while (p.topo != NULL) {
    No *temp = p.topo;
    p.topo = temp->prox;
    free(temp);
    }

    return 0;
}
