# Aventura do Fred

Jogo de plataforma 2D feito em C com a biblioteca Allegro 5, como trabalho da disciplina de Programação 2 (A3).

Feito por Fernanda Louize Manhães Teles Domingues, GRR20253371

## Como funciona o jogo

O jogador controla o gatinho Frederico (meu gato), que precisa atravessar uma fase pulando entre plataformas, desviando de perigos e coletando itens pelo caminho. Existe um menu inicial, a fase em si (com câmera que acompanha o jogador, HUD mostrando informações do jogo e sons/músicas) e uma tela de vitória/game-over ao chegar ao final. Se o jogador cair do mapa ou perder todas as 7 vidas, a fase reinicia.

## Como compilar e rodar

É necessário ter o Allegro 5 instalado. Com isso:

make
./AventurasDoFred

## Estrutura do projeto

- `src/main.c` — laço principal do jogo, entrada do teclado e colisões
- `src/player.c` — movimento e física do personagem
- `src/level.c` — carregamento e desenho da fase
- `src/perigos.c` — perigos/obstáculos da fase
- `src/items.c` — itens coletáveis
- `src/hud.c` — interface mostrada durante o jogo
- `src/menu.c` — menu inicial
- `src/audio.c` — músicas e efeitos sonoros
- `src/assets.c` — carregamento de imagens e recursos

## Funcionalidades
- Todos os requisitos mínimos solicitados
- Tres perigos dinâmicos, sendo um deles um tipo novo (uma "plataforma" (livro) que cai ao se paroximar)
- Jogo pausa com Esc
- Trilha sonora principal e na fase
- Item coletável que aumenta a barra de vida
- Item coletável que desbloqueia a habilidade do jogador de fazer pulo duplo
 
## Bugs e dificuldades durante o desenvolvimento

Esse projeto teve bastante tentativa e erro, principalmente porque era a primeira vez usando Allegro e lidando com física de jogo. Alguns problemas encontrados pelo caminho:

- A porta inicialmente usava a função `sin()` para fazer um movimento de vai-e-volta mais "suave", mas o resultado ficou estranho e difícil de prever (ela acelerava e desacelerava de um jeito que não combinava com o resto do jogo). Acabei trocando para um movimento linear simples igual o do aspirador.
- O volume do audio estava sendo guardado como float de 0.0 a 1.0, para funcionar diretamente na função do allegro. Mas isso causou problemas na soma/subtração, então optei por alterar por um int de 0 a 100 que é ajustado para float apenas ao chamar a função do allegro.
- Tive dificuldade pra descobrir como imprimir o caractere `%` na tela usando as funções de texto do Allegro e precisei escapar com `%%`.
- Não consegui terminar a integração de fontes `.ttf` a tempo, então o jogo usa a fonte padrão do Allegro mesmo.
- As colisões (AABB) deram bastante trabalho para acertar, principalmente nas bordas das plataformas. No começo o personagem ficava "preso" ou atravessava os blocos em certas velocidades.
- Sincronizar a câmera com o movimento do jogador sem deixar a tela "tremendo" também levou algumas tentativas.
- Num geral, a parte mais trabalhosa foi trabalhar com as posições e coordenadas e ajustar elas para cada um dos itens do jogo, para que tudo encaixasse bem. Além disso, ajustar o tamanho e escalar os sprites para o tamanho desejado também foi demandante.
- Outro ponto importante foi o tamanho da tela. No final, o mundo e a tela vista pelo jogador ficaram com dois tamanhos diferentes, e eu precisei monitorar tanto a tela real do jogo quanto a tela criada. Eu tive que fazer essa mudança pois a tela original era muito alta, e mudar totalmente ela no meio do desenvolvimento acabou sendo inviável. 

## Possíveis melhorias futuras

- Adicionar suporte a fontes `.ttf` para um visual mais personalizado
- Mais fases e tipos de perigos
- Deixar a fase existente mais longa e com uma combinação de itens mais interessante
- Salvar progresso/pontuação
