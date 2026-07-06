#include "items.h"
#include "assets.h"


/* 
cuida apenas da posicao, sprites e opcoes dos itens
os efeitos sao responsabilidade do main.c, jaq ue sao dinamicas de jogo 
*/

// carrega o sprite
static void item_add(GerenciadorItens *im, TipoItem tipo, float x, float y) {
    if (im->num_itens >= ITENS_MAX) return;
    Item *it = &im->itens[im->num_itens++];
    it->tipo = tipo;
    it->x = x;
    it->y = y;
    it->largura = 20;
    it->altura = 20;
    it->coletado = false;
    it->bitmap = NULL;

    switch (tipo) {
    case ITEM_CURA:
        it->bitmap = carregar_sprite(ASSET_PEIXE);
        break;
    case ITEM_PULODUPLO:
        it->bitmap = carregar_sprite(ASSET_PENA);
        break;
    }
}

//coloca os itens no nivel
void itens_inicia(GerenciadorItens *im) {
    im->num_itens = 0;

    // coloca os peixinhos ao longo do jogo
    item_add(im, ITEM_CURA, 450,  525);
    item_add(im, ITEM_CURA, 1950, 525);
    item_add(im, ITEM_CURA, 3700, 525);
    item_add(im, ITEM_CURA, 5300, 525);

    // MUITOS peixinhos no final. nao sao muito uteis ja que o jogador ja esta acabando
    item_add(im, ITEM_CURA, 6000, 525);
    item_add(im, ITEM_CURA, 6050, 525);
    item_add(im, ITEM_CURA, 6100, 525);
    item_add(im, ITEM_CURA, 6150, 525);
    item_add(im, ITEM_CURA, 6200, 525);
    item_add(im, ITEM_CURA, 6250, 525);
    item_add(im, ITEM_CURA, 6300, 525);



    // uma pena de double jump, em CIMA da escalada grande 
    item_add(im, ITEM_PULODUPLO, 2650, 280);
}

//desenha todos os itens nao coletados
void itens_desenha(const GerenciadorItens *im, float camera_x) {
    for (int i = 0; i < im->num_itens; i++) {
        const Item *it = &im->itens[i];
        if (it->coletado) continue;

        float dx = it->x - camera_x;
        if (dx + it->largura < 0 || dx > LARGURA_TELA) continue;

        if (it->bitmap) {
            int bw = al_get_bitmap_width(it->bitmap);
            int bh = al_get_bitmap_height(it->bitmap);
            al_draw_scaled_bitmap(it->bitmap, 0, 0, bw, bh,
                                  dx, it->y, it->largura, it->altura, 0);
        }
    }
}

//libera o bitmap de todos os itens
void itens_destroi(GerenciadorItens *im) {
    for (int i = 0; i < im->num_itens; i++) {
        if (im->itens[i].bitmap) {
            al_destroy_bitmap(im->itens[i].bitmap);
            im->itens[i].bitmap = NULL;
        }
    }
}
