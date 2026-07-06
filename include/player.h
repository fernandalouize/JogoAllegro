#ifndef PLAYER_H_ 
#define PLAYER_H_

/*
player.h - todas as funções e valores referentes ao gatinho
*/

#include "jogo.h"

#define LARGURA_JOGADOR 48                  // largura da hitbox
#define ALTURA_JOGADOR 32                  // altura da hitbox quando está de pé 
#define ALTURA_JOGADOR_AGACHADO 20           // altura da hitbox quando está agachado
#define VELOCIDADE_JOGADOR 4.0f            // velocidade 
#define VELOCIDADE_PULO_JOGADOR -12.0f       // intensidade do pulo
#define VELOCIDADE_ESCALADA_JOGADOR 3.0f      // velocidade na escalada
#define PV_MAX_JOGADOR 7              // pontos de vida
#define TEMPO_INVENCIBILIDADE_JOGADOR 90 // invencibilidade depois de ser atingido
#define TAXA_PISCAR_JOGADOR 6          // pisca para indicar invencibilidade


// Jogador é a struct do gatinho. as coordenadas são do topo esquerda no mundo de 600pixel
typedef struct {
   float x, y;            // posicao
   float vx, vy;          // velocidade
   int largura, altura;     // hitbox atual 

   int pv, pv_max;        // vidas atuais e vidas maximas

   bool no_solo;        // esta na plataforma? (pode ou nao pular)
   bool esta_escalando;      // esta subindo uma escada
   bool esta_agachado;     // agachado 
   bool esta_saltando;       // no ar 

   // double jump
   bool tem_pulo_duplo;
   bool usou_pulo_duplo; 

   int temporizador_invencibilidade;

   // animacao de andar
   int quadro_anim;        // frame 1 ou 2
   int contador_anim;
   bool virado_direita;     // qual direcao 

   // sprites 
   ALLEGRO_BITMAP *bmp_parado;
   ALLEGRO_BITMAP *bmp_andar[2]; // andar alterna entre 2 frames
   ALLEGRO_BITMAP *bmp_pulo;
   ALLEGRO_BITMAP *bmp_agachado;
   ALLEGRO_BITMAP *bmp_escalada;
} Jogador;

//novo gato e carrega os sprites
void jogador_inicializar(Jogador *p, float x_inicial, float y_inicial);

// informa que a struct plataforma existe, mas ela esta em level,h 
// parece ser suficiente ja que so preciso do ponteiro 
struct Plataforma;

// atualiza o gato em um frame
void jogador_atualizar(Jogador *p, const Entrada *entrada, struct Plataforma *plataformas, int num_plataformas);

// desenha o sprite correto na posicao certa da camera
void jogador_desenhar(const Jogador *p, float camera_x);

// leva dano e perde 1 ponto + começa timer de invencibilidade
void jogador_levar_dano(Jogador *p);

// libera os bitmaps de sprite
void jogador_destruir(Jogador *p);

#endif
