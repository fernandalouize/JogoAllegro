#include "player.h"
#include "assets.h"
#include "level.h"   // aqui a definicao inteira da struct plataforma


// coloca o gatinho no estado inicial e carrega a arte. chamado todo inicio de jogo
void jogador_inicializar(Jogador *p, float x_inicial, float y_inicial) {
    p->x = x_inicial;
    p->y = y_inicial;
    p->vx = 0;
    p->vy = 0;
    p->largura = LARGURA_JOGADOR;
    p->altura = ALTURA_JOGADOR;
    p->pv = PV_MAX_JOGADOR;
    p->pv_max = PV_MAX_JOGADOR;
    p->no_solo = false;
    p->esta_escalando = false;
    p->esta_agachado = false;
    p->esta_saltando = false;
    p->tem_pulo_duplo = false;
    p->usou_pulo_duplo = false;
    p->temporizador_invencibilidade = 0;
    p->quadro_anim = 0;
    p->contador_anim = 0;
    p->virado_direita = true;

    // carrega os sprites
    p->bmp_parado = carregar_sprite(ASSET_GATO_PARADO);
    p->bmp_andar[0] = carregar_sprite(ASSET_GATO_ANDAR1);
    p->bmp_andar[1] = carregar_sprite(ASSET_GATO_ANDAR2);
    p->bmp_pulo = carregar_sprite(ASSET_GATO_PULO);
    p->bmp_agachado = carregar_sprite(ASSET_GATO_AGACHAR);
    p->bmp_escalada = carregar_sprite(ASSET_GATO_ESCALAR);
}


// retorna a escada que o gatinho esta escalando, ou NULL 
// eh apenas um AABB overlap com o bloco da escada
static Plataforma *encontrar_escada(float px, float py, int largura, int altura,
                             Plataforma *plataformas, int num_plataformas) {
    for (int i = 0; i < num_plataformas; i++) {
        Plataforma *pl = &plataformas[i];
        if (!pl->escalavel) continue;
        bool overlap_x = px + largura > pl->x && px < pl->x + pl->largura;
        bool overlap_y = py + altura > pl->y && py < pl->y + pl->altura;
        if (overlap_x && overlap_y) return pl;
    }
    return NULL;
}


// checa se o gatinho aterrisou em um plataforma nesse frame
/* aqui, so verificar se o bottom da hitbox esta na plataforma nao foi o suficiente, pq as vezes ele se move bem rapido.
por isso, guarda onde os pes estavam no ultimo frame e agora, e se o topo da plataforma e um desses dois valores, trata como aterrisagem*/
static bool verificar_solo(float px, float py, int largura, int altura, float fundo_anterior, Plataforma *plataformas, int num_plataformas, float *y_solo) {
    float fundo_atual = py + altura;
    float melhor_y = 1e9f;  
    bool encontrado = false;

    for (int i = 0; i < num_plataformas; i++) {
        Plataforma *pl = &plataformas[i];
        if (pl->escalavel) continue;                  // escadas nao sao chao

        // horizontalmente acima da plataforma?
        if (px + largura > pl->x && px < pl->x + pl->largura) {
            // os pes atravessaram a borda de cima dessa plataforma?
            if (fundo_anterior <= pl->y && fundo_atual >= pl->y) {
                if (pl->y < melhor_y) {                 // mantem o mais alto
                    melhor_y = pl->y;
                    encontrado = true;
                }
            }
        }
    }

    if (encontrado)
        *y_solo = melhor_y;
    return encontrado;
}


