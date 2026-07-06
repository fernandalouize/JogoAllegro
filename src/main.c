#include "jogo.h"
#include "assets.h"
#include "player.h"
#include "level.h"
#include "perigos.h"
#include "items.h"
#include "menu.h"
#include "audio.h"
#include "hud.h"

// colisao aabb 
static bool aabb_colisao(float ax, float ay, int a_largura, int a_altura, float bx, float by, int b_largura, int b_altura) {
    return (ax < bx + b_largura) && (ax + a_largura > bx) && (ay < by + b_altura) && (ay + a_altura > by);
}


static void jogo_reinicia(Jogo *jogo, Jogador *jogador, Nivel *nivel, GerenciadorPerigos *hm, GerenciadorItens *im) {
    jogo->camera_x = 0;
    jogo->pausado = false;
    jogo->venceu = false;

    jogador_destruir(jogador);
    jogador_inicializar(jogador, 50, 480); 

    nivel_destruir(nivel);
    nivel_inicializar(nivel);

    perigos_destruir(hm);
    perigos_inicializar(hm);

    itens_destroi(im);
    itens_inicia(im);
}

void entrada_resetar_press(Entrada *entrada) {
    for (int i = 0; i < ALLEGRO_KEY_MAX; i++)
        entrada->tecla_pressionada[i] = false;
}

