# ProjetoJogoSimao-2026.2

Jogo de plataforma 2D em C++ e SFML, baseado nos assets Pixel Adventure 1. A
Fase 1 e um percurso lateral de grama e terra com o Ninja Frog, pulo duplo,
shurikens, caixas quebraveis, frutas, armadilhas, checkpoint e chegada.

## Controles

- Menu inicial: clique em Jogar ou pressione Enter; escolha uma das duas fases
  com clique, 1 ou 2. F6 carrega uma partida, 3 abre o ranking e Esc sai do
  jogo.
- A/D ou setas: mover
- Espaco ou W: pular; aperte novamente no ar para o pulo duplo
- F ou clique esquerdo: atirar shuriken
- Esc: pausar ou continuar
- M: voltar ao menu principal enquanto o jogo esta pausado
- Durante a pausa: S salva, L carrega, R reinicia
- Enter: confirmar ou voltar a jogar
- 3 no menu: ranking; digite o nome com letras e use Backspace para corrigir

## Arquitetura

Os arquivos de `headers/` e `src/` estao organizados por entidades, fases,
gerenciadores e listas. `Controle::Jogo` coordena a execucao; `Fases::Fase1`
deriva da classe base `Fases::Fase`; e o jogador segue a hierarquia
`Entidades::Ente` -> `Entidades::Entidade` -> `Entidades::Personagem` ->
`Entidades::Personagens::Jogador`. A animacao do jogador e controlada por
`Entidades::Animacao`; `Gerenciadores::Camera` acompanha os alvos pelo mapa.
Inimigos sao entidades polimorficas: Mask Dude, Pink Man e Virtual Guy derivam
de `Entidades::Personagens::Inimigo`, que por sua vez deriva de `Personagem`.
A fase utiliza os gerenciadores grafico, de colisoes e de persistencia, alem
de uma lista de entidades cujos nos nao sao proprietarios dos objetos apontados.

O jogo inicia em um menu com acesso a uma tela de selecao entre duas fases.
A Fase 2 possui um percurso e uma paleta noturna diferentes, com bolas de
espinhos balancando. Quantidades e posicoes de inimigos, perigos, caixas da
Fase 1 e plataformas extras sao sorteadas a cada nova partida; a semente fica
no save para reconstruir o mesmo cenario ao carregar. Mask Dude aparece nas
duas fases, enquanto Pink Man, fogo, espinhos e caixas ficam exclusivos da
Fase 1 e Virtual Guy, serras e bolas de espinhos ficam exclusivos da Fase 2.
Plataformas sao o unico tipo de obstaculo compartilhado.

O jogo inclui frutas coletaveis, ranking top 10, checkpoint e salvamento da
partida, incluindo posicao/vidas/pontos do jogador, inimigos, coletaveis,
perigos, plataformas moveis e shurikens ativos.

As duas fases incluem trechos de parkour e plataformas moveis; a Fase 2 usa
uma paleta noturna e posiciona sua plataforma movel em outro trecho. Inimigos
Mask Dude patrulham ambas as fases, perseguem o jogador ao entrar em seu alcance,
evitam armadilhas no chao e precisam de tres acertos de shuriken para serem
derrotados. O chefe Pink Man encerra a Fase 1 e o Virtual Guy encerra a Fase 2.
Ambos pulam e atiram shurikens, e exigem varios acertos para serem derrotados.

Os testes cobrem o ciclo de salvar/carregar estado, validacao de arquivos
incompletos, ordenacao do ranking, avanco da animacao, sorteio de quantidades
e posicoes, e os tipos, vidas, movimento e serializacao da hierarquia de
inimigos.

## Build SFML

O codigo fica em `src/`, com headers em `headers/`. Instale o Visual Studio 2022
Build Tools com a carga de trabalho de C++ para Windows e a distribuicao SFML
2.6 para MSVC x64. `Ctrl+Shift+B` compila; `F5` compila e inicia o depurador
`Depurar jogo (SFML)`. A tarefa `Run game` compila e executa. A tarefa localiza
o MSVC automaticamente; por padrao, espera as bibliotecas de importacao em
`sfml/bin` e usa os headers em
`third_party/SFML/include` e as DLLs em `third_party/SFML`. Se as bibliotecas
estiverem em outro local, defina `SFML_LIB_DIR`.

O executavel e os simbolos de depuracao ficam em
`%TEMP%/ProjetoJogoSimaoBuild`, fora do OneDrive para evitar bloqueios dos
arquivos intermediarios. O jogo e iniciado com a raiz do repositorio como
diretorio de trabalho para localizar os assets. Use a tarefa
`Test persistence and animation` para executar o teste automatizado.

## Assets

Os assets do Pixel Adventure 1 estao em `assets/Pixel Adventure 1/Free/` e sao
distribuidos sob a licenca CC0. A imagem `20 Enemies.png` e somente uma previa
do pacote; os personagens Mask Dude, Pink Man e Virtual Guy sao usados como
inimigos, e as plataformas moveis, caixas e armadilhas usam assets do pacote.
Cada caixa quebrada libera tres frutas extras.
