#include "jogo.h"

void configuraJogadores(Partida *ptPartida)
{
    ptPartida->j1.tipo = 1;
    ptPartida->j1.tabuleiro = &ptPartida->t;

    ptPartida->j2.tipo = 4;
    ptPartida->j2.tabuleiro = &ptPartida->t;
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
        realizarJogadas(jogadorAtual);
        jogadas++;

        vencedor = verificadorVencedor(&ptPartida->t);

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
