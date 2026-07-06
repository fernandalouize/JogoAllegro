#include "level.h"
#include "assets.h"

/* 
Desenha o mundo com o fundo parallax e move a camera

tem duas coordenadas: a do MUNDO (onde elas realmente estao) e a da TELA (porque eu mudei o tamanho)
eu corrijo subtraindo, então fica: screen_x = world_x - camera_x 
*/


// adiciona plataforma para o array to nivel. 
static void adicionar_plataforma(Nivel *nivel, float x, float y, int l, int a, bool escalavel) {
    if (nivel->num_plataformas >= PLATAFORMAS_MAX)
        return;
    Plataforma *p = &nivel->plataformas[nivel->num_plataformas++];
    p->x = x;
    p->y = y;
    p->largura = l;
    p->altura = a;
    p->escalavel = escalavel;
}


// coloca o nivel inteiro. o ALTURA_JOGO é 600px, entao o chao esta em 550. a camera mostra so os 360 de baixo
void nivel_inicializar(Nivel *nivel) {
    nivel->num_plataformas = 0;

    // segmentos de CHAO. as gaps entre os valores de x sao os buracos para o gatinho pular 
    adicionar_plataforma(nivel, 0,    550, 600, 50, false);
    adicionar_plataforma(nivel, 720,  550, 450, 50, false);
    adicionar_plataforma(nivel, 1280, 550, 400, 50, false);
    adicionar_plataforma(nivel, 1780, 550, 600, 50, false);
    adicionar_plataforma(nivel, 2500, 550, 300, 50, false);
    adicionar_plataforma(nivel, 2900, 550, 500, 50, false);
    adicionar_plataforma(nivel, 3500, 550, 400, 50, false);
    adicionar_plataforma(nivel, 4000, 550, 600, 50, false);
    adicionar_plataforma(nivel, 4700, 550, 400, 50, false);
    adicionar_plataforma(nivel, 5200, 550, 500, 50, false);
    adicionar_plataforma(nivel, 5800, 550, 600, 50, false);

    // plataformas flutuantes 
    adicionar_plataforma(nivel, 300,  480, 120, 20, false);
    adicionar_plataforma(nivel, 500,  460, 100, 20, false);
    adicionar_plataforma(nivel, 900,  475, 150, 20, false);
    adicionar_plataforma(nivel, 1400, 465, 130, 20, false);
    adicionar_plataforma(nivel, 1900, 455, 100, 20, false);
    adicionar_plataforma(nivel, 2200, 485, 120, 20, false);


    // plataforma MAIS ALTA, nao da pra pular nela, apenas usando a escada 
    // a recompensa e a pena de double jump
    adicionar_plataforma(nivel, 2600, 300, 120, 20, false);
    adicionar_plataforma(nivel, 3100, 475, 100, 20, false);
    adicionar_plataforma(nivel, 3600, 455, 120, 20, false);
    adicionar_plataforma(nivel, 4200, 465, 150, 20, false);
    adicionar_plataforma(nivel, 4800, 480, 100, 20, false);
    adicionar_plataforma(nivel, 5400, 455, 130, 20, false);


    // escadaa para escalar com o gatinho 
    adicionar_plataforma(nivel, 480,  460, 50, 90, true);
    adicionar_plataforma(nivel, 3080, 475, 50, 75, true);


    // escada para a prateleira com a pena de double jump 
    adicionar_plataforma(nivel, 2600, 300, 50, 250, true);


    // carrega o fundo
    nivel->fundo = al_load_bitmap(ASSET_FUNDO);
}


// Desenha o nivel (com parallax) e depois as plataformas
void nivel_desenhar(const Nivel *nivel, float camera_x) {
    // fundo de parallax (fundo move 0.3x na velocidade da camera)
    // *
    if (nivel->fundo) {
        int largura_fundo = al_get_bitmap_width(nivel->fundo);
        int altura_fundo = al_get_bitmap_height(nivel->fundo);

        int y = ALTURA_JOGO - altura_fundo;
        float x_parallax = camera_x * 0.3f;
        int deslocamento = (int)x_parallax % largura_fundo;
        al_draw_bitmap(nivel->fundo, -deslocamento, y, 0);          // primeira copia
        al_draw_bitmap(nivel->fundo, -deslocamento + largura_fundo, y, 0);   // segunda copia
    }

    // plataformas
    for (int i = 0; i < nivel->num_plataformas; i++) {
        const Plataforma *p = &nivel->plataformas[i];
        float dx = p->x - camera_x;  
        float dy = p->y;

        // pula qualquer parte fora da tela
        if (dx + p->largura < 0 || dx > LARGURA_TELA) continue;

        if (p->escalavel) {
            // escada: um poste com horizontais desenhadas
            al_draw_filled_rectangle(dx, dy, dx + p->largura, dy + p->altura,
                                     al_map_rgb(160, 82, 45));
            for (float ry = dy + 15; ry < dy + p->altura; ry += 20) {
                al_draw_line(dx + 2, ry, dx + p->largura - 2, ry,
                             al_map_rgb(120, 60, 30), 2);
            }
        } else {
            // plataforma: retangulo com outline
            al_draw_filled_rectangle(dx, dy, dx + p->largura, dy + p->altura,
                                     al_map_rgb(139, 90, 43));
            al_draw_rectangle(dx, dy, dx + p->largura, dy + p->altura,
                              al_map_rgb(100, 65, 30), 1);
        }
    }
}

//libera o bitmap do fundo
void nivel_destruir(Nivel *nivel) {
    if (nivel->fundo) {
        al_destroy_bitmap(nivel->fundo);
        nivel->fundo = NULL;
    }
}


// camera atualiza para que o gato fique sempre 35% a esquerda. nao deixa mostrar alem da borda esquerda ou direita
void camera_atualizar(Jogo *jogo, float x_jogador) {
    float alvo = x_jogador - LARGURA_TELA * 0.35f;
    jogo->camera_x = alvo;
    if (jogo->camera_x < 0) jogo->camera_x = 0;
    if (jogo->camera_x > LARGURA_NIVEL - LARGURA_TELA) {
        jogo->camera_x = LARGURA_NIVEL - LARGURA_TELA;
    }
}
