#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>

#define MAX_PARTICIPANTES 8
#define MAX_JOGOS 4
#define TAM_NOME 50

#define ARQ_PARTICIPANTES "participantes.txt"
#define ARQ_JOGOS "jogos.txt"

typedef struct {
    int id;
    char nome[TAM_NOME];
    int equipe;
    int ativo;
} Participante;

typedef struct {
    int id;
    int idParticipanteA;
    int idParticipanteB;
    float gramasA;
    float gramasB;
    int ativo;
} Jogo;

/* Variaveis globais */

Participante participantes[MAX_PARTICIPANTES];
Jogo jogos[MAX_JOGOS];

int proximoIdParticipante = 1;
int proximoIdJogo = 1;

/* Prototipos das funcoes */

void limparBuffer(void);
void lerTexto(char texto[], int tamanho, const char mensagem[]);
int lerInteiro(const char mensagem[]);
float lerReal(const char mensagem[]);

int buscarParticipante(int id);
int buscarJogo(int id);
int participanteJaCompetiu(int id);
int contarParticipantesEquipe(int equipe);
int contarParticipantesAtivos(void);
int contarJogosAtivos(void);

void cadastrarParticipante(void);
void listarParticipantes(void);
void buscarParticipanteMenu(void);
void alterarParticipante(void);
void excluirParticipante(void);

void cadastrarJogo(void);
void listarJogos(void);
void buscarJogoMenu(void);
void alterarJogo(void);
void excluirJogo(void);

void classificacao(void);

void salvarDados(void);
void carregarDados(void);

/* Funcoes auxiliares de entrada */

void limparBuffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* Limpa o restante da entrada */
    }
}

void lerTexto(char texto[], int tamanho, const char mensagem[]) {
    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }

    if (strchr(texto, '\n') == NULL) {
        limparBuffer();
    } else {
        texto[strcspn(texto, "\n")] = '\0';
    }
}

int lerInteiro(const char mensagem[]) {
    char entrada[100];
    char *fim;
    long valor;

    while (1) {
        lerTexto(entrada, sizeof(entrada), mensagem);

        valor = strtol(entrada, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (entrada[0] != '\0' && *fim == '\0' &&
            valor >= INT_MIN && valor <= INT_MAX) {
            return (int)valor;
        }

        printf("Entrada invalida! Digite um numero inteiro.\n");
    }
}

float lerReal(const char mensagem[]) {
    char entrada[100];
    char *fim;
    float valor;

    while (1) {
        lerTexto(entrada, sizeof(entrada), mensagem);

        valor = strtof(entrada, &fim);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (entrada[0] != '\0' && *fim == '\0' &&
            isfinite(valor) && valor >= 0) {
            return valor;
        }

        printf("Valor invalido! Digite um numero positivo ou zero.\n");
    }
}

/* Funcoes de busca e verificacao */

int buscarParticipante(int id) {
    int i;

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (participantes[i].ativo &&
            participantes[i].id == id) {
            return i;
        }
    }

    return -1;
}

int buscarJogo(int id) {
    int i;

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo && jogos[i].id == id) {
            return i;
        }
    }

    return -1;
}

int participanteJaCompetiu(int id) {
    int i;

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo &&
            (jogos[i].idParticipanteA == id ||
             jogos[i].idParticipanteB == id)) {
            return 1;
        }
    }

    return 0;
}

int contarParticipantesEquipe(int equipe) {
    int i;
    int quantidade = 0;

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (participantes[i].ativo &&
            participantes[i].equipe == equipe) {
            quantidade++;
        }
    }

    return quantidade;
}

int contarParticipantesAtivos(void) {
    int i;
    int quantidade = 0;

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (participantes[i].ativo) {
            quantidade++;
        }
    }

    return quantidade;
}

int contarJogosAtivos(void) {
    int i;
    int quantidade = 0;

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo) {
            quantidade++;
        }
    }

    return quantidade;
}

/* Gerenciamento de participantes */

