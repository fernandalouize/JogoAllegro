#ifndef HUD_H
#define HUD_H

/* 
hud.h - Heads-up Display, cuida dos textos e overlays desenhados na tela

(como a barrinha de saúde, o pause, o indicador de pulo duplo, etc)

Tudo é desenhado após o camera transform, então todos estão anexados na janela e não
se movem junto com o fundo 
*/

#include "jogo.h"
#include "player.h"

void hud_desenhaPv(const Jogador *p);                    // barra de saude
void hud_desenhaPausa(void);                            // indicador de pausa
void hud_desenha_indicador_puloDuplo(const Jogador *p); // indica que o gatinho tem pulo duplo

#endif
