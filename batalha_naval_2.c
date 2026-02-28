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
    int navioHorizontal[TAM_NAVIO]  = {3, 3, 3};
    int navioVertical[TAM_NAVIO]    = {3, 3, 3};
    int navioDiagonal1[TAM_NAVIO]   = {3, 3, 3};  // diagonal descendente (\)
    int navioDiagonal2[TAM_NAVIO]   = {3, 3, 3};  // diagonal ascendente  (/)

    // =============================================
    // 3. COORDENADAS INICIAIS DE CADA NAVIO
    // =============================================
    // Navio horizontal: linha 2, coluna 4 (ocupa colunas 4, 5, 6)
    int linhaH  = 2;
    int colunaH = 4;

    // Navio vertical: linha 5, coluna 1 (ocupa linhas 5, 6, 7)
    int linhaV  = 5;
    int colunaV = 1;

    // Navio diagonal 1 (descendente \): linha 0, coluna 0 -> (0,0),(1,1),(2,2)
    int linhaD1  = 0;
    int colunaD1 = 0;

    // Navio diagonal 2 (ascendente /): linha 6, coluna 8 -> (6,8),(7,7),(8,6)
    // Linha aumenta e coluna diminui simultaneamente
    int linhaD2  = 6;
    int colunaD2 = 8;

    // =============================================
    // 4. VALIDACAO DOS LIMITES DO TABULEIRO
    // =============================================
    // Navio horizontal: linha fixa, coluna avanca
    if (linhaH < 0 || linhaH >= TAMANHO ||
        colunaH < 0 || (colunaH + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio horizontal fora dos limites do tabuleiro!\n");
        return 1;
    }

    // Navio vertical: coluna fixa, linha avanca
    if (colunaV < 0 || colunaV >= TAMANHO ||
        linhaV < 0 || (linhaV + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio vertical fora dos limites do tabuleiro!\n");
        return 1;
    }

    // Navio diagonal 1 (descendente \): linha e coluna aumentam
    if (linhaD1 < 0 || (linhaD1 + TAM_NAVIO - 1) >= TAMANHO ||
        colunaD1 < 0 || (colunaD1 + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio diagonal 1 fora dos limites do tabuleiro!\n");
        return 1;
    }

    // Navio diagonal 2 (ascendente /): linha aumenta, coluna diminui
    if (linhaD2 < 0 || (linhaD2 + TAM_NAVIO - 1) >= TAMANHO ||
        colunaD2 > (TAMANHO - 1) || (colunaD2 - TAM_NAVIO + 1) < 0) {
        printf("Erro: Navio diagonal 2 fora dos limites do tabuleiro!\n");
        return 1;
    }

    // =============================================
    // 5. CALCULO DAS POSICOES DE CADA NAVIO
    // =============================================
    // Armazena as coordenadas de todos os navios para validar sobreposicao
    // Cada navio tem TAM_NAVIO posicoes (linha, coluna)
    int posicoes[4][TAM_NAVIO][2]; // [navio][posicao][0=linha,1=coluna]

    // Navio 0 - Horizontal
    for (int i = 0; i < TAM_NAVIO; i++) {
        posicoes[0][i][0] = linhaH;
        posicoes[0][i][1] = colunaH + i;
    }

    // Navio 1 - Vertical
    for (int i = 0; i < TAM_NAVIO; i++) {
        posicoes[1][i][0] = linhaV + i;
        posicoes[1][i][1] = colunaV;
    }

    // Navio 2 - Diagonal descendente (\): linha e coluna aumentam
    for (int i = 0; i < TAM_NAVIO; i++) {
        posicoes[2][i][0] = linhaD1 + i;
        posicoes[2][i][1] = colunaD1 + i;
    }

    // Navio 3 - Diagonal ascendente (/): linha aumenta, coluna diminui
    for (int i = 0; i < TAM_NAVIO; i++) {
        posicoes[3][i][0] = linhaD2 + i;
        posicoes[3][i][1] = colunaD2 - i;
    }

    // =============================================
    // 6. VALIDACAO DE SOBREPOSICAO ENTRE NAVIOS
    // =============================================
    char *nomes[] = {"Horizontal", "Vertical", "Diagonal desc.(\\)", "Diagonal asc.(/)"};

    for (int n1 = 0; n1 < 4; n1++) {
        for (int n2 = n1 + 1; n2 < 4; n2++) {
            for (int i = 0; i < TAM_NAVIO; i++) {
                for (int j = 0; j < TAM_NAVIO; j++) {
                    if (posicoes[n1][i][0] == posicoes[n2][j][0] &&
                        posicoes[n1][i][1] == posicoes[n2][j][1]) {
                        printf("Erro: Navio %s e navio %s se sobrepoem na posicao [%d][%d]!\n",
                               nomes[n1], nomes[n2],
                               posicoes[n1][i][0], posicoes[n1][i][1]);
                        return 1;
                    }
                }
            }
        }
    }

    // =============================================
    // 7. POSICIONAMENTO DOS NAVIOS NO TABULEIRO
    // =============================================
    // Posiciona o navio horizontal (percorre colunas)
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaH][colunaH + i] = navioHorizontal[i];
    }

    // Posiciona o navio vertical (percorre linhas)
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaV + i][colunaV] = navioVertical[i];
    }

    // Posiciona o navio diagonal descendente (\): linha e coluna aumentam
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaD1 + i][colunaD1 + i] = navioDiagonal1[i];
    }

    // Posiciona o navio diagonal ascendente (/): linha aumenta, coluna diminui
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaD2 + i][colunaD2 - i] = navioDiagonal2[i];
    }

    // =============================================
    // 8. EXIBICAO DO TABULEIRO
    // =============================================
    printf("\n=== BATALHA NAVAL - Tabuleiro Completo ===\n\n");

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
    printf("\nNavios posicionados:\n");
    printf("  Horizontal:          linha %d, colunas %d a %d\n",
           linhaH, colunaH, colunaH + TAM_NAVIO - 1);
    printf("  Vertical:            linhas %d a %d, coluna %d\n",
           linhaV, linhaV + TAM_NAVIO - 1, colunaV);
    printf("  Diagonal desc.(\\):   (%d,%d) -> (%d,%d) -> (%d,%d)\n",
           linhaD1, colunaD1, linhaD1 + 1, colunaD1 + 1, linhaD1 + 2, colunaD1 + 2);
    printf("  Diagonal asc.(/):    (%d,%d) -> (%d,%d) -> (%d,%d)\n",
           linhaD2, colunaD2, linhaD2 + 1, colunaD2 - 1, linhaD2 + 2, colunaD2 - 2);

    return 0;
}
