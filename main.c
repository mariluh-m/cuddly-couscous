#include <stdio.h>

int main()
{
    int opcao;
    
    do{
    printf("\n===== PARTICIPANTES =====\n");
    printf("1 - Cadastrar jogadores\n");
    printf("2 - Cadastro de jogos\n");
    printf("3 - Listagem dos registros\n");
    printf("4 - Alterar Registros\n");
    printf("5 - Excluir Registros\n");
    printf("6 - Buscar informacoes\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
    scanf("%d", opcao);
    }while(opcao != 0);

    return 0;
}
