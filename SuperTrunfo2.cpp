#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CARTAS 100
#define MAX_NOME 50

typedef struct {
    char nome[MAX_NOME];
    char continente[MAX_NOME];
    long populacao;
    float area;
    float pib;
    int turistas;
    int pontos_turisticos;
} Carta;

Carta cartas[MAX_CARTAS];
int total_cartas = 0;

void limparBuffer();
void cadastrarCarta();
void exibirCartas();
void jogarTrunfo();
void buscarPorContinente();
void salvarCartas();
void carregarCartas();
void menu();

int main() {
    printf("Bem-vindo ao Super Trunfo Paises!\n");
    srand(time(NULL));
    carregarCartas();
    menu();
    return 0;
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarCarta() {
    if (total_cartas >= MAX_CARTAS) {
        printf("Limite maximo de cartas atingido!\n");
        return;
    }
    
    Carta nova;
    
    printf("\n=== CADASTRAR NOVA CARTA ===\n");
    
    printf("Nome do pais: ");
    fgets(nova.nome, MAX_NOME, stdin);
    nova.nome[strcspn(nova.nome, "\n")] = '\0';
    
    printf("Continente: ");
    fgets(nova.continente, MAX_NOME, stdin);
    nova.continente[strcspn(nova.continente, "\n")] = '\0';
    
    printf("Populacao (ex: 210000000): ");
    scanf("%ld", &nova.populacao);
    
    printf("Area em km² (ex: 8514877.5): ");
    scanf("%f", &nova.area);
    
    printf("PIB em trilhoes USD (ex: 1.8): ");
    scanf("%f", &nova.pib);
    
    printf("Numero de turistas anuais (ex: 6000000): ");
    scanf("%d", &nova.turistas);
    
    printf("Pontos turisticos importantes (ex: 15): ");
    scanf("%d", &nova.pontos_turisticos);
    
    limparBuffer();
    
    cartas[total_cartas] = nova;
    total_cartas++;
    
    printf("Carta cadastrada com sucesso!\n");
}

void exibirCartas() {
    printf("\n=== CARTAS CADASTRADAS ===\n");
    
    if (total_cartas == 0) {
        printf("Nenhuma carta cadastrada!\n");
        return;
    }
    
    for (int i = 0; i < total_cartas; i++) {
        printf("\nCarta %d:\n", i + 1);
        printf("Pais: %s\n", cartas[i].nome);
        printf("Continente: %s\n", cartas[i].continente);
        printf("Populacao: %ld habitantes\n", cartas[i].populacao);
        printf("Area: %.2f km²\n", cartas[i].area);
        printf("PIB: %.2f trilhoes USD\n", cartas[i].pib);
        printf("Turistas: %d/ano\n", cartas[i].turistas);
        printf("Pontos turisticos: %d\n", cartas[i].pontos_turisticos);
        
        float densidade = cartas[i].populacao / cartas[i].area;
        printf("Densidade: %.2f hab/km²\n", densidade);
        
        float pib_per_capita = (cartas[i].pib * 1000000000000.0) / cartas[i].populacao;
        printf("PIB per capita: USD %.2f\n", pib_per_capita);
    }
}

void jogarTrunfo() {
    if (total_cartas < 2) {
        printf("E necessario ter pelo menos 2 cartas para jogar!\n");
        return;
    }
    
    printf("\n=== JOGO SUPER TRUNFO ===\n");
    
    int carta_jogador = rand() % total_cartas;
    int carta_computador;
    
    do {
        carta_computador = rand() % total_cartas;
    } while (carta_computador == carta_jogador);
    
    printf("Sua carta: %s\n", cartas[carta_jogador].nome);
    printf("Carta do computador: %s\n\n", cartas[carta_computador].nome);
    
    int atributo;
    printf("Escolha o atributo para comparar:\n");
    printf("1 - Populacao\n");
    printf("2 - Area\n");
    printf("3 - PIB\n");
    printf("4 - Turistas\n");
    printf("5 - Pontos Turisticos\n");
    printf("6 - Densidade Populacional\n");
    printf("Opcao: ");
    scanf("%d", &atributo);
    
    float valor_jogador, valor_computador;
    char atributo_nome[30];
    
    switch (atributo) {
        case 1:
            valor_jogador = (float)cartas[carta_jogador].populacao;
            valor_computador = (float)cartas[carta_computador].populacao;
            strcpy(atributo_nome, "Populacao");
            break;
        case 2:
            valor_jogador = cartas[carta_jogador].area;
            valor_computador = cartas[carta_computador].area;
            strcpy(atributo_nome, "Area");
            break;
        case 3:
            valor_jogador = cartas[carta_jogador].pib;
            valor_computador = cartas[carta_computador].pib;
            strcpy(atributo_nome, "PIB");
            break;
        case 4:
            valor_jogador = (float)cartas[carta_jogador].turistas;
            valor_computador = (float)cartas[carta_computador].turistas;
            strcpy(atributo_nome, "Turistas");
            break;
        case 5:
            valor_jogador = (float)cartas[carta_jogador].pontos_turisticos;
            valor_computador = (float)cartas[carta_computador].pontos_turisticos;
            strcpy(atributo_nome, "Pontos Turisticos");
            break;
        case 6:
            valor_jogador = (float)cartas[carta_jogador].populacao / cartas[carta_jogador].area;
            valor_computador = (float)cartas[carta_computador].populacao / cartas[carta_computador].area;
            strcpy(atributo_nome, "Densidade Populacional");
            break;
        default:
            printf("Opcao invalida!\n");
            return;
    }
    
    printf("\nComparando %s:\n", atributo_nome);
    printf("Seu pais: %.2f\n", valor_jogador);
    printf("Computador: %.2f\n", valor_computador);
    
    if (valor_jogador > valor_computador) {
        printf("Voce venceu! ??\n");
    } else if (valor_jogador < valor_computador) {
        printf("Computador venceu! ??\n");
    } else {
        printf("Empate! ??\n");
    }
    
    limparBuffer();
}

void buscarPorContinente() {
    char continente_busca[MAX_NOME];
    
    printf("Digite o continente para buscar: ");
    fgets(continente_busca, MAX_NOME, stdin);
    continente_busca[strcspn(continente_busca, "\n")] = '\0';
    
    printf("\n=== RESULTADOS PARA %s ===\n", continente_busca);
    
    int encontradas = 0;
    for (int i = 0; i < total_cartas; i++) {
        if (strcmp(cartas[i].continente, continente_busca) == 0) {
            printf("- %s\n", cartas[i].nome);
            encontradas++;
        }
    }
    
    if (encontradas == 0) {
        printf("Nenhuma carta encontrada!\n");
    } else {
        printf("Total encontrado: %d cartas\n", encontradas);
    }
}

void salvarCartas() {
    FILE *arquivo = fopen("cartas.txt", "w");
    
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo!\n");
        return;
    }
    
    for (int i = 0; i < total_cartas; i++) {
        fprintf(arquivo, "%s\n", cartas[i].nome);
        fprintf(arquivo, "%s\n", cartas[i].continente);
        fprintf(arquivo, "%ld\n", cartas[i].populacao);
        fprintf(arquivo, "%.2f\n", cartas[i].area);
        fprintf(arquivo, "%.2f\n", cartas[i].pib);
        fprintf(arquivo, "%d\n", cartas[i].turistas);
        fprintf(arquivo, "%d\n", cartas[i].pontos_turisticos);
    }
    
    fclose(arquivo);
    printf("Cartas salvas com sucesso!\n");
}

