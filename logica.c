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

int verificarVencedor(Tabuleiro *tabuleiro)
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

void realizarJogadas(Tabuleiro *tabuleiro, JogadorTeclado *j)
{
    int linha, coluna;
    int jogadaValida = 0;

    while (!jogadaValida)
    {
        char simbolo = (j->tipo == 1) ? 'O' : 'X';
        printf("Jogador %c, digite a linha e a coluna (0 a 2) separadas por espaco: ", simbolo);

        if (scanf("%d %d", &linha, &coluna) != 2)
        {
            printf("\nEntrada invalida! Digite apenas numeros.\n\n");
            while (getchar() != '\n')
                ;
            continue;
        }

        if (linha >= 0 && linha < 3 && coluna >= 0 && coluna < 3 && tabuleiro->M[linha][coluna] == 0)
        {
            marcaJogada(tabuleiro, linha, coluna, j->tipo);
            jogadaValida = 1;
        }
        else
        {
            printf("\nJogada invalida! Casa ocupada ou fora dos limites (0 a 2).\n\n");
        }
    }
}

void configuraJogadores(Partida *ptPartida)
{
    ptPartida->j1.tipo = 1;
    ptPartida->j2.tipo = 4;
}

void inicia(Partida *ptPartida)
{
    inicializarTabuleiro(&ptPartida->t);
    configuraJogadores(ptPartida);

    int jogadas = 0;
    int vencedor = 0;

    JogadorTeclado *jogadorAtual = &ptPartida->j1;

    while (jogadas < 9 && vencedor == 0)
    {
        desenharTabuleiro(&ptPartida->t);
        realizarJogadas(&ptPartida->t, jogadorAtual);
        jogadas++;

        vencedor = verificarVencedor(&ptPartida->t);

        if (vencedor == 0)
        {
            jogadorAtual = (jogadorAtual == &ptPartida->j1) ? &ptPartida->j2 : &ptPartida->j1;
        }
    }

    desenharTabuleiro(&ptPartida->t);
    if (vencedor == 1)
    {
        printf("=== FIM DE JOGO: O JOGADOR 'O' VENCEU! ===\n");
    }
    else if (vencedor == 4)
    {
        printf("=== FIM DE JOGO: O JOGADOR 'X' VENCEU! ===\n");
    }
    else
    {
        printf("=== FIM DE JOGO: DEU VELHA! EMPATE. ===\n");
    }
}
