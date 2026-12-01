#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

Fase1::Fase1(Gerenciadores::Gerenciador_Grafico& gerenciadorGrafico)
        : Fase(gerenciadorGrafico),
          sapoNinja_(0.0f, 0.0f),
          estado_(MenuPrincipal),
          persistencia_(),
          ranking_(),
          nomeJogador_("JOGADOR"),
          mensagemStatus_(),
          larguraNivel_(0.0f),
          cameraX_(0.0f),
          tempoInvulneravel_(0.0f),
          tempoDesdeDisparo_(1.0f),
          tempoInicio_(0.0f),
          tempoCheckpoint_(0.0f),
          tempoSaida_(0.0f),
          sementeAleatoria_(gerarSementeAleatoria()),
          geradorAleatorio_(),
          faseSelecionada_(1),
          quadroInicio_(0),
          quadroCheckpoint_(0),
          quadroSaida_(0),
          frutasColetadas_(0),
          checkpointAtivo_(false),
          pontuacaoRegistrada_(false)
    {
        lista_ents_.incluir(&sapoNinja_);
        GC_.setJogadores(&sapoNinja_, 0);
        carregarAssets();
        construirFase();
        reiniciarFase();
        atualizarVistaInterface();
        atualizarCamera();
    }

void Fase1::executar()
    {
        atualizar(tempoQuadro_);
    }

void Fase1::carregarTextura(
        sf::Texture& textura,
        const std::string& caminho
    )
    {
        gerenciadorGrafico_.carregarTextura(textura, caminho);
    }

void Fase1::carregarAssets()
{
    const std::string pasta = "assets/Pixel Adventure 1/Free/";
    carregarTextura(
        texturaFundo_,
        pasta + "Background/Green.png"
    );
    texturaFundo_.setRepeated(true);
    carregarTextura(
        texturaFundoNoturno_,
        pasta + "Background/Blue.png"
    );
    texturaFundoNoturno_.setRepeated(true);
    carregarTextura(
        texturaTerreno_,
        pasta + "Terrain/Terrain (16x16).png"
    );
    carregarTextura(
        texturaFonte_,
        pasta + "Menu/Text/Text (White) (8x10).png"
    );
    carregarTextura(
        texturaBotaoJogar_,
        pasta + "Menu/Buttons/Play.png"
    );
    carregarTextura(
        texturaInicio_,
        pasta + "Items/Checkpoints/Start/Start (Moving) (64x64).png"
    );
    carregarTextura(
        texturaCheckpoint_,
        pasta + "Items/Checkpoints/Checkpoint/Checkpoint (Flag Idle)(64x64).png"
    );
    carregarTextura(
        texturaCheckpointAtivo_,
        pasta + "Items/Checkpoints/Checkpoint/Checkpoint (Flag Out) (64x64).png"
    );
    carregarTextura(
        texturaSaida_,
        pasta + "Items/Checkpoints/End/End (Idle).png"
    );
    carregarTextura(
        texturaSaidaAtiva_,
        pasta + "Items/Checkpoints/End/End (Pressed) (64x64).png"
    );
    carregarTextura(
        texturaShuriken_,
        pasta + "Items/Ninja Star/Ninja Star.png"
    );
    carregarTextura(
        texturaFogo_,
        pasta + "Traps/Fire/On (16x32).png"
    );
    carregarTextura(
        texturaSerra_,
        pasta + "Traps/Saw/On (38x38).png"
    );
    carregarTextura(
        texturaEspinhos_,
        pasta + "Traps/Spikes/Idle.png"
    );
    carregarTextura(
        texturaBolaEspinhos_,
        pasta + "Traps/Spiked Ball/Spiked Ball.png"
    );
    carregarTextura(
        texturaPlataformaMovel_,
        pasta + "Traps/Platforms/Brown On (32x8).png"
    );
    const char* personagensInimigos[3] = {
        "Mask Dude",
        "Pink Man",
        "Virtual Guy"
    };
    for (unsigned int i = 0; i < 3; ++i)
    {
        const std::string pastaInimigo =
            pasta + "Main Characters/" + personagensInimigos[i] + "/";
        carregarTextura(
            texturasInimigosParados_[i],
            pastaInimigo + "Idle (32x32).png"
        );
        carregarTextura(
            texturasInimigosCorrendo_[i],
            pastaInimigo + "Run (32x32).png"
        );
    }

    for (unsigned int i = 0; i < 3; ++i)
    {
        const std::string pastaCaixa =
            pasta + "Items/Boxes/Box" + numeroComoTexto(i + 1) + "/";
        carregarTextura(
            texturasCaixas_[i],
            pastaCaixa + "Idle.png"
        );
        carregarTextura(
            texturasQuebraCaixas_[i],
            pastaCaixa + "Break.png"
        );
    }

    const char* arquivosFrutas[8] = {
        "Apple.png",
        "Bananas.png",
        "Cherries.png",
        "Kiwi.png",
        "Melon.png",
        "Orange.png",
        "Pineapple.png",
        "Strawberry.png"
    };
    for (unsigned int i = 0; i < 8; ++i)
    {
        carregarTextura(
            texturasFrutas_[i],
            pasta + "Items/Fruits/" + arquivosFrutas[i]
        );
    }

    fundo_.setTexture(texturaFundo_);
    botaoJogar_.setTexture(texturaBotaoJogar_);
    botaoJogar_.setScale(3.0f, 3.0f);
    inicio_.setTexture(texturaInicio_);
    inicio_.setScale(1.5f, 1.5f);
    checkpoint_.setTexture(texturaCheckpoint_);
    checkpoint_.setScale(1.5f, 1.5f);
    saida_.setTexture(texturaSaida_);
    saida_.setScale(1.5f, 1.5f);

    for (std::size_t rangeIndex = 0; rangeIndex < 12; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        shuriken.sprite.setTexture(texturaShuriken_);
        shuriken.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
        shuriken.sprite.setScale(1.5f, 1.5f);
        shuriken.sprite.setOrigin(16.0f, 16.0f);
        shuriken.velocidadeX = 0.0f;
        shuriken.velocidadeY = 0.0f;
        shuriken.tempoAnimacao = 0.0f;
        shuriken.quadro = 0;
        shuriken.doJogador = true;
        shuriken.ativo = false;
    }

    barraHud_.setFillColor(sf::Color(19, 34, 39, 225));
}
}