void cadastrarParticipante(void) {
    int i;
    int equipe;
    int posicao = -1;
    char nome[TAM_NOME];

    if (contarParticipantesAtivos() >= MAX_PARTICIPANTES) {
        printf("\nLimite de participantes atingido!\n");
        return;
    }

    equipe = lerInteiro("\nEquipe (1 ou 2): ");

    if (equipe != 1 && equipe != 2) {
        printf("Equipe invalida!\n");
        return;
    }

    if (contarParticipantesEquipe(equipe) >= 4) {
        printf("Essa equipe ja possui quatro participantes!\n");
        return;
    }

    lerTexto(nome, TAM_NOME, "Nome do participante: ");

    if (strlen(nome) == 0 || strchr(nome, '|') != NULL) {
        printf("Nome invalido!\n");
        return;
    }

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (!participantes[i].ativo) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("Nao ha espaco disponivel!\n");
        return;
    }

    participantes[posicao].id = proximoIdParticipante++;
    strcpy(participantes[posicao].nome, nome);
    participantes[posicao].equipe = equipe;
    participantes[posicao].ativo = 1;

    printf("\nParticipante cadastrado com sucesso!\n");
    printf("ID: %d\n", participantes[posicao].id);
}

void listarParticipantes(void) {
    int i;

    printf("\n===== PARTICIPANTES =====\n");

    if (contarParticipantesAtivos() == 0) {
        printf("Nenhum participante cadastrado.\n");
        return;
    }

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (participantes[i].ativo) {
            printf("\nID: %d", participantes[i].id);
            printf("\nNome: %s", participantes[i].nome);
            printf("\nEquipe: %d", participantes[i].equipe);

            if (participanteJaCompetiu(participantes[i].id)) {
                printf("\nSituacao: Ja competiu\n");
            } else {
                printf("\nSituacao: Ainda nao competiu\n");
            }
        }
    }
}

void buscarParticipanteMenu(void) {
    int id;
    int posicao;

    id = lerInteiro("\nDigite o ID do participante: ");
    posicao = buscarParticipante(id);

    if (posicao == -1) {
        printf("Participante nao encontrado!\n");
        return;
    }

    printf("\n===== PARTICIPANTE =====\n");
    printf("ID: %d\n", participantes[posicao].id);
    printf("Nome: %s\n", participantes[posicao].nome);
    printf("Equipe: %d\n", participantes[posicao].equipe);

    if (participanteJaCompetiu(id)) {
        printf("Situacao: Ja competiu\n");
    } else {
        printf("Situacao: Ainda nao competiu\n");
    }
}

void alterarParticipante(void) {
    int id;
    int posicao;
    char novoNome[TAM_NOME];

    id = lerInteiro("\nID do participante: ");
    posicao = buscarParticipante(id);

    if (posicao == -1) {
        printf("Participante nao encontrado!\n");
        return;
    }

    lerTexto(novoNome, TAM_NOME, "Novo nome: ");

    if (strlen(novoNome) == 0 || strchr(novoNome, '|') != NULL) {
        printf("Nome invalido!\n");
        return;
    }

    strcpy(participantes[posicao].nome, novoNome);

    printf("Participante alterado com sucesso!\n");
}

void excluirParticipante(void) {
    int id;
    int posicao;

    id = lerInteiro("\nID do participante: ");
    posicao = buscarParticipante(id);

    if (posicao == -1) {
        printf("Participante nao encontrado!\n");
        return;
    }

    if (participanteJaCompetiu(id)) {
        printf("Nao e possivel excluir um participante que ja competiu.\n");
        return;
    }

    participantes[posicao].ativo = 0;

    printf("Participante excluido com sucesso!\n");
}

/* Gerenciamento de partidas */

