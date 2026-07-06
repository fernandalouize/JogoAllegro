#include "audio.h"
#include "assets.h"

// todos os ponteiros sao checados antes do uso, assim o jogo ainda roda sem os arquivos de musica


// inicia o sistema de audio e tenta carregar as duas tracks; 
// se falhar, printa um warning e retorna mais cedo
void audio_inicia(GerenciadorAudio *am) {
    am->musica_menu = NULL;
    am->musica_jogo = NULL;
    am->audio_disponivel = false;

    // inicializa o audio do allegro 
    if (!al_install_audio()) {
        fprintf(stderr, "Aviso: falha ao inicializar audio\n");
        return;
    }
    // inicializa os tipos de audio (vou usar ogg acho)
    if (!al_init_acodec_addon()) {
        fprintf(stderr, "Aviso: falha ao inicializar addon de codec de audio\n");
        return;
    }

    // reserva 4 por via das duvidas
    if (!al_reserve_samples(4)) {
        fprintf(stderr, "Aviso: falha ao reservar samples de audio\n");
        return;
    }

    am->audio_disponivel = true;

    // tenta carregar a musica do menu  (load retorna NULL se nao tiver arquivo)
    am->musica_menu = al_load_audio_stream(ASSET_MUSICA_MENU, 4, 2048);

    // se carregou (tem a musica) configura ela 
    if (am->musica_menu) {
        // coloca em loop 
        al_set_audio_stream_playmode(am->musica_menu, ALLEGRO_PLAYMODE_LOOP);
        al_attach_audio_stream_to_mixer(am->musica_menu, al_get_default_mixer());

        // comeca pausado 
        al_set_audio_stream_playing(am->musica_menu, false);
    }
    // mesma coisa do musica_menu para o musica_jogo 
    am->musica_jogo = al_load_audio_stream(ASSET_MUSICA_JOGO, 4, 2048);
    if (am->musica_jogo) {
        al_set_audio_stream_playmode(am->musica_jogo, ALLEGRO_PLAYMODE_LOOP);
        al_attach_audio_stream_to_mixer(am->musica_jogo, al_get_default_mixer());
        al_set_audio_stream_playing(am->musica_jogo, false);
    }
}

/// muda para musica de menu 
void audio_toca_musicaMenu(GerenciadorAudio *am) {
    if (am->musica_jogo)
        al_set_audio_stream_playing(am->musica_jogo, false);
    if (am->musica_menu)
        al_set_audio_stream_playing(am->musica_menu, true);
}

//muda para musica da gameplay
void audio_toca_musicaJogo(GerenciadorAudio *am) {
    if (am->musica_menu)
        al_set_audio_stream_playing(am->musica_menu, false);
    if (am->musica_jogo)
        al_set_audio_stream_playing(am->musica_jogo, true);
}

// para TODAS as musicas
void audio_paraTudo(GerenciadorAudio *am) {
    if (am->musica_menu)
        al_set_audio_stream_playing(am->musica_menu, false);
    if (am->musica_jogo)
        al_set_audio_stream_playing(am->musica_jogo, false);
}

// muda o volume das tracks
void audio_define_volume(GerenciadorAudio *am, int volume) {
    // convertendo pra float. estava dando erro antes
    float volume_float = volume / 100.0f;

    if (am->musica_menu)
        al_set_audio_stream_gain(am->musica_menu, volume_float);
    if (am->musica_jogo)
        al_set_audio_stream_gain(am->musica_jogo, volume_float);
}

// se o sistema de audio inicializou, desliga tudo 
void audio_destroi(GerenciadorAudio *am) {

    if (am->musica_menu) {
        al_destroy_audio_stream(am->musica_menu);
        am->musica_menu = NULL;
    }

    if (am->musica_jogo) {
        al_destroy_audio_stream(am->musica_jogo);
        am->musica_jogo = NULL;
    }
    
    if (am->audio_disponivel) {
        al_uninstall_audio();
    }
}
