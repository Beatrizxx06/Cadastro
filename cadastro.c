#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para armazenar os dados da tabela
typedef struct {
    int id;
    char termo[50];
    char definicao[100];
    char caracteristicas[150];
} Registro;

// Função para criar o arquivo e inserir registros iniciais
void criarArquivo() {
    FILE *fp = fopen("tabela_hidrograma.txt", "w"); // Cria novo arquivo
    if (fp == NULL) {
        printf("Erro ao criar arquivo!\n");
        return;
    }

    Registro dados[] = {
        {1, "Tempo de Retardo", "Intervalo entre chuva e pico da vazão",
         "Atraso na resposta da bacia; depende do solo e declividade"},

        {2, "Tempo de Concentração", "Tempo total até o pico da vazão",
         "Relaciona-se ao tamanho e forma da bacia"},

        {3, "Recessão", "Fase de queda da vazão",
         "Drenagem do solo e armazenamento subterrâneo"}
    };

    for (int i = 0; i < 3; i++) {
        fprintf(fp, "%d;%s;%s;%s\n",
                dados[i].id, dados[i].termo, dados[i].definicao, dados[i].caracteristicas);
    }

    fclose(fp);
    printf("Arquivo criado com dados iniciais.\n");
}

// Função para exibir os registros salvos
void listarRegistros() {
    FILE *fp = fopen("tabela_hidrograma.txt", "r");
    if (fp == NULL) {
        printf("Arquivo não encontrado.\n");
        return;
    }

    Registro r;
    char linha[300];

    printf("\n--- Conteúdo da Tabela ---\n");
    while (fgets(linha, sizeof(linha), fp)) {
        sscanf(linha, "%d;%49[^;];%99[^;];%149[^\n]",
               &r.id, r.termo, r.definicao, r.caracteristicas);

        printf("ID: %d\nTermo: %s\nDefinição: %s\nCaracterísticas: %s\n\n",
               r.id, r.termo, r.definicao, r.caracteristicas);
    }

    fclose(fp);
}

// Função para inserir novo registro
void inserirRegistro() {
    FILE *fp = fopen("tabela_hidrograma.txt", "a"); // Modo append
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    Registro novo;
    printf("Digite o ID: ");
    scanf("%d", &novo.id);
    getchar(); // Limpa buffer

    printf("Digite o termo: ");
    fgets(novo.termo, sizeof(novo.termo), stdin);
    novo.termo[strcspn(novo.termo, "\n")] = '\0';

    printf("Digite a definição: ");
    fgets(novo.definicao, sizeof(novo.definicao), stdin);
    novo.definicao[strcspn(novo.definicao, "\n")] = '\0';

    printf("Digite as características: ");
    fgets(novo.caracteristicas, sizeof(novo.caracteristicas), stdin);
    novo.caracteristicas[strcspn(novo.caracteristicas, "\n")] = '\0';

    fprintf(fp, "%d;%s;%s;%s\n",
            novo.id, novo.termo, novo.definicao, novo.caracteristicas);

    fclose(fp);
    printf("Registro inserido com sucesso!\n");
}

// Função para alterar um registro pelo ID
void alterarRegistro() {
    FILE *fp = fopen("tabela_hidrograma.txt", "r");
    if (fp == NULL) {
        printf("Arquivo não encontrado.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(fp);
        return;
    }

    int idBusca;
    printf("Digite o ID do registro que deseja alterar: ");
    scanf("%d", &idBusca);
    getchar();

    Registro r;
    char linha[300];
    int encontrado = 0;

    while (fgets(linha, sizeof(linha), fp)) {
        sscanf(linha, "%d;%49[^;];%99[^;];%149[^\n]",
               &r.id, r.termo, r.definicao, r.caracteristicas);

        if (r.id == idBusca) {
            encontrado = 1;
            printf("Registro encontrado. Digite os novos dados.\n");

            printf("Novo termo: ");
            fgets(r.termo, sizeof(r.termo), stdin);
            r.termo[strcspn(r.termo, "\n")] = '\0';

            printf("Nova definição: ");
            fgets(r.definicao, sizeof(r.definicao), stdin);
            r.definicao[strcspn(r.definicao, "\n")] = '\0';

            printf("Novas características: ");
            fgets(r.caracteristicas, sizeof(r.caracteristicas), stdin);
            r.caracteristicas[strcspn(r.caracteristicas, "\n")] = '\0';
        }

        fprintf(temp, "%d;%s;%s;%s\n",
                r.id, r.termo, r.definicao, r.caracteristicas);
    }

    fclose(fp);
    fclose(temp);

    remove("tabela_hidrograma.txt");
    rename("temp.txt", "tabela_hidrograma.txt");

    if (encontrado)
        printf("Registro alterado com sucesso!\n");
    else
        printf("ID não encontrado.\n");
}

// Função principal com menu
int main() {
    int opcao;

    do {
        printf("\n===== MENU HIDROGRAMA =====\n");
        printf("1 - Criar arquivo inicial\n");
        printf("2 - Listar registros\n");
        printf("3 - Inserir novo registro\n");
        printf("4 - Alterar registro existente\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: criarArquivo(); break;
            case 2: listarRegistros(); break;
            case 3: inserirRegistro(); break;
            case 4: alterarRegistro(); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