void cadastrarJogo(void) {
    int i;
    int posicao = -1;
    int idA, idB;
    int participanteA, participanteB;

    if (contarJogosAtivos() >= MAX_JOGOS) {
        printf("\nTodas as quatro partidas ja foram cadastradas!\n");
        return;
    }

    if (contarParticipantesEquipe(1) != 4 ||
        contarParticipantesEquipe(2) != 4) {
        printf("\nE necessario cadastrar quatro participantes em cada equipe!\n");
        return;
    }

    for (i = 0; i < MAX_JOGOS; i++) {
        if (!jogos[i].ativo) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("Nao ha espaco para outra partida!\n");
        return;
    }

    printf("\n===== NOVA PARTIDA =====\n");
    printf("Cada partida possui duracao de 10 minutos.\n");

    idA = lerInteiro("ID do participante da equipe 1: ");
    idB = lerInteiro("ID do participante da equipe 2: ");

    participanteA = buscarParticipante(idA);
    participanteB = buscarParticipante(idB);

    if (participanteA == -1 || participanteB == -1) {
        printf("Um ou ambos os participantes nao existem!\n");
        return;
    }

    if (participantes[participanteA].equipe != 1 ||
        participantes[participanteB].equipe != 2) {
        printf("Escolha um participante de cada equipe!\n");
        return;
    }

    if (idA == idB ||
        participanteJaCompetiu(idA) ||
        participanteJaCompetiu(idB)) {
        printf("Um dos participantes ja competiu!\n");
        return;
    }

    printf("\nInforme os resultados em gramas.\n");

    jogos[posicao].gramasA = lerReal("Gramas da equipe 1: ");
    jogos[posicao].gramasB = lerReal("Gramas da equipe 2: ");

    jogos[posicao].id = proximoIdJogo++;
    jogos[posicao].idParticipanteA = idA;
    jogos[posicao].idParticipanteB = idB;
    jogos[posicao].ativo = 1;

    printf("\nPartida cadastrada com sucesso!\n");
    printf("ID da partida: %d\n", jogos[posicao].id);
}

void listarJogos(void) {
    int i;
    int posA, posB;

    printf("\n===== PARTIDAS =====\n");

    if (contarJogosAtivos() == 0) {
        printf("Nenhuma partida cadastrada.\n");
        return;
    }

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo) {
            posA = buscarParticipante(jogos[i].idParticipanteA);
            posB = buscarParticipante(jogos[i].idParticipanteB);

            printf("\nPartida %d\n", jogos[i].id);

            if (posA != -1) {
                printf("Equipe 1: %s\n", participantes[posA].nome);
            }

            if (posB != -1) {
                printf("Equipe 2: %s\n", participantes[posB].nome);
            }

            printf("Resultado equipe 1: %.2f gramas\n",
                   jogos[i].gramasA);

            printf("Resultado equipe 2: %.2f gramas\n",
                   jogos[i].gramasB);
        }
    }
}

void buscarJogoMenu(void) {
    int id;
    int posicao;
    int posA, posB;

    id = lerInteiro("\nID da partida: ");
    posicao = buscarJogo(id);

    if (posicao == -1) {
        printf("Partida nao encontrada!\n");
        return;
    }

    posA = buscarParticipante(jogos[posicao].idParticipanteA);
    posB = buscarParticipante(jogos[posicao].idParticipanteB);

    printf("\n===== PARTIDA =====\n");
    printf("ID: %d\n", jogos[posicao].id);

    if (posA != -1) {
        printf("Equipe 1: %s\n", participantes[posA].nome);
    }

    if (posB != -1) {
        printf("Equipe 2: %s\n", participantes[posB].nome);
    }

    printf("Resultado equipe 1: %.2f gramas\n", jogos[posicao].gramasA);
    printf("Resultado equipe 2: %.2f gramas\n", jogos[posicao].gramasB);
}

void alterarJogo(void) {
    int id;
    int posicao;
    float gramasA, gramasB;

    id = lerInteiro("\nID da partida: ");
    posicao = buscarJogo(id);

    if (posicao == -1) {
        printf("Partida nao encontrada!\n");
        return;
    }

    printf("\nDigite os novos resultados.\n");

    gramasA = lerReal("Gramas da equipe 1: ");
    gramasB = lerReal("Gramas da equipe 2: ");

    jogos[posicao].gramasA = gramasA;
    jogos[posicao].gramasB = gramasB;

    printf("Resultado alterado com sucesso!\n");
}

