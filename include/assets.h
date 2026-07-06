#ifndef ASSETS_H
#define ASSETS_H

/* 
Fiz o assets.h com duas funcoes:
1 - Um arquivo que tem todos os caminhos para os assets (nos defines)
2 - A funcao de load sprite com verificacao. Fiz um placeholder antes de criar os sprites também mas já removi

*/

#include "jogo.h"

// audios
#define ASSET_MUSICA_MENU   "assets/audio/menu_musica.ogg"
#define ASSET_MUSICA_JOGO   "assets/audio/jogo_musica.ogg"

// sprites do gatinho
#define ASSET_GATO_PARADO   "assets/imagens/fred_parado.png"
#define ASSET_GATO_ANDAR1  "assets/imagens/fred_anda1.png"
#define ASSET_GATO_ANDAR2  "assets/imagens/fred_anda2.png"
#define ASSET_GATO_PULO   "assets/imagens/fred_pula.png"
#define ASSET_GATO_AGACHAR "assets/imagens/fred_agacha.png"
#define ASSET_GATO_ESCALAR  "assets/imagens/fred_escala.png"

// fundo 
#define ASSET_FUNDO            "assets/imagens/fundo.png"

// obstaculos
#define ASSET_ASPIRADOR  "assets/imagens/aspirador.png"
#define ASSET_LIVRO    "assets/imagens/livro.png"
#define ASSET_ARMADILHA    "assets/imagens/armadilha.png"
#define ASSET_CACTO  "assets/imagens/cacto.png"
#define ASSET_PORTA    "assets/imagens/porta.png"
#define ASSET_CAFE  "assets/imagens/cafederramado.png"

// itens bons 
#define ASSET_PEIXE    "assets/imagens/peixe.png"
#define ASSET_PENA "assets/imagens/pena.png"

// imagens gatinho no final
#define ASSET_FOTO1 "assets/imagens/foto_gato_1.png"
#define ASSET_FOTO2 "assets/imagens/foto_gato_2.png"

// ve se o sprite existe; caso nao exista, dá erro 
ALLEGRO_BITMAP *carregar_sprite(const char *caminho);

// cria a fonte do embutida allegro 
void assets_inicializar(void);

// todos fazem o draw com essa fonte
ALLEGRO_FONT *recursos_fonte_embutida(void);

#endif