void jogador_atualizar(Jogador *p, const Entrada *entrada, Plataforma *plataformas,
                   int num_plataformas) {

    // 1 - conta o timer de invencibilidade
    if (p->temporizador_invencibilidade > 0) {
        p->temporizador_invencibilidade--;
    }

    // 2 - Escalando: desativa gravidade, move para cima e para baixo 
    bool quer_subir   = entrada->teclas[ALLEGRO_KEY_UP];
    bool quer_descer = entrada->teclas[ALLEGRO_KEY_DOWN];
    bool quer_lado = entrada->teclas[ALLEGRO_KEY_LEFT] || entrada->teclas[ALLEGRO_KEY_RIGHT];
    Plataforma *escada = encontrar_escada(p->x, p->y, p->largura, p->altura,
                                   plataformas, num_plataformas);

    if (escada && (quer_subir || quer_descer) && !p->esta_agachado) {
        p->esta_escalando = true;
    }
    if (!escada || quer_lado) {
        p->esta_escalando = false;  // pisou fora da escada ou quer sair
    }

    if (p->esta_escalando) {       
        p->x = escada->x + escada->largura / 2.0f - p->largura / 2.0f;
        p->vx = 0;
        p->vy = 0;
        if (quer_subir)   p->vy = -VELOCIDADE_ESCALADA_JOGADOR;
        if (quer_descer) p->vy =  VELOCIDADE_ESCALADA_JOGADOR;
        p->y += p->vy;

        // nao deixa afundar para baixo da escada
        float fundo_escada = escada->y + escada->altura;
        if (p->y + p->altura > fundo_escada)
            p->y = fundo_escada - p->altura;

        p->esta_saltando = false;
        p->no_solo = false;
        return;   // pula os outros casos abaixo 
    }

    // 3 - andando: vx eh 0 se nao estiver segurando nenhuma tecla
    p->vx = 0;
    if (entrada->teclas[ALLEGRO_KEY_LEFT]) {
        p->vx = -VELOCIDADE_JOGADOR;
        p->virado_direita = false;
    }
    if (entrada->teclas[ALLEGRO_KEY_RIGHT]) {
        p->vx = VELOCIDADE_JOGADOR;
        p->virado_direita = true;
    }


    // 4 - agachando. OBS: isso diminui a hitbox de altura do gatinho 
    if (p->no_solo && entrada->teclas[ALLEGRO_KEY_DOWN]) {
        if (!p->esta_agachado) {                      // acabou de agachar
            p->y += (ALTURA_JOGADOR - ALTURA_JOGADOR_AGACHADO);
            p->esta_agachado = true;
            p->altura = ALTURA_JOGADOR_AGACHADO;
        }
    } else {
        if (p->esta_agachado) {                        // acabou de levantar
            p->y -= (ALTURA_JOGADOR - ALTURA_JOGADOR_AGACHADO);
            p->altura = ALTURA_JOGADOR;
            p->esta_agachado = false;
        }
    }


    // 5 - PULANDO - se estiver no chao, chao normal. se estiver no ar COM a pena, double-jump
    bool tecla_pulo = entrada->tecla_pressionada[ALLEGRO_KEY_UP] ||
                    entrada->tecla_pressionada[ALLEGRO_KEY_SPACE];
    if (tecla_pulo && !p->esta_agachado) {
        if (p->no_solo) {
            p->vy = VELOCIDADE_PULO_JOGADOR;
            p->no_solo = false;
            p->esta_saltando = true;
            p->usou_pulo_duplo = false;
        } else if (p->tem_pulo_duplo && !p->usou_pulo_duplo) {
            p->vy = VELOCIDADE_PULO_JOGADOR;
            p->usou_pulo_duplo = true;
        }
    }


    // 6 - Gravidade + movimento: quando estiver no ar e mover
    p->vy += GRAVIDADE;
    float fundo_anterior = p->y + p->altura;
    p->x += p->vx;
    p->y += p->vy;

    // 7 - Mantem o gato dentro do nivel horizontalmente
    if (p->x < 0) p->x = 0;
    if (p->x + p->largura > LARGURA_NIVEL) p->x = LARGURA_NIVEL - p->largura;


    // 8 - aterrissagem 
    p->no_solo = false;
    float y_solo;
    if (p->vy >= 0 && verificar_solo(p->x, p->y, p->largura, p->altura,
                                   fundo_anterior,
                                   plataformas, num_plataformas, &y_solo)) {
        p->y = y_solo - p->altura;
        p->vy = 0;
        p->no_solo = true;
        p->esta_saltando = false;
        p->usou_pulo_duplo = false;
    }

    // 9 - caiu do fundo do mundo - morre instantaneamente
    if (p->y > ALTURA_JOGO + 100) {
        p->pv = 0;
    }

    // 10 - animacao de andar
    if (p->vx != 0 && p->no_solo && !p->esta_agachado) {
        p->contador_anim++;
        if (p->contador_anim >= 8) {
            p->contador_anim = 0;
            p->quadro_anim = (p->quadro_anim + 1) % 2;  // 0,1,0,1,...
        }
    } else {
        p->contador_anim = 0;
        p->quadro_anim = 0;
    }
}


