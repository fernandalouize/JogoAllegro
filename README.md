# Aventura do Fred

Jogo de plataforma 2D em **C** com a biblioteca **Allegro 5**, no qual o jogador controla o gatinho Frederico em uma fase cheia de perigos, itens colecionáveis e desafios de precisão.

Projeto feito como trabalho final da disciplina de Programação 2 (UFPR), organizado aqui como projeto de portfólio.

![C](https://img.shields.io/badge/language-C-blue.svg)
![Allegro5](https://img.shields.io/badge/library-Allegro%205-orange.svg)
![Status](https://img.shields.io/badge/status-concluído-brightgreen.svg)

## Sobre o jogo

O jogador guia Frederico por uma fase de plataformas, pulando entre blocos, desviando de perigos dinâmicos e coletando itens pelo caminho. O jogo conta com:

- Menu inicial
- Fase com câmera que acompanha o jogador
- HUD com vida, itens e demais informações em tempo real
- Trilha sonora e efeitos sonoros
- Telas de vitória e de game over

Se o jogador cair do mapa ou perder todas as 7 vidas, a fase reinicia.

## Funcionalidades

- Três perigos dinâmicos na fase, incluindo um tipo próprio criado para o jogo: uma "plataforma" em formato de livro que cai quando o jogador se aproxima
- Pausa a qualquer momento com `Esc`
- Item colecionável que aumenta a barra de vida
- Item colecionável que desbloqueia a habilidade de pulo duplo
- Sistema de câmera, física de movimento e colisões (AABB) implementados do zero

## Como jogar

| Ação | Tecla |
|---|---|
| Mover | Setas / A, D |
| Pular | Espaço |
| Pausar | Esc |

## Tecnologias

- **Linguagem:** C
- **Biblioteca gráfica/áudio:** [Allegro 5](https://liballeg.org/)
- **Build:** Makefile

## Estrutura do projeto

```
├── assets/         # Sprites, sons e demais recursos do jogo
├── include/        # Headers do projeto
├── src/
│   ├── main.c      # Laço principal do jogo, entrada do teclado e colisões
│   ├── player.c    # Movimento e física do personagem
│   ├── level.c     # Carregamento e desenho da fase
│   ├── perigos.c   # Perigos e obstáculos
│   ├── items.c     # Itens colecionáveis
│   ├── hud.c       # Interface durante o jogo
│   ├── menu.c      # Menu inicial
│   ├── audio.c     # Músicas e efeitos sonoros
│   └── assets.c    # Carregamento de imagens e recursos
└── Makefile
```

## Como compilar e rodar

Pré-requisito: ter o **Allegro 5** instalado.

```bash
make
./AventurasDoFred
```

## Desafios técnicos

Alguns dos principais desafios enfrentados durante o desenvolvimento, no primeiro contato com Allegro e com física de jogos:

- Implementação de colisões AABB, especialmente nas bordas das plataformas
- Sincronização suave da câmera com o movimento do jogador
- Ajuste de escala e posicionamento de sprites para encaixar corretamente os elementos da fase
- Gerenciamento de duas resoluções diferentes (tela do mundo x tela vista pelo jogador), necessário depois de uma mudança de escopo no meio do desenvolvimento
- Ajuste do sistema de volume de áudio, migrando de float (0.0–1.0) para int (0–100) para evitar erros de precisão em somas e subtrações

## Possíveis melhorias futuras

- Suporte a fontes `.ttf` para um visual mais personalizado
- Novas fases e tipos de perigos
- Fase mais longa, com combinação de itens mais elaborada
- Sistema de salvamento de progresso/pontuação

## Autora

Desenvolvido por **Fernanda Louize Manhães Teles Domingues**, estudante de Ciência da Computação na UFPR.