#include <stdio.h>
#include <stdlib.h>  // abs()

// Tamanho do tabuleiro
#define TAMANHO 10
// Tamanho dos navios (3 posicoes cada)
#define TAM_NAVIO 3
// Tamanho das matrizes de habilidade (5x5)
#define TAM_HAB 5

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
    int linhaH  = 2, colunaH = 4;   // Horizontal: (2,4),(2,5),(2,6)
    int linhaV  = 5, colunaV = 1;   // Vertical:   (5,1),(6,1),(7,1)
    int linhaD1 = 0, colunaD1 = 0;  // Diag desc:  (0,0),(1,1),(2,2)
    int linhaD2 = 6, colunaD2 = 8;  // Diag asc:   (6,8),(7,7),(8,6)

    // =============================================
    // 4. VALIDACAO DOS LIMITES DO TABULEIRO
    // =============================================
    if (linhaH < 0 || linhaH >= TAMANHO ||
        colunaH < 0 || (colunaH + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio horizontal fora dos limites!\n");
        return 1;
    }
    if (colunaV < 0 || colunaV >= TAMANHO ||
        linhaV < 0 || (linhaV + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio vertical fora dos limites!\n");
        return 1;
    }
    if (linhaD1 < 0 || (linhaD1 + TAM_NAVIO - 1) >= TAMANHO ||
        colunaD1 < 0 || (colunaD1 + TAM_NAVIO - 1) >= TAMANHO) {
        printf("Erro: Navio diagonal 1 fora dos limites!\n");
        return 1;
    }
    if (linhaD2 < 0 || (linhaD2 + TAM_NAVIO - 1) >= TAMANHO ||
        colunaD2 > (TAMANHO - 1) || (colunaD2 - TAM_NAVIO + 1) < 0) {
        printf("Erro: Navio diagonal 2 fora dos limites!\n");
        return 1;
    }

    // =============================================
    // 5. CALCULO DAS POSICOES E VALIDACAO DE SOBREPOSICAO
    // =============================================
    int posicoes[4][TAM_NAVIO][2];

    for (int i = 0; i < TAM_NAVIO; i++) {
        posicoes[0][i][0] = linhaH;          posicoes[0][i][1] = colunaH + i;  // Horizontal
        posicoes[1][i][0] = linhaV + i;      posicoes[1][i][1] = colunaV;      // Vertical
        posicoes[2][i][0] = linhaD1 + i;     posicoes[2][i][1] = colunaD1 + i; // Diag desc
        posicoes[3][i][0] = linhaD2 + i;     posicoes[3][i][1] = colunaD2 - i; // Diag asc
    }

    char *nomes[] = {"Horizontal", "Vertical", "Diagonal desc.(\\)", "Diagonal asc.(/)"};

    for (int n1 = 0; n1 < 4; n1++) {
        for (int n2 = n1 + 1; n2 < 4; n2++) {
            for (int i = 0; i < TAM_NAVIO; i++) {
                for (int j = 0; j < TAM_NAVIO; j++) {
                    if (posicoes[n1][i][0] == posicoes[n2][j][0] &&
                        posicoes[n1][i][1] == posicoes[n2][j][1]) {
                        printf("Erro: Navio %s e %s se sobrepoem em [%d][%d]!\n",
                               nomes[n1], nomes[n2],
                               posicoes[n1][i][0], posicoes[n1][i][1]);
                        return 1;
                    }
                }
            }
        }
    }

    // =============================================
    // 6. POSICIONAMENTO DOS NAVIOS NO TABULEIRO
    // =============================================
    for (int i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaH][colunaH + i]       = navioHorizontal[i];   // Horizontal
        tabuleiro[linhaV + i][colunaV]        = navioVertical[i];     // Vertical
        tabuleiro[linhaD1 + i][colunaD1 + i]  = navioDiagonal1[i];   // Diag desc
        tabuleiro[linhaD2 + i][colunaD2 - i]  = navioDiagonal2[i];   // Diag asc
    }

    // =============================================
    // 7. CRIACAO DAS MATRIZES DE HABILIDADE (5x5)
    //    Construidas dinamicamente com condicionais
    // =============================================
    int cone[TAM_HAB][TAM_HAB];
    int cruz[TAM_HAB][TAM_HAB];
    int octaedro[TAM_HAB][TAM_HAB];

    int centro = TAM_HAB / 2;  // centro da matriz = 2

    // --- CONE: ponto de origem no topo, expande para baixo ---
    // Linha i: colunas a distancia <= i do centro sao afetadas
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (abs(j - centro) <= i) {
                cone[i][j] = 1;
            } else {
                cone[i][j] = 0;
            }
        }
    }

    // --- CRUZ: linha central e coluna central formam a cruz ---
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (i == centro || j == centro) {
                cruz[i][j] = 1;
            } else {
                cruz[i][j] = 0;
            }
        }
    }

    // --- OCTAEDRO (losango): distancia Manhattan ao centro <= centro ---
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (abs(i - centro) + abs(j - centro) <= centro) {
                octaedro[i][j] = 1;
            } else {
                octaedro[i][j] = 0;
            }
        }
    }

    // =============================================
    // 8. EXIBICAO DAS MATRIZES DE HABILIDADE
    // =============================================
    printf("=== MATRIZES DE HABILIDADE (5x5) ===\n\n");

    printf("  CONE (expande para baixo):\n");
    for (int i = 0; i < TAM_HAB; i++) {
        printf("  ");
        for (int j = 0; j < TAM_HAB; j++) {
            printf("%d ", cone[i][j]);
        }
        printf("\n");
    }

    printf("\n  CRUZ (linha e coluna central):\n");
    for (int i = 0; i < TAM_HAB; i++) {
        printf("  ");
        for (int j = 0; j < TAM_HAB; j++) {
            printf("%d ", cruz[i][j]);
        }
        printf("\n");
    }

    printf("\n  OCTAEDRO (losango):\n");
    for (int i = 0; i < TAM_HAB; i++) {
        printf("  ");
        for (int j = 0; j < TAM_HAB; j++) {
            printf("%d ", octaedro[i][j]);
        }
        printf("\n");
    }

    // =============================================
    // 9. INTEGRACAO DAS HABILIDADES AO TABULEIRO
    //    Ponto de origem = centro da habilidade no tabuleiro
    //    Valor 5 marca area de efeito (sem sobrescrever navios)
    // =============================================

    // Pontos de origem de cada habilidade no tabuleiro
    int origemConeL = 2, origemConeC = 7;   // Cone centrado em (2,7)
    int origemCruzL = 5, origemCruzC = 5;   // Cruz centrada em (5,5)
    int origemOctaL = 7, origemOctaC = 4;   // Octaedro centrado em (7,4)

    // --- Sobrepor CONE ao tabuleiro ---
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (cone[i][j] == 1) {
                int linTab = origemConeL - centro + i;
                int colTab = origemConeC - centro + j;
                // Verifica limites do tabuleiro
                if (linTab >= 0 && linTab < TAMANHO &&
                    colTab >= 0 && colTab < TAMANHO) {
                    // Marca apenas se for agua (nao sobrescreve navios)
                    if (tabuleiro[linTab][colTab] == 0) {
                        tabuleiro[linTab][colTab] = 5;
                    }
                }
            }
        }
    }

    // --- Sobrepor CRUZ ao tabuleiro ---
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (cruz[i][j] == 1) {
                int linTab = origemCruzL - centro + i;
                int colTab = origemCruzC - centro + j;
                if (linTab >= 0 && linTab < TAMANHO &&
                    colTab >= 0 && colTab < TAMANHO) {
                    if (tabuleiro[linTab][colTab] == 0) {
                        tabuleiro[linTab][colTab] = 5;
                    }
                }
            }
        }
    }

    // --- Sobrepor OCTAEDRO ao tabuleiro ---
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (octaedro[i][j] == 1) {
                int linTab = origemOctaL - centro + i;
                int colTab = origemOctaC - centro + j;
                if (linTab >= 0 && linTab < TAMANHO &&
                    colTab >= 0 && colTab < TAMANHO) {
                    if (tabuleiro[linTab][colTab] == 0) {
                        tabuleiro[linTab][colTab] = 5;
                    }
                }
            }
        }
    }

    // =============================================
    // 10. EXIBICAO DO TABULEIRO COMPLETO
    // =============================================
    printf("\n=== BATALHA NAVAL - Tabuleiro com Habilidades ===\n\n");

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

    // =============================================
    // 11. LEGENDA E RESUMO
    // =============================================
    printf("\nLegenda: 0 = Agua | 3 = Navio | 5 = Habilidade\n");

    printf("\nNavios posicionados:\n");
    printf("  Horizontal:          linha %d, colunas %d a %d\n",
           linhaH, colunaH, colunaH + TAM_NAVIO - 1);
    printf("  Vertical:            linhas %d a %d, coluna %d\n",
           linhaV, linhaV + TAM_NAVIO - 1, colunaV);
    printf("  Diagonal desc.(\\):   (%d,%d)->(%d,%d)->(%d,%d)\n",
           linhaD1, colunaD1, linhaD1 + 1, colunaD1 + 1, linhaD1 + 2, colunaD1 + 2);
    printf("  Diagonal asc.(/):    (%d,%d)->(%d,%d)->(%d,%d)\n",
           linhaD2, colunaD2, linhaD2 + 1, colunaD2 - 1, linhaD2 + 2, colunaD2 - 2);

    printf("\nHabilidades aplicadas:\n");
    printf("  Cone:      origem em (%d,%d)\n", origemConeL, origemConeC);
    printf("  Cruz:      origem em (%d,%d)\n", origemCruzL, origemCruzC);
    printf("  Octaedro:  origem em (%d,%d)\n", origemOctaL, origemOctaC);

    return 0;
}
