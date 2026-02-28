#include <stdio.h>

// Tamanho do tabuleiro
#define TAMANHO 10
// Tamanho dos navios (3 posicoes cada)
#define TAM_NAVIO 3

int main() {
    // =============================================
    // 1. REPRESENTACAO DO TABULEIRO (matriz 10x10)
    // =============================================
    int tabuleiro[TAMANHO][TAMANHO];

    // Inicializa todas as posicoes com 0 (agua)
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // =============================================
    // 2. DECLARACAO DOS NAVIOS (vetores de tamanho 3)
    // =============================================
    // Cada posicao do navio carrega o valor 3
    int navioHorizontal[TAM_NAVIO] = {3, 3, 3};
    int navioVertical[TAM_NAVIO]   = {3, 3, 3};

    // Coordenadas iniciais (linha, coluna) de cada navio
    // Navio horizontal: linha 2, coluna 4 (ocupa colunas 4, 5, 6)
    int linhaH  = 2;
    int colunaH = 4;

    // Navio vertical: linha 5, coluna 1 (ocupa linhas 5, 6, 7)
    int linhaV  = 5;
    int colunaV = 1;

    // =============================================
    // 3. VALIDACAO DOS LIMITES DO TABULEIRO
    // =============================================
    // Verifica se o navio horizontal cabe no tabuleiro
    if (linhaH < 0 || linhaH >= TAMANHO ||
        colunaH < 0 || (colunaH + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio horizontal fora dos limites do tabuleiro!\n");
        return 1;
    }

    // Verifica se o navio vertical cabe no tabuleiro
    if (colunaV < 0 || colunaV >= TAMANHO ||
        linhaV < 0 || (linhaV + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio vertical fora dos limites do tabuleiro!\n");
        return 1;
    }

    // =============================================
    // 4. VALIDACAO DE SOBREPOSICAO
    // =============================================
    // Verifica se alguma posicao dos dois navios coincide
    for (int i = 0; i < TAM_NAVIO; i++) {
        for (int j = 0; j < TAM_NAVIO; j++) {
            // Posicoes do navio horizontal: (linhaH, colunaH + i)
            // Posicoes do navio vertical:   (linhaV + j, colunaV)
            if (linhaH == (linhaV + j) && (colunaH + i) == colunaV) {
                printf("Erro: Os navios se sobrepoem na posicao [%d][%d]!\n",
                       linhaH, colunaH + i);
                return 1;
            }
        }
    }

    // =============================================
    // 5. POSICIONAMENTO DOS NAVIOS NO TABULEIRO
    // =============================================
    // Posiciona o navio horizontal (percorre colunas)
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaH][colunaH + i] = navioHorizontal[i];
    }

    // Posiciona o navio vertical (percorre linhas)
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaV + i][colunaV] = navioVertical[i];
    }

    // =============================================
    // 6. EXIBICAO DO TABULEIRO
    // =============================================
    printf("\n=== BATALHA NAVAL - Tabuleiro ===\n\n");

    // Cabecalho com indices das colunas
    printf("    ");
    for (int j = 0; j < TAMANHO; j++) {
        printf(" %d", j);
    }
    printf("\n");

    // Linha separadora
    printf("    ");
    for (int j = 0; j < TAMANHO; j++) {
        printf("--");
    }
    printf("-\n");

    // Conteudo do tabuleiro com indice da linha
    for (int i = 0; i < TAMANHO; i++) {
        printf(" %d | ", i);
        for (int j = 0; j < TAMANHO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    printf("\nLegenda: 0 = Agua | 3 = Navio\n");
    printf("Navio Horizontal: linha %d, colunas %d a %d\n",
           linhaH, colunaH, colunaH + TAM_NAVIO - 1);
    printf("Navio Vertical:   linha %d a %d, coluna %d\n",
           linhaV, linhaV + TAM_NAVIO - 1, colunaV);

    return 0;
}
