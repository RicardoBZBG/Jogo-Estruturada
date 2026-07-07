#include "jogo.h"

void inicializarTabuleiro(Tabuleiro *tabuleiro)
{
    for (int linha = 0; linha < 3; linha++)
    {
        for (int coluna = 0; coluna < 3; coluna++)
        {
            tabuleiro->M[linha][coluna] = 0;
        }
    }
}

void desenharTabuleiro(Tabuleiro *tabuleiro)
{
    printf("\033[2J\033[H");

    printf("\n=== JOGO DA VELHA ===\n\n");

    for (int linha = 0; linha < 3; linha++)
    {
        for (int coluna = 0; coluna < 3; coluna++)
        {
            char simbolo = ' ';
            if (tabuleiro->M[linha][coluna] == 1)
            {
                simbolo = 'O';
            }
            else if (tabuleiro->M[linha][coluna] == 4)
            {
                simbolo = 'X';
            }

            printf(" %c ", simbolo);
            if (coluna < 2)
                printf("|");
        }
        printf("\n");
        if (linha < 2)
            printf("---|---|---\n");
    }
    printf("\n");
}

int verificadorVencedor(Tabuleiro *tabuleiro)
{
    int soma;

    for (int linha = 0; linha < 3; linha++)
    {
        soma = tabuleiro->M[linha][0] + tabuleiro->M[linha][1] + tabuleiro->M[linha][2];
        if (soma == 3)
            return 1;
        if (soma == 12)
            return 4;
    }

    for (int coluna = 0; coluna < 3; coluna++)
    {
        soma = tabuleiro->M[0][coluna] + tabuleiro->M[1][coluna] + tabuleiro->M[2][coluna];
        if (soma == 3)
            return 1;
        if (soma == 12)
            return 4;
    }

    soma = tabuleiro->M[0][0] + tabuleiro->M[1][1] + tabuleiro->M[2][2];
    if (soma == 3)
        return 1;
    if (soma == 12)
        return 4;

    soma = tabuleiro->M[0][2] + tabuleiro->M[1][1] + tabuleiro->M[2][0];
    if (soma == 3)
        return 1;
    if (soma == 12)
        return 4;

    return 0;
}

void marcaJogada(Tabuleiro *tabuleiro, int x, int y, int tipo)
{
    tabuleiro->M[x][y] = tipo;
}
