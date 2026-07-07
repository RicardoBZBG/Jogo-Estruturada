#include "jogo.h"

void realizarJogadas(JogadorTeclado *j)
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

        if (linha >= 0 && linha < 3 && coluna >= 0 && coluna < 3 && j->tabuleiro->M[linha][coluna] == 0)
        {
            marcaJogada(j->tabuleiro, linha, coluna, j->tipo);
            jogadaValida = 1;
        }
        else
        {
            printf("\nJogada invalida! Casa ocupada ou fora dos limites (0 a 2).\n\n");
        }
    }
}