void carregarCartas() {
    FILE *arquivo = fopen("cartas.txt", "r");
    
    if (arquivo == NULL) {
        printf("Nenhum arquivo de cartas encontrado.\n");
        return;
    }
    
    total_cartas = 0;
    char linha[MAX_NOME];
    
    while (fgets(linha, MAX_NOME, arquivo) != NULL && total_cartas < MAX_CARTAS) {
        Carta nova;
        
        strcpy(nova.nome, linha);
        nova.nome[strcspn(nova.nome, "\n")] = '\0';
        
        fgets(nova.continente, MAX_NOME, arquivo);
        nova.continente[strcspn(nova.continente, "\n")] = '\0';
        
        fscanf(arquivo, "%ld\n", &nova.populacao);
        fscanf(arquivo, "%f\n", &nova.area);
        fscanf(arquivo, "%f\n", &nova.pib);
        fscanf(arquivo, "%d\n", &nova.turistas);
        fscanf(arquivo, "%d\n", &nova.pontos_turisticos);
        
        cartas[total_cartas] = nova;
        total_cartas++;
        
        fgets(linha, MAX_NOME, arquivo);
    }
    
    fclose(arquivo);
    printf("%d cartas carregadas!\n", total_cartas);
}

void menu() {
    int opcao;
    char resposta;  // DECLARAÇÃO DA VARIÁVEL AQUI
    
    do {
        printf("\n=== SUPER TRUNFO PAISES ===\n");
        printf("1 - Cadastrar carta\n");
        printf("2 - Exibir todas as cartas\n");
        printf("3 - Jogar Super Trunfo\n");
        printf("4 - Buscar por continente\n");
        printf("5 - Estatisticas\n");
        printf("6 - Salvar cartas\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: 
                cadastrarCarta(); 
                break;
            case 2: 
                exibirCartas(); 
                break;
            case 3: 
                jogarTrunfo(); 
                break;
            case 4: 
                buscarPorContinente(); 
                break;
            case 5: 
                printf("\nTotal de cartas cadastradas: %d\n", total_cartas);
                break;
            case 6: 
                salvarCartas(); 
                break;
            case 0: 
                printf("Deseja salvar antes de sair? (s/n): ");
                limparBuffer();
                resposta = getchar();  // SÓ ATRIBUIÇÃO AQUI
                if (resposta == 's' || resposta == 'S') {
                    salvarCartas();
                }
                printf("Saindo...\n"); 
                break;
            default: 
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}
