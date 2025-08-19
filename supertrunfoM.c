#include <stdio.h>
#include <string.h>

// Estrutura para armazenar os dados de cada carta
struct Carta {
    char nome[50];
    int populacao;
    float area;
    float pib;
    int pontosTuristicos;
    float densidade; // Regra especial: MENOR vence
};

// Função auxiliar para obter o valor de um atributo específico de uma carta
// Isso evita repetir o bloco 'switch' várias vezes e deixa o código mais limpo.
float obterValor(struct Carta c, int atributo) {
    switch (atributo) {
        case 1: return (float)c.populacao;
        case 2: return c.area;
        case 3: return c.pib;
        case 4: return (float)c.pontosTuristicos;
        case 5: return c.densidade;
        default: return 0; // Valor padrão para opção inválida
    }
}

// Função para obter o nome do atributo com base no número
const char* obterNomeAtributo(int atributo) {
    switch (atributo) {
        case 1: return "População";
        case 2: return "Área";
        case 3: return "PIB";
        case 4: return "Pontos Turísticos";
        case 5: return "Densidade Demográfica";
        default: return "Desconhecido";
    }
}


int main() {
    // Inicialização das duas cartas para a disputa
    struct Carta carta1 = {"Brasil", 214000000, 8515767, 22000, 50, 25.1};
    struct Carta carta2 = {"Japão", 125000000, 377975, 40000, 30, 333.3};

    int opcao1, opcao2;
    int pontos_c1 = 0; // Pontos da Carta 1
    int pontos_c2 = 0; // Pontos da Carta 2

    printf("==== SUPER TRUNFO - NÍVEL MESTRE ====\n");
    printf("Disputa: %s X %s\n\n", carta1.nome, carta2.nome);

    // Menu para escolher o primeiro atributo
    printf("Escolha o 1º atributo para comparar:\n");
    printf("1 - População\n");
    printf("2 - Área\n");
    printf("3 - PIB\n");
    printf("4 - Pontos Turísticos\n");
    printf("5 - Densidade Demográfica (menor vence)\n");
    printf("Sua escolha: ");
    scanf("%d", &opcao1);

    // Menu dinâmico para o segundo atributo (não mostra o que já foi escolhido)
    printf("\nEscolha o 2º atributo (diferente do primeiro):\n");
    for (int i = 1; i <= 5; i++) {
        if (i == opcao1) continue; // Pula a opção já escolhida
        printf("%d - %s\n", i, obterNomeAtributo(i));
    }
    printf("Sua escolha: ");
    scanf("%d", &opcao2);

    // Validação para garantir que os atributos são diferentes
    if (opcao1 == opcao2) {
        printf("\nVocê escolheu atributos repetidos! A rodada foi invalidada.\n");
        return 1; // Termina o programa com um código de erro
    }

    // --- RODADA 1: Comparando o primeiro atributo ---
    float valor1_c1 = obterValor(carta1, opcao1);
    float valor1_c2 = obterValor(carta2, opcao2);

    printf("\n--- 1ª Rodada: %s ---\n", obterNomeAtributo(opcao1));
    printf("%s: %.2f\n", carta1.nome, valor1_c1);
    printf("%s: %.2f\n", carta2.nome, valor1_c2);

    // Compara os valores (lembrando da regra especial da densidade)
    if (opcao1 == 5) { // Se for densidade, menor vence
        if (valor1_c1 < valor1_c2) {
            pontos_c1++;
            printf("Vencedor da rodada: %s\n", carta1.nome);
        } else if (valor1_c2 < valor1_c1) {
            pontos_c2++;
            printf("Vencedor da rodada: %s\n", carta2.nome);
        } else {
            printf("A rodada empatou!\n");
        }
    } else { // Para todos os outros atributos, maior vence
        if (valor1_c1 > valor1_c2) {
            pontos_c1++;
            printf("Vencedor da rodada: %s\n", carta1.nome);
        } else if (valor1_c2 > valor1_c1) {
            pontos_c2++;
            printf("Vencedor da rodada: %s\n", carta2.nome);
        } else {
            printf("A rodada empatou!\n");
        }
    }

    // --- RODADA 2: Comparando o segundo atributo ---
    float valor2_c1 = obterValor(carta1, opcao2);
    float valor2_c2 = obterValor(carta2, opcao2);

    printf("\n--- 2ª Rodada: %s ---\n", obterNomeAtributo(opcao2));
    printf("%s: %.2f\n", carta1.nome, valor2_c1);
    printf("%s: %.2f\n", carta2.nome, valor2_c2);

    // Compara os valores (lembrando da regra especial da densidade)
    if (opcao2 == 5) { // Se for densidade, menor vence
        if (valor2_c1 < valor2_c2) {
            pontos_c1++;
            printf("Vencedor da rodada: %s\n", carta1.nome);
        } else if (valor2_c2 < valor2_c1) {
            pontos_c2++;
            printf("Vencedor da rodada: %s\n", carta2.nome);
        } else {
            printf("A rodada empatou!\n");
        }
    } else { // Para todos os outros atributos, maior vence
        if (valor2_c1 > valor2_c2) {
            pontos_c1++;
            printf("Vencedor da rodada: %s\n", carta1.nome);
        } else if (valor2_c2 > valor2_c1) {
            pontos_c2++;
            printf("Vencedor da rodada: %s\n", carta2.nome);
        } else {
            printf("A rodada empatou!\n");
        }
    }

    // --- RESULTADO FINAL ---
    printf("\n==== PLACAR FINAL ====\n");
    printf("%s: %d ponto(s)\n", carta1.nome, pontos_c1);
    printf("%s: %d ponto(s)\n", carta2.nome, pontos_c2);
    
    // Compara a pontuação final para declarar o grande vencedor
    if (pontos_c1 > pontos_c2) {
        printf("\nO GRANDE VENCEDOR É %s!\n", carta1.nome);
    } else if (pontos_c2 > pontos_c1) {
        printf("\nO GRANDE VENCEDOR É %s!\n", carta2.nome);
    } else {
        printf("\nA DISPUTA TERMINOU EM EMPATE!\n");
    }

    return 0; // Termina o programa com sucesso
}