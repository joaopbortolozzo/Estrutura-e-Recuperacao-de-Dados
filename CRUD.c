#include <stdio.h>

struct produto{
    int codigo;
    char nome[50];
    float preco;
    int quantidade;
};

int main(){
    struct produto lista[100];
    int qtd = 0;
    int opcao = 1;

    while(opcao != 0){
        printf("\n 1 - Cadastrar\n");
        printf("2 - Listar\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
                printf("Cadastrar\n");
                break;
            case 2: 
                printf("Listar\n");
                break;
            case 0:
                printf("Sair\n");
                break;
            default:
            printf("Opcao inválida\n");

        }
    }

    printf("Programa encerrado\n");

    return 0;
    
}

