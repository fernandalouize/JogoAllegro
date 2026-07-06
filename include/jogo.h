#ifndef JOGO_H_  
#define JOGO_H_ 

/*
jogo.h : base, todos os outros modulos dependem desse

1 - tem os headers do allegro (todos os que vou usar)
2 - todas as constantes globais
3 - duas structs: EstadoJogo e Jogo

todas as outras headers usam #include "jogo.h" 
*/


// includes do allegro
#include <allegro5/allegro5.h>            
#include <allegro5/allegro_image.h>       // carregar os pngs
#include <allegro5/allegro_font.h>        // a font bitmap embutida 
#include <allegro5/allegro_ttf.h>         // ttf fontes 
#include <allegro5/allegro_primitives.h>  // desenha retangulos e linhas 
#include <allegro5/allegro_audio.h>       // som 
#include <allegro5/allegro_acodec.h>      // para usar .ogg 

//bibliotecas do C 
#include <stdbool.h>   // para usar o bool 
#include <stdio.h>
#include <stdlib.h>
#include <math.h>      // minha porta que gira

/* IMPORTANTE: eu acabei mudando a altura do jogo no meio do desenvolvimento,
por isso o mapa eh construido como se a tela tivesse 600px de altura mas minha tela tem so 360px 

eu optei por nao mover os objetos para cima, mas sim desenhar a gameplay DESLOCAMENTO_Y_CAMERA para cima
assim a janela mostra so os 360px de baixo da tela do mundo de 600px
*/

// tamanho real da janela
#define LARGURA_TELA 800
#define ALTURA_TELA 360
// coordenada mais alta que tem os objetos 
#define ALTURA_JOGO   600
// shift da camera para remover o ceu 
#define DESLOCAMENTO_Y_CAMERA (ALTURA_JOGO - ALTURA_TELA)   // = 240 

#define FPS 60.0             // 60 FPS
#define GRAVIDADE 0.6f         // pull padrao 
#define LARGURA_NIVEL 6400     // o level tem o equivalente a 8 telas
#define ALTURA_NIVEL ALTURA_JOGO


typedef enum {
    ESTADO_MENU,      // tela inicial 
    ESTADO_JOGANDO,   // o jogo de plataforma
    ESTADO_FIM_DE_JOGO   // tela do game-over ou do voce venceu 
} EstadoJogo;


/* 
entrada eh para cuidar do teclado

tem DOIS arrays: teclas[k] diz se key esta sendo SEGURADO agora (para andar por exemplo); 
tecla_pressionada[k] diz se a key foi clicado uma vez (um clique ou item de menu por exemplo);

o main.c coloca tecla_pressionada[k] = true quando clica, e limpa o array inteiro toda frame
(evita double click)
*/


typedef struct {
    bool teclas[ALLEGRO_KEY_MAX];         // persiste em mais frames
    bool tecla_pressionada[ALLEGRO_KEY_MAX];  // press unico, 1 frame
} Entrada;


// caracteristicas globais do jogo 
typedef struct {
    EstadoJogo estado;       // screen atual
    bool executando;          // main loop ativado ou nao
    bool pausado;           // se esta pausado
    bool venceu;              // jogador ganhou?
    Entrada entrada;           // key pressionada
    float camera_x;        // quanto a camera ja foi para a direita
    int volume;          // (mudei) agora de 0 a 100
    int sel_fimDeJogo; // row selecionada na tela de game over (0/1/2)
} Jogo;

// limpa as "just pressed" teclas, chamado a cada frame
void entrada_resetar_press(Entrada *entrada);

#endif
