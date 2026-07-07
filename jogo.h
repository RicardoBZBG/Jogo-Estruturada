#ifndef JOGO_H
#define JOGO_H

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int M[3][3];
} Tabuleiro;

typedef struct {
    int tipo;
    Tabuleiro *tabuleiro;
} JogadorTeclado;

typedef struct {
    Tabuleiro t;
    JogadorTeclado j1;
    JogadorTeclado j2;
} Partida;

void inicializarTabuleiro(Tabuleiro *ptTabuleiro);
void desenharTabuleiro(Tabuleiro *ptTabuleiro);
int verificadorVencedor(Tabuleiro *ptTabuleiro);
void marcaJogada(Tabuleiro *ptTabuleiro, int x, int y, int tipo);
void realizarJogadas(JogadorTeclado *j);
void configuraJogadores(Partida *ptPartida);
void inicia(Partida *ptPartida);

#endif