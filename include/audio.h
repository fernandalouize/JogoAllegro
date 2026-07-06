#ifndef AUDIO_H
#define AUDIO_H

/* 
Cuida da musica de fundo de uma maneira segura (caso nao exista audio por algum motivo, as funcoes
simplesmente nao fazem nada ao inves de quebrar o jogo)
*/

#include "jogo.h"

typedef struct {
    ALLEGRO_AUDIO_STREAM *musica_menu;   // null se o arquivo nao carregar
    ALLEGRO_AUDIO_STREAM *musica_jogo;   // null se o arquivo nao carregar
    bool audio_disponivel;               // falso quando o sistmea de audio falhar
} GerenciadorAudio;

void audio_inicia(GerenciadorAudio *am);            // comeca o audio + carrega as duas tracks
void audio_toca_musicaMenu(GerenciadorAudio *am); // muda pra musica de menu
void audio_toca_musicaJogo(GerenciadorAudio *am); // muda pra musica de jogo
void audio_paraTudo(GerenciadorAudio *am);
void audio_define_volume(GerenciadorAudio *am, int volume);  // mudei p um int de 0 a 100
void audio_destroi(GerenciadorAudio *am);

#endif
