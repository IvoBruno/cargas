#include <stdio.h>
#include <stdlib.h>

int geraCod = 1;

typedef struct carga{
    int codRastreio;
    char destino[30];
    float peso;
    char tipo;
    struct carga* prox;
}carga;

carga* criaCarga(){
    carga* novaCarga = (carga*)malloc(sizeof(carga));
    if(novaCarga == NULL){
        printf("\nErro de alocacao de memoria.");
        exit(1);
    }
    novaCarga -> codRastreio = ++geraCod;
    printf("\nDigite o destino da carga: ");
    fgets(novaCarga -> destino, 30, stdin);
    printf("\nDigite o peso da carga(Kg): ");
    scanf("%f", &novaCarga -> peso);
    getchar();
    printf("\nDigite o tipo de carga (F- fragil | N- normal): ");
    scanf("%c", &novaCarga -> tipo);
    getchar();
    novaCarga -> prox = NULL;
    return novaCarga;
}

void pushTriagem(carga** triagem){
    carga* novaCarga = criaCarga();
    if(*triagem == NULL){
        *triagem = novaCarga;
    }else{
        carga* atual = *triagem;
        while(atual -> prox != NULL){
            atual = atual -> prox;
        }
        atual -> prox = novaCarga;
    }
}

void moveArmazem(carga** triagem, carga** armazem){
    if(*triagem == NULL){
        printf("\nNenhum item em triagem!");
        return;
    }
    carga* paraMover = *triagem;
    *triagem = paraMover -> prox;
    paraMover -> prox = NULL;
    
    if(*armazem == NULL){
        *armazem = paraMover;
    }else{
        carga* atual = *armazem;
        while(atual -> prox != NULL){
            atual = atual -> prox;
        }
        atual -> prox = paraMover;
    }
    printf("\nItem #%03d movido para armazenamento.", paraMover -> codRastreio);
}

void carregarCaminhao(carga** armazem, carga** caminhao){
    if(*armazem == NULL){
        printf("\nNenhuma carga a ser carregada no caminhao.");
        return;
    }
    //primeiramente remover o item em questão da estrutura do armazenamento.
    int codMover;
    printf("\nDigite o numero da carga a ser movida: ");
    scanf("%d", &codMover);
    getchar();
    carga* atual = *armazem;
    carga* anterior = NULL;
    while(atual != NULL && atual -> codRastreio != codMover){
        anterior = atual;
        atual = atual -> prox;
    }
    if(atual == NULL){
        printf("\nCodigo nao localizado.");
        return;
    }
    if(anterior == NULL){
        *armazem = atual -> prox;
    }else{
        anterior -> prox = atual -> prox;
    }
    //inserir o item na estrutura pilha do caminhão
    atual -> prox = *caminhao;
    *caminhao = atual;
    printf("\nItem #%03d movido para o caminhao.", codMover);
}

void show(carga* head){
    if(head == NULL){
        printf("\nNenhum item a listar.");
        return;
    }
    carga* atual = head;
    while(atual != NULL){
        printf("\n#%03d| tipo: %c | peso(Kg): %03.2f | Destino: %s", 
        atual -> codRastreio, atual -> tipo, atual -> peso, atual -> destino);
        atual = atual -> prox;
    }
}

void calcPeso(carga* caminhao){
    float somaPeso = 0;
    carga* atual = caminhao;
    while(atual != NULL){
        somaPeso += atual -> peso;
        atual = atual -> prox;
    }
    printf("\nPeso total da carga(Kg): %03.2f", somaPeso);
}

void freeList(carga** head){
    carga* atual = *head;
    carga* seguinte = NULL;
    while(atual != NULL){
        seguinte = atual -> prox;
        free(atual);
        atual = seguinte;
    }
    *head = NULL;
}

int main()
{
    carga* triagem = NULL;
    carga* armazenamento = NULL;
    carga* caminhao = NULL;
    int menu = -1;
    while(menu != 0){
        printf("\n==========MENU==========");
        printf("\n1. Adiciona carga a triagem;");
        printf("\n2. Move da triagem para armazenagem;");
        printf("\n3. Carrega no caminhao;");
        printf("\n4. Exibe fila de triagem;");
        printf("\n5. Exibe lista em armazenagem;");
        printf("\n6. Exibe pilha no caminhao;");
        printf("\n7. Mostra total de peso no caminhao;");
        printf("\n0. sair\n");
        scanf("%d", &menu);
        getchar();
        switch(menu){
            case 1:
                pushTriagem(&triagem);
                break;
            case 2:
                moveArmazem(&triagem, &armazenamento);
                break;
            case 3:
                carregarCaminhao(&armazenamento, &caminhao);
                break;
            case 4:
                printf("\n=========TRIAGEM=========");
                show(triagem);
                break;
            case 5:
                printf("\n=========ARMAZEM=========");
                show(armazenamento);
                break;
            case 6:
                printf("\n=========CAMINHAO=========");
                show(caminhao);
                break;
            case 7:
                calcPeso(caminhao);
                break;
            case 0:
                freeList(&triagem);
                freeList(&armazenamento);
                freeList(&caminhao);
                printf("\nLimpando memoria.");
                break;
            default:
                break;
        }
    }
    printf("\nEncerrando aplicacao.");
    return 0;
}


