#include "perigos.h"
#include "assets.h"

/*
esse arquivo so posiciona e anima as perigos,
o teste de colisao e feito com aabb no main.c 
*/

// adiciona um perigo e carrega seu sprite. 
// os campos do struct significam coisas diferentes dependendo do tipo de perigo
static void adicionar_perigo(GerenciadorPerigos *hm, TipoPerigo tipo, float x, float y, int l, int a, float patrulha_min, float patrulha_max) {
    if (hm->num_perigos >= PERIGOS_MAX)
        return;
    
    Perigo *hz = &hm->perigos[hm->num_perigos++];
    hz->tipo = tipo;
    hz->x = x;
    hz->y = y;
    hz->largura = l;
    hz->altura = a;
    hz->ativo = true;
    hz->patrulha_min = patrulha_min;
    hz->patrulha_max = patrulha_max;
    hz->vx = 0;
    hz->vy = 0;
    hz->acionado = false;
    hz->bitmap = NULL;

    switch (tipo) {
    case PERIGO_ASPIRADOR:
        hz->vx = 1.5f;  // comeca a dirigir para a direita
        hz->bitmap = carregar_sprite(ASSET_ASPIRADOR);
        break;
    case PERIGO_LIVRO:
        hz->bitmap = carregar_sprite(ASSET_LIVRO);
        break;
    case PERIGO_ARMADILHA:
        hz->bitmap = carregar_sprite(ASSET_ARMADILHA);
        break;
    case PERIGO_CACTO:
        hz->bitmap = carregar_sprite(ASSET_CACTO);
        break;
    case PERIGO_PORTA:
        hz->vx = 0.5f;  // mais lento que o aspirador
        hz->bitmap = carregar_sprite(ASSET_PORTA);
        break;
    case PERIGO_CAFE:
        hz->bitmap = carregar_sprite(ASSET_CAFE);
        break;
    }
}

// coloca todas as perigos no nivel
// as posicoes estao em coordenadas do mundo (chao em y = 550)

void perigos_inicializar(GerenciadorPerigos *hm) {
    hm->num_perigos = 0;

    // roombas: patrulha_min e patrulha_max sao o x onde elas giram
    adicionar_perigo(hm, PERIGO_ASPIRADOR, 800,  530, 40, 20, 700,  1100);
    adicionar_perigo(hm, PERIGO_ASPIRADOR, 3600, 530, 40, 20, 3500, 3850);

    // livros caindo
    adicionar_perigo(hm, PERIGO_LIVRO, 1500, 300, 24, 32, 0, 0);
    adicionar_perigo(hm, PERIGO_LIVRO, 4300, 300, 24, 32, 0, 0);

    // armadilhas de rato
    adicionar_perigo(hm, PERIGO_ARMADILHA, 1000, 538, 28, 12, 0, 0);
    adicionar_perigo(hm, PERIGO_ARMADILHA, 2700, 538, 28, 12, 0, 0);
    adicionar_perigo(hm, PERIGO_ARMADILHA, 5000, 538, 28, 12, 0, 0);

    // cactos 
    adicionar_perigo(hm, PERIGO_CACTO, 920,  435, 24, 40, 0, 0);
    adicionar_perigo(hm, PERIGO_CACTO, 3620, 415, 24, 40, 0, 0);

    // portas
    adicionar_perigo(hm, PERIGO_PORTA, 2000, 494, 12, 56, 2000, 2200);
    adicionar_perigo(hm, PERIGO_PORTA, 4500, 494, 12, 56, 4300, 4600);

    // poacs de cafe 
    adicionar_perigo(hm, PERIGO_CAFE, 1850, 542, 48, 8, 0, 0);
    adicionar_perigo(hm, PERIGO_CAFE, 3300, 542, 48, 8, 0, 0);
    adicionar_perigo(hm, PERIGO_CAFE, 5500, 542, 48, 8, 0, 0);
}


// Movimento e animacao das perigos que se movem, roda 1x por frame 
// usa o x_jogador de parametro para a armadilha do livro caindo
void perigos_atualizar(GerenciadorPerigos *hm, float x_jogador) {
    for (int i = 0; i < hm->num_perigos; i++) {
        Perigo *hz = &hm->perigos[i];
        if (!hz->ativo) continue;

        switch (hz->tipo) {
        case PERIGO_ASPIRADOR:
            // dirige
            hz->x += hz->vx;
            if (hz->x <= hz->patrulha_min || hz->x + hz->largura >= hz->patrulha_max) {
                hz->vx = -hz->vx;
            }
            break;

        case PERIGO_LIVRO:
            if (!hz->acionado) {
                // espera o gatinho estar a 120px de distancia horizontalmente
                // fabsf() e o valor absoluto, entao funciona dos dois lados
                if (fabsf(x_jogador - hz->x) < 120) {
                    hz->acionado = true;
                }
            } else {
                // gravidade acelera, desativa quando passa do fundo do mundo  
                // nao usa o screen_h (encurtado), senao o livro sumiria no meio
                hz->vy += GRAVIDADE;
                hz->y += hz->vy;
                if (hz->y > ALTURA_JOGO + 50) {
                    hz->ativo = false;
                }
            }
            break;

        // igual do aspirador
        case PERIGO_PORTA:
            hz->x += hz->vx;
            if (hz->x <= hz->patrulha_min || hz->x + hz->largura >= hz->patrulha_max) {
                hz->vx = -hz->vx;
            }
        break;
        

        default:
            // os imoveis (armadilha de rato, poca de cafe e cacto)
            break;
        }
    }
}


// desenha todas as perigos ativas na posicao delas MENOS a posicao da camera
// tudo é escalado para o tamanho da hitbox do perigo (todos os desenhos tem 5x o tamanho em pixel)
void perigos_desenhar(const GerenciadorPerigos *hm, float camera_x) {
    for (int i = 0; i < hm->num_perigos; i++) {
        const Perigo *hz = &hm->perigos[i];
        if (!hz->ativo) continue;

        float dx = hz->x - camera_x;
        if (dx + hz->largura < -50 || dx > LARGURA_TELA + 50) continue;  //offscreen

        if (hz->bitmap) {
            int bw = al_get_bitmap_width(hz->bitmap);
            int bh = al_get_bitmap_height(hz->bitmap);
            al_draw_scaled_bitmap(hz->bitmap, 0, 0, bw, bh,
                                  dx, hz->y, hz->largura, hz->altura, 0);
        }
    }
}

// libera o bitmap de todos os perigos
void perigos_destruir(GerenciadorPerigos *hm) {
    for (int i = 0; i < hm->num_perigos; i++) {
        if (hm->perigos[i].bitmap) {
            al_destroy_bitmap(hm->perigos[i].bitmap);
            hm->perigos[i].bitmap = NULL;
        }
    }
}