void excluirJogo(void) {
    int id;
    int posicao;

    id = lerInteiro("\nID da partida: ");
    posicao = buscarJogo(id);

    if (posicao == -1) {
        printf("Partida nao encontrada!\n");
        return;
    }

    jogos[posicao].ativo = 0;

    printf("Partida excluida com sucesso!\n");
    printf("Os participantes poderao competir novamente.\n");
}

/* Classificacao */

void classificacao(void) {
    int i;
    float totalA = 0;
    float totalB = 0;
    int quantidade = contarJogosAtivos();

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo) {
            totalA += jogos[i].gramasA;
            totalB += jogos[i].gramasB;
        }
    }

    printf("\n===== CLASSIFICACAO =====\n");

    printf("Partidas registradas: %d de %d\n",
           quantidade, MAX_JOGOS);

    printf("\nEquipe 1: %.2f gramas\n", totalA);
    printf("Equipe 2: %.2f gramas\n", totalB);

    if (quantidade < MAX_JOGOS) {
        printf("\nResultado parcial. Ainda faltam partidas.\n");
        return;
    }

    printf("\n===== RESULTADO FINAL =====\n");

    if (totalA > totalB) {
        printf("Equipe 1 venceu a competicao!\n");
    } else if (totalB > totalA) {
        printf("Equipe 2 venceu a competicao!\n");
    } else {
        printf("A competicao terminou empatada!\n");
    }
}

/* Salvamento dos dados */

void salvarDados(void) {
    FILE *arquivo;
    int i;

    arquivo = fopen(ARQ_PARTICIPANTES, "w");

    if (arquivo == NULL) {
        printf("Erro ao salvar participantes!\n");
        return;
    }

    fprintf(arquivo, "NEXT|%d\n", proximoIdParticipante);

    for (i = 0; i < MAX_PARTICIPANTES; i++) {
        if (participantes[i].ativo) {
            fprintf(arquivo, "%d|%d|%s\n",
                    participantes[i].id,
                    participantes[i].equipe,
                    participantes[i].nome);
        }
    }

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar arquivo de participantes!\n");
        return;
    }

    arquivo = fopen(ARQ_JOGOS, "w");

    if (arquivo == NULL) {
        printf("Erro ao salvar partidas!\n");
        return;
    }

    fprintf(arquivo, "NEXT|%d\n", proximoIdJogo);

    for (i = 0; i < MAX_JOGOS; i++) {
        if (jogos[i].ativo) {
            fprintf(arquivo, "%d|%d|%d|%.2f|%.2f\n",
                    jogos[i].id,
                    jogos[i].idParticipanteA,
                    jogos[i].idParticipanteB,
                    jogos[i].gramasA,
                    jogos[i].gramasB);
        }
    }

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar arquivo de partidas!\n");
        return;
    }

    printf("\nDados salvos com sucesso!\n");
}

/* Recuperacao dos dados */