// tem uma lista de prioridade no if/else. escala tem mais prioridade doq pular, pular mais do que agachar, etc etc 
void jogador_desenhar(const Jogador *p, float camera_x) {
    // pisca de invencibilidade (blocos alternados de 6 frames). impar == pisca
    if (p->temporizador_invencibilidade > 0) {
        if ((p->temporizador_invencibilidade / TAXA_PISCAR_JOGADOR) % 2 == 1)
            return;
    }

    ALLEGRO_BITMAP *bmp = p->bmp_parado;          // pose padrao
    if (p->esta_escalando) {
        bmp = p->bmp_escalada;
    } else if (p->esta_saltando || !p->no_solo) { // pulando ou caindo
        bmp = p->bmp_pulo;
    } else if (p->esta_agachado) {
        bmp = p->bmp_agachado;
    } else if (p->vx != 0) {                     // movendo no chao 
        bmp = p->bmp_andar[p->quadro_anim];
    }

    // subtrai camera_x para que as coordenadas do mundo virem coordenadas em tela
    float x_desenho = p->x - camera_x;
    float y_desenho = p->y;
    if (!bmp) return;

    int bw = al_get_bitmap_width(bmp);
    int bh = al_get_bitmap_height(bmp);

    if (p->esta_escalando) {
        // sprite de escalada eh desenhado de lado
        // AJUSTE_X_ESCALADA muda a posicao do gatinho horizontalmente para alinhar com a escada
        const float AJUSTE_X_ESCALADA = -34.0f;
        float escala  = (float)p->largura / bw;          
        float origem_cx = bw / 2.0f, origem_cy = bh / 2.0f;
        float destino_cx = x_desenho + p->largura  / 2.0f + AJUSTE_X_ESCALADA;
        float destino_cy = y_desenho + p->altura / 2.0f;
        al_draw_tinted_scaled_rotated_bitmap(
            bmp, al_map_rgb(255, 255, 255),            
            origem_cx, origem_cy, destino_cx, destino_cy,
            escala, escala, -ALLEGRO_PI / 2.0f, 0);
    } else {
        // todas as outras poses transformam o desenho para hitbox, espelhado quando for a esquerda
        int opcoes = p->virado_direita ? 0 : ALLEGRO_FLIP_HORIZONTAL;
        al_draw_scaled_bitmap(bmp, 0, 0, bw, bh,
                              x_desenho, y_desenho, p->largura, p->altura, opcoes);
    }
}

// player leva dano e perde 1 pv (a menos q ainda esteja invencivel )
void jogador_levar_dano(Jogador *p) {
    if (p->temporizador_invencibilidade > 0) return;
    p->pv--;
    p->temporizador_invencibilidade = TEMPO_INVENCIBILIDADE_JOGADOR;
}

// destroi todos os bitmaps
void jogador_destruir(Jogador *p) {
    if (p->bmp_parado)    al_destroy_bitmap(p->bmp_parado);
    if (p->bmp_andar[0]) al_destroy_bitmap(p->bmp_andar[0]);
    if (p->bmp_andar[1]) al_destroy_bitmap(p->bmp_andar[1]);
    if (p->bmp_pulo)    al_destroy_bitmap(p->bmp_pulo);
    if (p->bmp_agachado)  al_destroy_bitmap(p->bmp_agachado);
    if (p->bmp_escalada)   al_destroy_bitmap(p->bmp_escalada);
}
