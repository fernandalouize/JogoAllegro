#ifndef LEVEL_H
#define LEVEL_H

/*
level.h - cuida do mundo onde o gato anda (fundo, plataformas, camera)

*/


#include "jogo.h"

#define PLATAFORMAS_MAX 64   // arrey fixo de tamanho 64 para as plataformas

/*
As plataformas são retangulos sólidos e são usados para:
   * escadas
   * segmentos de chão (com os espaços para o jogador pular)
   * estantes flutuantes
*/

typedef struct Plataforma Plataforma;
struct Plataforma {
    float x, y;          // topo esquerda nas coordenadas do mundo
    int largura, altura;
    bool escalavel;      // 1 quando é uma escada
};

// O nível é um array de plataformas com um fundo 
typedef struct {
    Plataforma plataformas[PLATAFORMAS_MAX];
    int num_plataformas;            // quantas plataformas do array estao em uso
    ALLEGRO_BITMAP *fundo;   // bitmap do fundo
} Nivel;

void nivel_inicializar(Nivel *nivel);                       // plataformas + fundo
void nivel_desenhar(const Nivel *nivel, float camera_x); // desenha o fundo e as plataformas
void nivel_destruir(Nivel *nivel);                    // libera a memoria

// move a camera para acompanhar o player
void camera_atualizar(Jogo *jogo, float x_jogador);

#endif
