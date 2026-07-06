#include "menu.h"
#include "assets.h"


void menu_inicia(Menu *menu) {
    menu->selecionado = 0;   // comeca com "iniciar jogo" selecionado
}


// cuida de uma frame do menu 
void menu_atualiza(Menu *menu, Jogo *jogo) {
    // selecao do menu
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_UP]) {
        menu->selecionado--;
        if (menu->selecionado < 0)
            menu->selecionado = 2;
    }
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_DOWN]) {
        menu->selecionado++;
        if (menu->selecionado > 2)
            menu->selecionado = 0;
    }

    // ativa apenas quando a selecao de volume esta selecionada
    if (menu->selecionado == 2) {
        if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_LEFT]) {
            jogo->volume -= 10;
            if (jogo->volume < 0)
                jogo->volume = 0;
        }
        if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_RIGHT]) {
            jogo->volume += 10;
            if (jogo->volume > 100)
                jogo->volume = 100;
        }
    }

    // Enter ativa a opcao selecionada (volume noa faz nada)
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_ENTER]) {
        if (menu->selecionado == 0) {
            jogo->estado = ESTADO_JOGANDO;   // main.c reseta o nivel
        } else if (menu->selecionado == 1) {
            jogo->executando = false;         // fecha o programa
        }
    }
}


void menu_desenha(const Menu *menu, const Jogo *jogo) {
    ALLEGRO_FONT *font = recursos_fonte_embutida();
    
    // sem fonte noa tem como fazer
    if (!font)
        return;  

    al_clear_to_color(al_map_rgb(20, 20, 30));

    al_draw_text(font, al_map_rgb(255, 165, 0), LARGURA_TELA / 2, 60, ALLEGRO_ALIGN_CENTRE, "=== AVENTURAS DO FRED ===");
    al_draw_text(font, al_map_rgb(225, 225, 225), LARGURA_TELA / 2, 80, ALLEGRO_ALIGN_CENTRE, "Jogo para disciplina de prog2");

    ALLEGRO_COLOR sel_cor = al_map_rgb(255, 255, 0);   // selecionado
    ALLEGRO_COLOR nor_cor = al_map_rgb(225, 225, 225); // normal

    al_draw_text(font, menu->selecionado == 0 ? sel_cor : nor_cor, LARGURA_TELA / 2, 140, ALLEGRO_ALIGN_CENTRE, "> Iniciar Jogo <");
    al_draw_text(font, menu->selecionado == 1 ? sel_cor : nor_cor, LARGURA_TELA / 2, 165, ALLEGRO_ALIGN_CENTRE, "> Sair <");

    // label de volume + uma barrinha 
    al_draw_text(font, menu->selecionado == 2 ? sel_cor : nor_cor, LARGURA_TELA / 2, 220, ALLEGRO_ALIGN_CENTRE, "Volume:");

    // barra de volume
    float barra_x = LARGURA_TELA / 2 - 60;
    float barra_y = 238;
    al_draw_rectangle(barra_x, barra_y, barra_x + 120, barra_y + 12, al_map_rgb(150, 150, 150), 1); // outline
    al_draw_filled_rectangle(barra_x, barra_y, barra_x + 120 * (jogo->volume / 100.0f), barra_y + 12, al_map_rgb(255, 165, 0)); // fill

    char volume_texto[16];
    //printf("%d \n", jogo -> volume);
    snprintf(volume_texto, sizeof(volume_texto), "%d%%", jogo->volume);
    al_draw_text(font, al_map_rgb(225, 225, 225), LARGURA_TELA / 2, 255, ALLEGRO_ALIGN_CENTRE, volume_texto);

    al_draw_text(font, al_map_rgb(225, 225, 225), LARGURA_TELA / 2, 330, ALLEGRO_ALIGN_CENTRE, "Setas: navegar | Enter: selecionar");
}


// game-over tela (0 - jogar novamente; 1 - voltar ao menu; 2 - sair)
// aqui esc eh um sair rapido
void fimDeJogo_atualizar(Jogo *jogo) {
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_UP]) {
        jogo->sel_fimDeJogo--;
        if (jogo->sel_fimDeJogo < 0)
            jogo->sel_fimDeJogo = 2;
    }
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_DOWN]) {
        jogo->sel_fimDeJogo++;
        if (jogo->sel_fimDeJogo > 2)
            jogo->sel_fimDeJogo = 0;
    }

    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_ENTER]) {
        if (jogo->sel_fimDeJogo == 0)
            jogo->estado = ESTADO_JOGANDO; // jogar novamente
        else if (jogo->sel_fimDeJogo == 1)
            jogo->estado = ESTADO_MENU;
        else if (jogo->sel_fimDeJogo == 2)
            jogo->executando = false;
    }
    if (jogo->entrada.tecla_pressionada[ALLEGRO_KEY_ESCAPE]) {
        jogo->executando = false;
    }
}