void carregarDados(void) {
    FILE *arquivo;
    char linha[200];
    int id, equipe;
    char nome[TAM_NOME];
    int posicao;
    int idA, idB;
    float gramasA, gramasB;
    int maiorIdParticipante = 0;
    int maiorIdJogo = 0;

    memset(participantes, 0, sizeof(participantes));
    memset(jogos, 0, sizeof(jogos));

    arquivo = fopen(ARQ_PARTICIPANTES, "r");

    if (arquivo != NULL) {
        if (fgets(linha, sizeof(linha), arquivo) != NULL) {
            sscanf(linha, "NEXT|%d", &proximoIdParticipante);
        }

        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            if (sscanf(linha, "%d|%d|%49[^\n]",
                       &id, &equipe, nome) != 3) {
                continue;
            }

            if (id <= 0 || (equipe != 1 && equipe != 2) ||
                strlen(nome) == 0 || buscarParticipante(id) != -1 ||
                contarParticipantesAtivos() >= MAX_PARTICIPANTES ||
                contarParticipantesEquipe(equipe) >= 4) {
                continue;
            }

            for (posicao = 0; posicao < MAX_PARTICIPANTES; posicao++) {
                if (!participantes[posicao].ativo) {
                    break;
                }
            }

            if (posicao < MAX_PARTICIPANTES) {
                participantes[posicao].id = id;
                participantes[posicao].equipe = equipe;
                strcpy(participantes[posicao].nome, nome);
                participantes[posicao].ativo = 1;

                if (id > maiorIdParticipante) {
                    maiorIdParticipante = id;
                }
            }
        }

        fclose(arquivo);
    }

    if (proximoIdParticipante <= maiorIdParticipante) {
        proximoIdParticipante = maiorIdParticipante + 1;
    }

    arquivo = fopen(ARQ_JOGOS, "r");

    if (arquivo != NULL) {
        if (fgets(linha, sizeof(linha), arquivo) != NULL) {
            sscanf(linha, "NEXT|%d", &proximoIdJogo);
        }

        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            if (sscanf(linha, "%d|%d|%d|%f|%f",
                       &id, &idA, &idB,
                       &gramasA, &gramasB) != 5) {
                continue;
            }

            if (id <= 0 || idA == idB ||
                buscarParticipante(idA) == -1 ||
                buscarParticipante(idB) == -1 ||
                buscarJogo(id) != -1 ||
                participanteJaCompetiu(idA) ||
                participanteJaCompetiu(idB) ||
                !isfinite(gramasA) || !isfinite(gramasB) ||
                gramasA < 0 || gramasB < 0 ||
                contarJogosAtivos() >= MAX_JOGOS) {
                continue;
            }

            if (participantes[buscarParticipante(idA)].equipe != 1 ||
                participantes[buscarParticipante(idB)].equipe != 2) {
                continue;
            }

            for (posicao = 0; posicao < MAX_JOGOS; posicao++) {
                if (!jogos[posicao].ativo) {
                    break;
                }
            }

            if (posicao < MAX_JOGOS) {
                jogos[posicao].id = id;
                jogos[posicao].idParticipanteA = idA;
                jogos[posicao].idParticipanteB = idB;
                jogos[posicao].gramasA = gramasA;
                jogos[posicao].gramasB = gramasB;
                jogos[posicao].ativo = 1;

                if (id > maiorIdJogo) {
                    maiorIdJogo = id;
                }
            }
        }

        fclose(arquivo);
    }

    if (proximoIdJogo <= maiorIdJogo) {
        proximoIdJogo = maiorIdJogo + 1;
    }

    printf("\nDados carregados.\n");
}

/* Funcao principal: somente menu e chamadas */

int main(void) {
    int opcao;

    carregarDados();

    do {
        printf("\n====================================\n");
        printf(" SISTEMA DE COMPETICAO DE CAMAROES\n");
        printf("====================================\n");

        printf("\n--- PARTICIPANTES ---\n");
        printf("1 - Cadastrar participante\n");
        printf("2 - Listar participantes\n");
        printf("3 - Buscar participante\n");
        printf("4 - Alterar participante\n");
        printf("5 - Excluir participante\n");

        printf("\n--- PARTIDAS ---\n");
        printf("6 - Cadastrar partida\n");
        printf("7 - Listar partidas\n");
        printf("8 - Buscar partida\n");
        printf("9 - Alterar resultado de partida\n");
        printf("10 - Excluir partida\n");

        printf("\n--- COMPETICAO ---\n");
        printf("11 - Ver classificacao\n");
        printf("12 - Salvar dados\n");
        printf("0 - Sair\n");

        printf("\n====================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarParticipante();
                break;

            case 2:
                listarParticipantes();
                break;

            case 3:
                buscarParticipanteMenu();
                break;

            case 4:
                alterarParticipante();
                break;

            case 5:
                excluirParticipante();
                break;

            case 6:
                cadastrarJogo();
                break;

            case 7:
                listarJogos();
                break;

            case 8:
                buscarJogoMenu();
                break;

            case 9:
                alterarJogo();
                break;

            case 10:
                excluirJogo();
                break;

            case 11:
                classificacao();
                break;

            case 12:
                salvarDados();
                break;

            case 0:
                salvarDados();
                printf("\nEncerrando o sistema...\n");
                break;
default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
