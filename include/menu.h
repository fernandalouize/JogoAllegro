#ifndef MENU_H
#define MENU_H
/*
menu.h - cuida do menu principal e do game-over 
*/


#include "jogo.h"

// 0 = começo ; 1 = acabar ; 2 = mudar volume
typedef struct {
    int selecionado;
} Menu;

void menu_inicia(Menu *menu);
void menu_atualiza(Menu *menu, Jogo *jogo);
void menu_desenha(const Menu *menu, const Jogo *jogo);

void fimDeJogo_atualizar(Jogo *jogo);
void fimDeJogo_desenhar(const Jogo *jogo);

#endif
