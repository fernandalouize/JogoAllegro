#ifndef PERIGOS_H
#define PERIGOS_H

/* 
perigos.h cuida de todos os 6 perigos da fase
todos eles custma 1 vida
*/

#include "jogo.h"

#define PERIGOS_MAX 32

// os 6 tipos de perigo
typedef enum {
    PERIGO_ASPIRADOR,   // dirige para frente e para tras
    PERIGO_LIVRO,     // cai do ceu quando o gatinho se aproxima
    PERIGO_ARMADILHA,     // armadilha de rato no chao
    PERIGO_CACTO,   // cacto parado na prateleira
    PERIGO_PORTA,     // porta que balanca de um lado para o outro
    PERIGO_CAFE    // cafe no chao 
} TipoPerigo;

// perigos. todos os peigos estao nessa struct, entao alguns campos sao usados por algumas apenas
typedef struct {
    TipoPerigo tipo;
    float x, y;                // topo-esquerda do elemento
    float vx, vy;              // vx para roomba e vy para o lirvo 
    int largura, altura;
    bool ativo;               // falso = usou ja, ex livro ja caiu
    float patrulha_min, patrulha_max; // romba: bordas porta inicio
    bool acionado;            // livro ja comecou a cair?
    ALLEGRO_BITMAP *bitmap;    // sprite do perigo 
} Perigo;

// array com todos os perigos + contagme de pergios 
typedef struct {
    Perigo perigos[PERIGOS_MAX];
    int num_perigos;
} GerenciadorPerigos;

// coloca todos os perigos
void perigos_inicializar(GerenciadorPerigos *hm);

// move os perigos que se movem 
void perigos_atualizar(GerenciadorPerigos *hm, float x_jogador);

// desenha os perigos
void perigos_desenhar(const GerenciadorPerigos *hm, float camera_x);

// destroi os pergios
void perigos_destruir(GerenciadorPerigos *hm);

#endif
