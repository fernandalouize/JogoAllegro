#include "assets.h"

static ALLEGRO_FONT *fonte_embutida = NULL;

void assets_inicializar(void) {
    fonte_embutida = al_create_builtin_font();
    if (!fonte_embutida) {
        fprintf(stderr, "Erro: falha ao criar fonte\n");
    }
}

ALLEGRO_FONT *recursos_fonte_embutida(void) {
    return fonte_embutida;
}

ALLEGRO_BITMAP *carregar_sprite(const char *caminho) {
    ALLEGRO_BITMAP *bmp = al_load_bitmap(caminho);

    if (bmp) {
        return bmp;
    }

    fprintf(stderr, "Erro: falha ao criar sprites\n");
    return NULL; 
}
