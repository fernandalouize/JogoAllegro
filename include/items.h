#ifndef ITEMS_H
#define ITEMS_H

/*
itens.h - cuida dos itens. Eles são parecidos com os perigos, mas eles ajudam

Temos dois itens: o peixinho (fornece uma vida extra) e a pena (pulo duplo ativa)*/

#include "jogo.h"

#define ITENS_MAX 16

typedef enum {
    ITEM_CURA,         // aumenta 1 HP 
    ITEM_PULODUPLO   // desbloqueia o double-jump permanentemente
} TipoItem;

typedef struct {
    TipoItem tipo;
    float x, y;
    int largura, altura;
    bool coletado;          // depois de coletado, nao pode ser pego de novo 
    ALLEGRO_BITMAP *bitmap;
} Item;

typedef struct {
    Item itens[ITENS_MAX];
    int num_itens;
} GerenciadorItens;

void itens_inicia(GerenciadorItens *im);
void itens_desenha(const GerenciadorItens *im, float camera_x);
void itens_destroi(GerenciadorItens *im);

#endif
