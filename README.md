# Jogo-Estruturada

Jogo da velha para terminal em C, feito com programação estruturada.

O tabuleiro é uma matriz 3x3 dentro de uma struct. O jogador O marca 1 e o X marca 4,
então uma linha, coluna ou diagonal que soma 3 é vitória do O e uma que soma 12 é vitória do X.

## Como compilar e jogar

```sh
gcc -Wall -Wextra -o jogo_da_velha main.c logica.c
./jogo_da_velha
```

Em cada jogada, digite a linha e a coluna (de 0 a 2) separadas por espaço.

## Arquivos

- `jogo.h`: structs (`Tabuleiro`, `JogadorTeclado`, `Partida`) e declarações das funções
- `logica.c`: desenho do tabuleiro, leitura e validação das jogadas, verificação do vencedor
- `main.c`: cria a partida e inicia o jogo
