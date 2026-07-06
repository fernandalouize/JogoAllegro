#include "hud.h"
#include "assets.h"

/*
screenoverlays, usa coordenadas puras porque o main.c vai desenhar DEPOIS de fazer o transform com a camera
*/


// desenha a barra de saude
void hud_desenhaPv(const Jogador *p) {
    ALLEGRO_FONT *font = recursos_fonte_embutida();

    float barra_x = 10, barra_y = 10;
    float barra_l = 120, barra_a = 16;

    // fundo vazio
    al_draw_filled_rectangle(barra_x, barra_y, barra_x + barra_l, barra_y + barra_a,
                             al_map_rgb(60, 0, 0));

    // fracao de saude restante (0.0 ate 1.0)
    float preenchimento = (float)p->pv / p->pv_max;
    ALLEGRO_COLOR cor_pv;
    if (preenchimento > 0.5f)       cor_pv = al_map_rgb(0, 200, 0);     // total
    else if (preenchimento > 0.25f) cor_pv = al_map_rgb(255, 165, 0);   // machucado
    else                   cor_pv = al_map_rgb(255, 0, 0);     // em perigo

    // preenche
    al_draw_filled_rectangle(barra_x, barra_y, barra_x + barra_l * preenchimento,
                             barra_y + barra_a, cor_pv);
    // outline
    al_draw_rectangle(barra_x, barra_y, barra_x + barra_l, barra_y + barra_a,
                      al_map_rgb(200, 200, 200), 1);

    if (font) {
        char texto_pv[16];
        snprintf(texto_pv, sizeof(texto_pv), "HP: %d/%d", p->pv, p->pv_max);
        al_draw_text(font, al_map_rgb(255, 255, 255), barra_x + barra_l + 8,
                     barra_y + 2, 0, texto_pv);
    }
}

// uma tela preta parcialmente transparente acima de todo + texto para quando pausar
void hud_desenhaPausa(void) {
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 150)); // transparencia para o jogo ainda ser visivel

    ALLEGRO_FONT *font = recursos_fonte_embutida();
    if (font) {
        al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, ALTURA_TELA / 2 - 20, ALLEGRO_ALIGN_CENTRE, "=== PAUSADO ===");
        al_draw_text(font, al_map_rgb(200, 200, 200), LARGURA_TELA / 2, ALTURA_TELA / 2 + 10, ALLEGRO_ALIGN_CENTRE, "Pressione P ou Esc para continuar");
    }
}

// aviso pequeno no topo esquerod da tela quando pega o double jump
void hud_desenha_indicador_puloDuplo(const Jogador *p) {
    if (!p->tem_pulo_duplo) return;
    ALLEGRO_FONT *font = recursos_fonte_embutida();
    if (font) {
        al_draw_text(font, al_map_rgb(150, 200, 255), LARGURA_TELA - 100, 10,
                     0, "PULO DUPLO");
    }
}