int main(void) {
    // checa se inicializou o jogo
    if (!al_init()) {
        fprintf(stderr, "Erro: falha ao inicializar Allegro\n");
        return 1;
    }

    // checa se inicializou o teclado 
    if (!al_install_keyboard()) {
        fprintf(stderr, "Erro: falha ao instalar teclado\n");
        return 1;
    }

    // checa se inicializou o addon de imagem
    if (!al_init_image_addon()) {
        fprintf(stderr, "Erro: falha ao inicializar addon de imagem\n");
        return 1;
    }
    
    // checa fonte
    if (!al_init_font_addon()) {
        fprintf(stderr, "Erro: falha ao inicializar addon de fonte\n");
        return 1;
    }

    // checa ttf 
    if (!al_init_ttf_addon()) {
        fprintf(stderr, "Aviso: falha ao inicializar addon TTF\n");
    }

    // checa se incialiou o ultimo
    if (!al_init_primitives_addon()) {
        fprintf(stderr, "Erro: falha ao inicializar addon de primitivas\n");
        return 1;
    }

    // cria display e checa se foi criado
    ALLEGRO_DISPLAY *display = al_create_display(LARGURA_TELA, ALTURA_TELA);
    if (!display) {
        fprintf(stderr, "Erro: falha ao criar display %dx%d \n", LARGURA_TELA, ALTURA_TELA);
        return 1;
    }

    al_set_window_title(display, "Aventuras do Frederico");

    // 60 FPS 
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / FPS);

    if (!timer) {
        fprintf(stderr, "Erro: falha ao criar timer\n");
        al_destroy_display(display);
        return 1;
    }

    // Cria a fila de eventos 
    ALLEGRO_EVENT_QUEUE *fila = al_create_event_queue();
    if (!fila) {
        fprintf(stderr, "Erro: falha ao criar fila de eventos\n");
        al_destroy_timer(timer);
        al_destroy_display(display);
        return 1;
    }
    al_register_event_source(fila, al_get_display_event_source(display));
    al_register_event_source(fila, al_get_timer_event_source(timer));
    al_register_event_source(fila, al_get_keyboard_event_source());


    assets_inicializar();

    Jogo jogo = {0};
    jogo.estado = ESTADO_MENU;
    jogo.executando = true;
    jogo.volume = 70;

    Jogador jogador = {0};
    Nivel nivel = {0};
    GerenciadorPerigos gerenciador_perigos = {0};
    GerenciadorItens gerenciador_itens = {0};
    Menu menu = {0};
    GerenciadorAudio gerenciador_audio = {0};

    menu_inicia(&menu);
    audio_inicia(&gerenciador_audio);
    audio_define_volume(&gerenciador_audio, jogo.volume);
    audio_toca_musicaMenu(&gerenciador_audio);

    jogador_inicializar(&jogador, 50, 480); // coloca jogador nessas coordenadas
    nivel_inicializar(&nivel);
    perigos_inicializar(&gerenciador_perigos);
    itens_inicia(&gerenciador_itens);

    bool redesenhar = true;
    al_start_timer(timer);
    EstadoJogo estado_anterior = ESTADO_MENU;
    int volume_anterior = jogo.volume;

    while (jogo.executando) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, &evento);  

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            jogo.executando = false;
        } else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
            jogo.entrada.teclas[evento.keyboard.keycode] = true;
            jogo.entrada.tecla_pressionada[evento.keyboard.keycode] = true;
        } else if (evento.type == ALLEGRO_EVENT_KEY_UP) {
            jogo.entrada.teclas[evento.keyboard.keycode] = false;
        } else if (evento.type == ALLEGRO_EVENT_TIMER) {
            switch (jogo.estado) {
            case ESTADO_MENU:
                menu_atualiza(&menu, &jogo);
                if (jogo.estado == ESTADO_JOGANDO) {
                    jogo_reinicia(&jogo, &jogador, &nivel, &gerenciador_perigos, &gerenciador_itens);
                }
                break;

            case ESTADO_JOGANDO:
                if (jogo.entrada.tecla_pressionada[ALLEGRO_KEY_P] ||
                    jogo.entrada.tecla_pressionada[ALLEGRO_KEY_ESCAPE]) {
                    jogo.pausado = !jogo.pausado;
                }

                // pausa: quando o jogo está pausado, pula toda a lógica abaixo
                if (!jogo.pausado) {
                    jogador_atualizar(&jogador, &jogo.entrada, nivel.plataformas, nivel.num_plataformas);
                    perigos_atualizar(&gerenciador_perigos, jogador.x);
                    camera_atualizar(&jogo, jogador.x);

                    // interacoes do gatinho com as perigos
                    for (int i = 0; i < gerenciador_perigos.num_perigos; i++) {
                        Perigo *hz = &gerenciador_perigos.perigos[i];
                        if (!hz->ativo)
                            continue;
                        if (aabb_colisao(jogador.x, jogador.y, jogador.largura, jogador.altura, hz->x, hz->y, hz->largura, hz->altura)) {
                            jogador_levar_dano(&jogador); 
                        }
                    }

                    // interacoes do gatinho com os itens
                    for (int i = 0; i < gerenciador_itens.num_itens; i++) {
                        Item *it = &gerenciador_itens.itens[i];
                        
                        if (it->coletado)
                            continue;
                        if (aabb_colisao(jogador.x, jogador.y, jogador.largura, jogador.altura, it->x, it->y, it->largura, it->altura)) {
                            it->coletado = true;
                            if (it->tipo == ITEM_CURA) {
                                if (jogador.pv < jogador.pv_max)
                                    jogador.pv++;                  // cura 1 vida
                            } else if (it->tipo == ITEM_PULODUPLO) {
                                jogador.tem_pulo_duplo = true;    // double jump desbloqueado
                            }
                        }
                    }

                    // vitoria do gatinho
                    if (jogador.x + jogador.largura >= LARGURA_NIVEL - 10) {
                        jogo.venceu = true;
                        jogo.estado = ESTADO_FIM_DE_JOGO;
                    }
                    
                    // gatinho perdeu (ou caiu do mapa ou perdeu todas as vidas)
                    if (jogador.pv <= 0) {
                        jogo.venceu = false;
                        jogo.estado = ESTADO_FIM_DE_JOGO;
                    }
                }
                break;

            case ESTADO_FIM_DE_JOGO:
                fimDeJogo_atualizar(&jogo);
                // jogar novamente cria um novo jogo do zero
                if (jogo.estado == ESTADO_JOGANDO) {
                    jogo_reinicia(&jogo, &jogador, &nivel, &gerenciador_perigos, &gerenciador_itens);
                }
                break;
            }

            // toca a musica certa
            if (jogo.estado != estado_anterior) {
                if (jogo.estado == ESTADO_MENU)          audio_toca_musicaMenu(&gerenciador_audio);
                else if (jogo.estado == ESTADO_JOGANDO)  audio_toca_musicaJogo(&gerenciador_audio);
                else if (jogo.estado == ESTADO_FIM_DE_JOGO) {
                    audio_toca_musicaMenu(&gerenciador_audio);
                    jogo.sel_fimDeJogo = 0;   // começa no "jogar novamente"
                }
                estado_anterior = jogo.estado;
            }

            // mudanca de volume
            if (jogo.volume != volume_anterior) {
                audio_define_volume(&gerenciador_audio, jogo.volume);
                //printf("%d \n", jogo.volume);
                volume_anterior = jogo.volume;
            }
           
            
            // marca a cena como precisa ser redesenhada 
            entrada_resetar_press(&jogo.entrada);
            redesenhar = true;
        }

        // PARTE DO DRAW
        // so quando tem um redesenhar pendente E nao tem mais eventos na fila 
        if (redesenhar && al_is_event_queue_empty(fila)) {
            redesenhar = false;

            switch (jogo.estado) {
            case ESTADO_MENU:
                menu_desenha(&menu, &jogo);
                break;

            case ESTADO_JOGANDO: {
                // o mundo e construido numa tela de 600px mas a janela so tem 360 
                // vou alterar isso se tiver tempo 
                // um transform coloca todo sos desenhos para cima baseado no camera_y_offset,
                // entao a janela mostra so os 360pc de baixo 

                ALLEGRO_TRANSFORM tf_jogabilidade, tf_identidade;
                al_identity_transform(&tf_jogabilidade);
                al_translate_transform(&tf_jogabilidade, 0, -DESLOCAMENTO_Y_CAMERA);
                al_identity_transform(&tf_identidade);

                al_use_transform(&tf_jogabilidade);
                al_clear_to_color(al_map_rgb(100, 149, 237)); // azul padrao do fundo
                nivel_desenhar(&nivel, jogo.camera_x);
                itens_desenha(&gerenciador_itens, jogo.camera_x);
                perigos_desenhar(&gerenciador_perigos, jogo.camera_x);
                jogador_desenhar(&jogador, jogo.camera_x);

                al_use_transform(&tf_identidade);                // HUD sem shift nennhum
                hud_desenhaPv(&jogador);
                hud_desenha_indicador_puloDuplo(&jogador);
                if (jogo.pausado)
                    hud_desenhaPausa();
                break;
            }
            case ESTADO_FIM_DE_JOGO:
                fimDeJogo_desenhar(&jogo);
                break;
            }

            // display final
            al_flip_display();
        }
    }


    // Free em tudo que foi utilizado e alocado no jogo 
    jogador_destruir(&jogador);
    nivel_destruir(&nivel);
    perigos_destruir(&gerenciador_perigos);
    itens_destroi(&gerenciador_itens);
    audio_destroi(&gerenciador_audio);

    al_destroy_event_queue(fila);
    al_destroy_timer(timer);
    al_destroy_display(display);

    return 0;
}