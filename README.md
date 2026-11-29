# ProjetoJogoSimao-2026.2

Jogo de plataforma 2D em C++ e SFML, baseado nos assets Pixel Adventure 1. A
Fase 1 e um percurso lateral de grama e terra com o Ninja Frog, pulo duplo,
shurikens, caixas quebraveis, frutas, armadilhas, checkpoint e chegada.

## Controles

- Menu inicial: clique em Jogar ou pressione Enter; escolha uma das duas fases
  com clique, 1 ou 2. Esc retorna ao menu inicial.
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
A fase utiliza os gerenciadores grafico, de colisoes e de persistencia, alem
de uma lista de entidades cujos nos nao sao proprietarios dos objetos apontados.

O jogo inicia em um menu com acesso a uma tela de selecao entre duas fases.
A Fase 2 possui um percurso e uma paleta noturna diferentes, com bolas de
espinhos balancando. O jogo inclui frutas e moedas coletaveis, ranking top 10,
checkpoint, salvamento da posicao do jogador e dos objetos, e retomada do
progresso salvo.

As duas fases incluem trechos de parkour e plataformas moveis; a Fase 2 usa
uma paleta noturna e posiciona sua plataforma movel em outro trecho. Inimigos
Mask Dude patrulham ambas as fases, perseguem o jogador ao entrar em seu alcance
e precisam de tres acertos de shuriken para serem derrotados. O chefe Pink Man
encerra a Fase 1 e o
Virtual Guy encerra a Fase 2. Os chefes exigem varios acertos de shuriken e
usam padroes de ataque diferentes.

O teste `tests/persistencia.cpp` cobre o ciclo de salvar/carregar estado,
validacao de arquivos incompletos, ordenacao do ranking e avanco de quadros da
animacao.

## Build SFML

O codigo fica em `src/`, com headers em `headers/`. Instale o Visual Studio 2022
Build Tools com a carga de trabalho de C++ para Windows e a distribuicao SFML
2.6 para MSVC x64. `Ctrl+Shift+B` compila; `F5` compila e inicia o depurador
`Depurar jogo (SFML)`. A tarefa `Run game` compila e executa. A tarefa localiza
o MSVC automaticamente; por padrao, espera as
bibliotecas de importacao em `C:\SFML-2.6.2\lib` (configurado como
`SFML_LIB_DIR` na tarefa) e usa os headers em
`third_party/SFML/include` e as DLLs em `third_party/SFML`. Se as bibliotecas
estiverem em outro local, ajuste `SFML_LIB_DIR` em `.vscode/tasks.json`.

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