// mensgem de resultado, creditos e as 3 opcoes 
// usando a fonte do allegro, entao ç, ã e ç nao vao carregar
void fimDeJogo_desenhar(const Jogo *jogo) {
    ALLEGRO_FONT *font = recursos_fonte_embutida();
    if (!font)
        return;

    ALLEGRO_BITMAP *foto_gato1;
    ALLEGRO_BITMAP *foto_gato2;

    foto_gato1 = carregar_sprite(ASSET_FOTO1);
    foto_gato2 = carregar_sprite(ASSET_FOTO2);

    al_clear_to_color(al_map_rgb(20, 20, 30));

    // resultado
    if (jogo->venceu) {
        al_draw_text(font, al_map_rgb(0, 255, 0), LARGURA_TELA / 2, 30, ALLEGRO_ALIGN_CENTRE, "=== VOCE VENCEU! ===");
        al_draw_text(font, al_map_rgb(215,215,215), LARGURA_TELA / 2, 55, ALLEGRO_ALIGN_CENTRE, "O gatinho chegou ao fim!");
    } else {
        al_draw_text(font, al_map_rgb(255, 0, 0), LARGURA_TELA / 2, 30, ALLEGRO_ALIGN_CENTRE, "=== GAME OVER ===");
        al_draw_text(font, al_map_rgb(215,215,215), LARGURA_TELA / 2, 55, ALLEGRO_ALIGN_CENTRE, "O gatinho perdeu todas as vidas!");
    }

    // creditos finais
    al_draw_text(font, al_map_rgb(255, 165, 0), LARGURA_TELA / 2, 95, ALLEGRO_ALIGN_CENTRE, "Obrigada por jogar!");
    al_draw_text(font, al_map_rgb(225, 225, 225), LARGURA_TELA / 2, 122, ALLEGRO_ALIGN_CENTRE, "Jogo feito por Fernanda Louize Manhaes Teles Domingues  GRR20253371");
    al_draw_text(font, al_map_rgb(225, 225, 225), LARGURA_TELA / 2, 140, ALLEGRO_ALIGN_CENTRE, "para a disciplina de Programacao 2");

    //carrega as foto do gato
    if (foto_gato1 || foto_gato2) {
        // eles tem as mesmas medidas entao tudo bem
        int bw = al_get_bitmap_width(foto_gato1);
        int bh = al_get_bitmap_height(foto_gato1);;

        al_draw_scaled_bitmap(foto_gato1, 0, 0, bw, bh, 10, ALTURA_TELA - 210, bw/5, bh/5, 0);
        al_draw_scaled_bitmap(foto_gato2, 0, 0, bw, bh, LARGURA_TELA - (bw/5) - 10, ALTURA_TELA - 210, bw/5, bh/5, 0);
    }

    // opcoes
    // selecionada eh amarelo
    ALLEGRO_COLOR sel_cor = al_map_rgb(255, 255, 0);
    ALLEGRO_COLOR nor_cor = al_map_rgb(225, 225, 225);

    al_draw_text(font, jogo->sel_fimDeJogo == 0 ? sel_cor : nor_cor, LARGURA_TELA / 2, 195, ALLEGRO_ALIGN_CENTRE, "> Jogar Novamente <");
    al_draw_text(font, jogo->sel_fimDeJogo == 1 ? sel_cor : nor_cor, LARGURA_TELA / 2, 220, ALLEGRO_ALIGN_CENTRE, "> Voltar ao Menu <");
    al_draw_text(font, jogo->sel_fimDeJogo == 2 ? sel_cor : nor_cor, LARGURA_TELA / 2, 245, ALLEGRO_ALIGN_CENTRE, "> Sair <");

    al_draw_text(font, al_map_rgb(120, 120, 120), LARGURA_TELA / 2, 320, ALLEGRO_ALIGN_CENTRE, "Setas: navegar | Enter: selecionar");
}
