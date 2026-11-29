#include "Fases/Fase1.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <sstream>

namespace Fases
{
    namespace
    {
        const float TAMANHO_TILE = 48.0f;
        const float LARGURA_INTERFACE = 960.0f;
        const float ALTURA_INTERFACE = 540.0f;
        const unsigned int LARGURA_NIVEL_TILES = 88;
        const unsigned int ALTURA_NIVEL_TILES = 14;
        const unsigned int LINHA_CHAO = 10;
        const float ESCALA_JANELA = 3.0f;
        const float DURACAO_QUADRO_FRUTA = 0.09f;
        const float DURACAO_QUADRO_CAIXA = 0.08f;
        const float ALCANCE_INIMIGO_MASK = 5.0f * TAMANHO_TILE;
        const float DISTANCIA_PARADA_INIMIGO = 68.0f;
        const unsigned int INIMIGO_MASK = 0;
        const unsigned int INIMIGO_ROSA = 1;
        const unsigned int INIMIGO_AZUL = 2;

        void avancarQuadro(
            sf::Sprite& sprite,
            unsigned int& quadro,
            float& tempo,
            float tempoQuadro,
            float duracaoQuadro,
            unsigned int quantidadeQuadros,
            int larguraQuadro,
            int alturaQuadro
        )
        {
            tempo += tempoQuadro;
            while (tempo >= duracaoQuadro)
            {
                tempo -= duracaoQuadro;
                quadro = (quadro + 1) % quantidadeQuadros;
            }
            sprite.setTextureRect(
                sf::IntRect(
                    static_cast<int>(quadro) * larguraQuadro,
                    0,
                    larguraQuadro,
                    alturaQuadro
                )
            );
        }

        std::string numeroComoTexto(unsigned int valor)
        {
            std::ostringstream stream;
            stream << valor;
            return stream.str();
        }

        std::string numeroComZeros(unsigned int valor, unsigned int digitos)
        {
            std::string texto = numeroComoTexto(valor);
            if (texto.size() < digitos)
            {
                texto.insert(0, digitos - texto.size(), '0');
            }
            return texto;
        }

        sf::FloatRect limitesDeColisao(const sf::Sprite& sprite)
        {
            const sf::FloatRect limites = sprite.getGlobalBounds();
            const float margemX = limites.width * 0.16f;
            const float margemY = limites.height * 0.12f;
            return sf::FloatRect(
                limites.left + margemX,
                limites.top + margemY,
                limites.width - 2.0f * margemX,
                limites.height - margemY
            );
        }
    }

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

void Fase1::construirFase()
{
    larguraNivel_ = LARGURA_NIVEL_TILES * TAMANHO_TILE;

    tiles_.clear();
    solidosEstaticos_.clear();
    plataformasAereas_.clear();
    caixas_.clear();
    frutas_.clear();
    perigos_.clear();
    plataformasMoveis_.clear();
    inimigos_.clear();
    fundo_.setTexture(
        faseSelecionada_ == 1 ? texturaFundo_ : texturaFundoNoturno_,
        true
    );
    fundo_.setColor(sf::Color::White);

    if (faseSelecionada_ == 1)
    {
        // Fase 1: plataforma central ampla, pontes altas e plataformas
        // laterais inspiradas no percurso verde dos referenciais.
        adicionarChao(0, 12, LINHA_CHAO);
        adicionarChao(15, 30, LINHA_CHAO);
        adicionarChao(33, 47, LINHA_CHAO);
        adicionarChao(50, 66, LINHA_CHAO);
        adicionarChao(69, LARGURA_NIVEL_TILES, LINHA_CHAO);

        adicionarPlataforma(3, 8, 8);
        adicionarPlataforma(11, 15, 7);
        adicionarPlataforma(18, 23, 8);
        adicionarPlataforma(24, 29, 6);
        adicionarPlataforma(31, 35, 8);
        adicionarPlataforma(38, 43, 7);
        adicionarPlataforma(47, 52, 8);
        adicionarPlataforma(55, 60, 6);
        adicionarPlataforma(62, 67, 8);
        adicionarPlataforma(72, 77, 7);
        adicionarPlataforma(79, 84, 8);
        adicionarPlataformaMovel(
            1,
            27.0f * TAMANHO_TILE,
            9.0f * TAMANHO_TILE,
            4.0f * TAMANHO_TILE
        );
    }
    else
    {
        // Fase 2: mais vertical, com blocos em degraus, corredores
        // estreitos e plataformas de destaque no lado direito.
        adicionarChao(0, 9, LINHA_CHAO);
        adicionarChao(12, 24, LINHA_CHAO);
        adicionarChao(27, 39, LINHA_CHAO);
        adicionarChao(42, 57, LINHA_CHAO);
        adicionarChao(60, 72, LINHA_CHAO);
        adicionarChao(75, LARGURA_NIVEL_TILES, LINHA_CHAO);

        adicionarPlataforma(3, 7, 8);
        adicionarPlataforma(9, 13, 7);
        adicionarPlataforma(16, 21, 6);
        adicionarPlataforma(23, 27, 8);
        adicionarPlataforma(29, 34, 6);
        adicionarPlataforma(36, 41, 8);
        adicionarPlataforma(44, 49, 7);
        adicionarPlataforma(51, 56, 5);
        adicionarPlataforma(58, 63, 8);
        adicionarPlataforma(65, 70, 6);
        adicionarPlataforma(72, 77, 8);
        adicionarPlataforma(79, 84, 7);
        adicionarPlataformaMovel(
            2,
            47.0f * TAMANHO_TILE,
            8.0f * TAMANHO_TILE,
            4.0f * TAMANHO_TILE
        );
    }

    pontoInicial_ = sf::Vector2f(
        2.0f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 64.0f
    );
    pontoCheckpoint_ = pontoInicial_;

    inicio_.setPosition(
        0.5f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 96.0f
    );
    checkpoint_.setPosition(
        38.0f * TAMANHO_TILE,
        obterAlturaSuperficie(39.0f * TAMANHO_TILE) - 96.0f
    );
    saida_.setPosition(
        84.0f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 96.0f
    );

    botaoJogar_.setPosition(
        (LARGURA_INTERFACE - botaoJogar_.getGlobalBounds().width) / 2.0f,
        335.0f
    );

    if (faseSelecionada_ == 1)
    {
        adicionarCaixa(6, LINHA_CHAO, 0);
        adicionarCaixa(21, LINHA_CHAO, 1);
        adicionarCaixa(36, LINHA_CHAO, 2);
        adicionarCaixa(54, LINHA_CHAO, 0);
        adicionarCaixa(73, LINHA_CHAO, 1);

        adicionarFruta(5, 7, 2);
        adicionarFruta(12, 6, 0);
        adicionarFruta(20, 7, 6);
        adicionarFruta(26, 5, 1);
        adicionarFruta(34, 7, 3);
        adicionarFruta(41, 6, 4);
        adicionarFruta(49, 7, 5);
        adicionarFruta(57, 5, 7);
        adicionarFruta(64, 7, 2);
        adicionarFruta(74, 6, 0);
        adicionarFruta(82, 7, 6);

        adicionarInimigo(INIMIGO_MASK, 0, 17.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_MASK, 0, 39.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_MASK, 0, 62.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_ROSA, 1, 78.0f * TAMANHO_TILE, true);
        adicionarInimigo(INIMIGO_ROSA, 1, 82.0f * TAMANHO_TILE, true);
        adicionarInimigo(INIMIGO_ROSA, 1, 86.0f * TAMANHO_TILE, true);

        adicionarPerigo(
            texturaFogo_,
            9.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 80.0f,
            16,
            32,
            3,
            2.5f,
            0.12f
        );
        adicionarPerigo(
            texturaSerra_,
            25.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 48.0f,
            38,
            38,
            8,
            1.25f,
            0.08f
        );
        adicionarPerigo(
            texturaEspinhos_,
            36.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - TAMANHO_TILE,
            16,
            16,
            1,
            3.0f,
            0.1f
        );
        adicionarPerigo(
            texturaFogo_,
            58.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 80.0f,
            16,
            32,
            3,
            2.5f,
            0.12f
        );
        adicionarPerigo(
            texturaSerra_,
            67.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 48.0f,
            38,
            38,
            8,
            1.25f,
            0.08f
        );
        adicionarPerigo(
            texturaEspinhos_,
            80.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - TAMANHO_TILE,
            16,
            16,
            1,
            3.0f,
            0.1f
        );

        adicionarPerigo(
            texturaBolaEspinhos_,
            15.0f * TAMANHO_TILE,
            3.0f * TAMANHO_TILE,
            28,
            28,
            1,
            1.5f,
            0.1f
        );
        perigos_.back().balanca = true;
        perigos_.back().amplitudeBalanco = 0.65f;
        perigos_.back().ancora = sf::Vector2f(
            16.0f * TAMANHO_TILE,
            1.0f * TAMANHO_TILE
        );
        adicionarPerigo(
            texturaBolaEspinhos_,
            45.0f * TAMANHO_TILE,
            3.0f * TAMANHO_TILE,
            28,
            28,
            1,
            1.5f,
            0.1f
        );
        perigos_.back().balanca = true;
        perigos_.back().amplitudeBalanco = 0.65f;
        perigos_.back().ancora = sf::Vector2f(
            46.0f * TAMANHO_TILE,
            1.0f * TAMANHO_TILE
        );
    }
    else
    {
        adicionarCaixa(5, LINHA_CHAO, 1);
        adicionarCaixa(18, LINHA_CHAO, 2);
        adicionarCaixa(31, LINHA_CHAO, 0);
        adicionarCaixa(44, LINHA_CHAO, 1);
        adicionarCaixa(63, LINHA_CHAO, 2);
        adicionarCaixa(78, LINHA_CHAO, 0);

        adicionarFruta(4, 7, 4);
        adicionarFruta(10, 6, 1);
        adicionarFruta(17, 5, 3);
        adicionarFruta(24, 7, 7);
        adicionarFruta(31, 5, 5);
        adicionarFruta(38, 7, 0);
        adicionarFruta(46, 6, 2);
        adicionarFruta(53, 4, 6);
        adicionarFruta(61, 7, 1);
        adicionarFruta(68, 5, 4);
        adicionarFruta(80, 6, 3);

        adicionarInimigo(INIMIGO_MASK, 0, 15.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_MASK, 0, 40.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_MASK, 0, 68.0f * TAMANHO_TILE, false);
        adicionarInimigo(INIMIGO_AZUL, 2, 76.0f * TAMANHO_TILE, true);
        adicionarInimigo(INIMIGO_AZUL, 2, 80.0f * TAMANHO_TILE, true);
        adicionarInimigo(INIMIGO_AZUL, 2, 84.0f * TAMANHO_TILE, true);

        adicionarPerigo(
            texturaSerra_,
            21.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 48.0f,
            38,
            38,
            8,
            1.25f,
            0.08f
        );
        adicionarPerigo(
            texturaEspinhos_,
            34.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - TAMANHO_TILE,
            16,
            16,
            1,
            3.0f,
            0.1f
        );
        adicionarPerigo(
            texturaSerra_,
            55.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - 48.0f,
            38,
            38,
            8,
            1.25f,
            0.08f
        );
        adicionarPerigo(
            texturaEspinhos_,
            71.0f * TAMANHO_TILE,
            LINHA_CHAO * TAMANHO_TILE - TAMANHO_TILE,
            16,
            16,
            1,
            3.0f,
            0.1f
        );
        adicionarPerigo(
            texturaBolaEspinhos_,
            25.0f * TAMANHO_TILE,
            3.0f * TAMANHO_TILE,
            28,
            28,
            1,
            1.5f,
            0.1f
        );
        perigos_.back().balanca = true;
        perigos_.back().amplitudeBalanco = 0.75f;
        perigos_.back().ancora = sf::Vector2f(
            26.0f * TAMANHO_TILE,
            1.0f * TAMANHO_TILE
        );
        adicionarPerigo(
            texturaBolaEspinhos_,
            58.0f * TAMANHO_TILE,
            4.0f * TAMANHO_TILE,
            28,
            28,
            1,
            1.5f,
            0.1f
        );
        perigos_.back().balanca = true;
        perigos_.back().amplitudeBalanco = 0.75f;
        perigos_.back().ancora = sf::Vector2f(
            59.0f * TAMANHO_TILE,
            1.5f * TAMANHO_TILE
        );
    }
}

void Fase1::adicionarTile(
    unsigned int colunaAtlas,
    unsigned int linhaAtlas,
    float x,
    float y
)
{
    sf::Sprite tile;
    tile.setTexture(texturaTerreno_);
    tile.setTextureRect(
        sf::IntRect(
            static_cast<int>(colunaAtlas * 16),
            static_cast<int>(linhaAtlas * 16),
            16,
            16
        )
    );
    tile.setScale(ESCALA_JANELA, ESCALA_JANELA);
    if (faseSelecionada_ == 2)
    {
        tile.setColor(sf::Color(190, 205, 255));
    }
    tile.setPosition(x, y);
    tiles_.push_back(tile);
}

void Fase1::adicionarChao(
    unsigned int inicio,
    unsigned int fim,
    unsigned int linha
)
{
    const float x = inicio * TAMANHO_TILE;
    const float y = linha * TAMANHO_TILE;
    const float largura = (fim - inicio) * TAMANHO_TILE;
    const float altura =
        (ALTURA_NIVEL_TILES - linha) * TAMANHO_TILE;
    solidosEstaticos_.push_back(
        sf::FloatRect(x, y, largura, altura)
    );

    for (unsigned int coluna = inicio; coluna < fim; ++coluna)
    {
        const unsigned int topo =
            fim - inicio == 1
                ? 7
                : coluna == inicio
                    ? 6
                    : coluna == fim - 1
                        ? 8
                        : 7;
        adicionarTile(
            topo,
            0,
            coluna * TAMANHO_TILE,
            linha * TAMANHO_TILE
        );

        for (unsigned int camada = 1; camada <= 3; ++camada)
        {
            const unsigned int variante =
                6 + ((coluna + camada) % 3);
            adicionarTile(
                variante,
                camada == 1 ? 1 : 2,
                coluna * TAMANHO_TILE,
                (linha + camada) * TAMANHO_TILE
            );
        }
    }
}

void Fase1::adicionarPlataforma(
    unsigned int inicio,
    unsigned int fim,
    unsigned int linha
)
{
    const float x = inicio * TAMANHO_TILE;
    const float y = linha * TAMANHO_TILE;
    const float largura = (fim - inicio) * TAMANHO_TILE;
    plataformasAereas_.push_back(
        sf::FloatRect(x, y, largura, 2.0f)
    );

    for (unsigned int coluna = inicio; coluna < fim; ++coluna)
    {
        const unsigned int topo =
            fim - inicio == 1
                ? 7
                : coluna == inicio
                    ? 6
                    : coluna == fim - 1
                        ? 8
                        : 7;
        adicionarTile(
            topo,
            0,
            coluna * TAMANHO_TILE,
            linha * TAMANHO_TILE
        );
        adicionarTile(
            7,
            1,
            coluna * TAMANHO_TILE,
            (linha + 1) * TAMANHO_TILE
        );
    }
}

float Fase1::obterAlturaSuperficie(float x) const
{
    float alturaSuperficie = LINHA_CHAO * TAMANHO_TILE;
    for (std::size_t i = 0; i < solidosEstaticos_.size(); ++i)
    {
        const sf::FloatRect& solido = solidosEstaticos_[i];
        if (x >= solido.left &&
            x < solido.left + solido.width &&
            solido.top < alturaSuperficie)
        {
            alturaSuperficie = solido.top;
        }
    }
    for (std::size_t i = 0; i < plataformasAereas_.size(); ++i)
    {
        const sf::FloatRect& plataforma = plataformasAereas_[i];
        if (x >= plataforma.left &&
            x < plataforma.left + plataforma.width &&
            plataforma.top < alturaSuperficie)
        {
            alturaSuperficie = plataforma.top;
        }
    }
    return alturaSuperficie;
}

void Fase1::adicionarCaixa(
    unsigned int coluna,
    unsigned int linha,
    unsigned int tipo
)
{
    Caixa caixa;
    caixa.tipo = tipo;
    caixa.quadro = 0;
    caixa.primeiraFrutaBonus = frutas_.size();
    caixa.tempoAnimacao = 0.0f;
    caixa.ativa = true;
    caixa.quebrando = false;
    caixa.sprite.setTexture(texturasCaixas_[tipo]);
    caixa.sprite.setTextureRect(sf::IntRect(0, 0, 28, 24));
    caixa.sprite.setScale(2.0f, 2.0f);
    caixa.sprite.setPosition(
        coluna * TAMANHO_TILE,
        linha * TAMANHO_TILE - 48.0f
    );
    const float x = caixa.sprite.getPosition().x;
    const float y = caixa.sprite.getPosition().y - 48.0f;
    for (unsigned int i = 0; i < 3; ++i)
    {
        adicionarFrutaNaPosicao(
            x - 8.0f + i * 40.0f,
            y,
            (tipo + i + 1) % 8,
            true
        );
    }
    caixas_.push_back(caixa);
}

void Fase1::adicionarFruta(
    unsigned int coluna,
    unsigned int linha,
    unsigned int tipo
)
{
    adicionarFrutaNaPosicao(
        coluna * TAMANHO_TILE,
        linha * TAMANHO_TILE,
        tipo,
        false
    );
}

void Fase1::adicionarFrutaNaPosicao(
    float x,
    float y,
    unsigned int tipo,
    bool bonus
)
{
    Fruta fruta;
    fruta.tipo = tipo;
    fruta.quadro = 0;
    fruta.tempoAnimacao = 0.0f;
    fruta.ativa = !bonus;
    fruta.bonus = bonus;
    fruta.sprite.setTexture(texturasFrutas_[tipo]);
    fruta.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    fruta.sprite.setScale(1.5f, 1.5f);
    fruta.sprite.setPosition(x, y);
    frutas_.push_back(fruta);
}

void Fase1::adicionarPlataformaMovel(
    unsigned int fase,
    float x,
    float y,
    float distancia
)
{
    PlataformaMovel plataforma;
    plataforma.fase = fase;
    plataforma.quadro = 0;
    plataforma.inicioX = x;
    plataforma.fimX = x + distancia;
    plataforma.velocidadeX = 65.0f;
    plataforma.tempoAnimacao = 0.0f;
    plataforma.deslocamentoJogadorX = 0.0f;
    plataforma.jogadorEmCima = false;
    plataforma.sprite.setTexture(texturaPlataformaMovel_);
    plataforma.sprite.setTextureRect(sf::IntRect(0, 0, 32, 8));
    plataforma.sprite.setScale(3.0f, 3.0f);
    plataforma.sprite.setPosition(x, y);

    plataformasMoveis_.push_back(plataforma);
}

void Fase1::adicionarInimigo(
    unsigned int tipo,
    unsigned int fase,
    float x,
    bool boss
)
{
    Inimigo inimigo;
    inimigo.tipo = tipo;
    inimigo.fase = fase;
    inimigo.vidasMaximas = boss ? (tipo == INIMIGO_ROSA ? 7 : 9) : 3;
    inimigo.vidas = inimigo.vidasMaximas;
    inimigo.quadro = 0;
    inimigo.limiteEsquerda = x - (boss ? 1.5f : 1.0f) * TAMANHO_TILE;
    inimigo.limiteDireita = x + (boss ? 1.5f : 1.0f) * TAMANHO_TILE;
    inimigo.velocidadeVertical = 0.0f;
    inimigo.tempoAnimacao = 0.0f;
    inimigo.tempoPulo = 0.0f;
    inimigo.tempoDisparo = 0.0f;
    inimigo.posicaoBaseY = 0.0f;
    inimigo.ativo = true;
    inimigo.boss = boss;
    inimigo.olhandoParaEsquerda = false;
    inimigo.sprite.setTexture(texturasInimigosParados_[tipo]);
    inimigo.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    inimigo.sprite.setScale(2.0f, 2.0f);
    const sf::FloatRect limites = inimigo.sprite.getGlobalBounds();
    inimigo.posicaoBaseY =
        obterAlturaSuperficie(x + limites.width * 0.5f) - limites.height;
    inimigo.sprite.setPosition(x, inimigo.posicaoBaseY);
    inimigos_.push_back(inimigo);
}

void Fase1::adicionarPerigo(
    const sf::Texture& textura,
    float x,
    float y,
    int larguraQuadro,
    int alturaQuadro,
    unsigned int quantidadeQuadros,
    float escala,
    float duracaoQuadro
)
{
    Perigo perigo;
    perigo.sprite.setTexture(textura);
    perigo.sprite.setTextureRect(
        sf::IntRect(0, 0, larguraQuadro, alturaQuadro)
    );
    perigo.sprite.setScale(escala, escala);
    perigo.sprite.setPosition(x, y);
    perigo.quadro = 0;
    perigo.quantidadeQuadros = quantidadeQuadros;
    perigo.larguraQuadro = larguraQuadro;
    perigo.alturaQuadro = alturaQuadro;
    perigo.tempoAnimacao = 0.0f;
    perigo.duracaoQuadro = duracaoQuadro;
    perigo.balanca = false;
    perigo.amplitudeBalanco = 0.0f;
    perigo.tempoBalanco = 0.0f;
    perigo.ancora = sf::Vector2f(x, y);

    const sf::FloatRect limites = perigo.sprite.getGlobalBounds();
    const float margemX = limites.width * 0.16f;
    const float margemY = limites.height * 0.14f;
    perigo.limites = sf::FloatRect(
        limites.left + margemX,
        limites.top + margemY,
        limites.width - 2.0f * margemX,
        limites.height - 2.0f * margemY
    );
    perigos_.push_back(perigo);
}

void Fase1::selecionarFase(unsigned int fase)
{
    faseSelecionada_ = fase == 2 ? 2 : 1;
    construirFase();
    reiniciarFase();
    estado_ = Jogando;
    atualizarCamera();
}

void Fase1::reiniciarFase()
{
    sapoNinja_.setVidas(3);
    sapoNinja_.setPontos(0);
    frutasColetadas_ = 0;
    checkpointAtivo_ = false;
    pontuacaoRegistrada_ = false;
    mensagemStatus_.clear();
    tempoInvulneravel_ = 0.0f;
    tempoDesdeDisparo_ = 1.0f;
    pontoCheckpoint_ = pontoInicial_;
    cameraX_ = 0.0f;

    sapoNinja_.reiniciar(pontoInicial_.x, pontoInicial_.y);

    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        Caixa& caixa = caixas_[rangeIndex];
        caixa.ativa = true;
        caixa.quebrando = false;
        caixa.quadro = 0;
        caixa.tempoAnimacao = 0.0f;
        caixa.sprite.setTexture(texturasCaixas_[caixa.tipo], true);
        caixa.sprite.setTextureRect(sf::IntRect(0, 0, 28, 24));
        caixa.sprite.setScale(2.0f, 2.0f);
    }
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        Fruta& fruta = frutas_[rangeIndex];
        fruta.ativa = !fruta.bonus;
        fruta.quadro = 0;
        fruta.tempoAnimacao = 0.0f;
        fruta.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    }
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        plataforma.velocidadeX = 65.0f;
        plataforma.quadro = 0;
        plataforma.tempoAnimacao = 0.0f;
        plataforma.deslocamentoJogadorX = 0.0f;
        plataforma.jogadorEmCima = false;
        plataforma.sprite.setTextureRect(sf::IntRect(0, 0, 32, 8));
        plataforma.sprite.setPosition(plataforma.inicioX, plataforma.sprite.getPosition().y);
    }
    for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
    {
        Inimigo& inimigo = inimigos_[rangeIndex];
        inimigo.vidas = inimigo.vidasMaximas;
        inimigo.quadro = 0;
        inimigo.velocidadeVertical = 0.0f;
        inimigo.tempoAnimacao = 0.0f;
        inimigo.tempoPulo = 0.0f;
        inimigo.tempoDisparo = 0.0f;
        inimigo.ativo = true;
        inimigo.olhandoParaEsquerda = false;
        inimigo.sprite.setTexture(texturasInimigosParados_[inimigo.tipo], true);
        inimigo.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
        inimigo.sprite.setPosition(
            (inimigo.limiteEsquerda + inimigo.limiteDireita) * 0.5f,
            inimigo.posicaoBaseY
        );
    }
    for (std::size_t rangeIndex = 0; rangeIndex < 12; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        shuriken.ativo = false;
        shuriken.quadro = 0;
        shuriken.tempoAnimacao = 0.0f;
    }

    checkpoint_.setTexture(texturaCheckpoint_, true);
    checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    saida_.setTexture(texturaSaida_, true);
    saida_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    quadroInicio_ = 0;
    quadroCheckpoint_ = 0;
    quadroSaida_ = 0;
    tempoInicio_ = 0.0f;
    tempoCheckpoint_ = 0.0f;
    tempoSaida_ = 0.0f;
}

void Fase1::atualizar(float tempoQuadro)
{
    tempoQuadro = std::min(tempoQuadro, 0.1f);
    setTempoQuadro(tempoQuadro);
    atualizarAnimacoes(tempoQuadro);

    const bool enter =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Enter);
    const bool espaco =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Space);
    const bool escape =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Escape);
    const bool reiniciar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::R);
    const bool voltarMenu =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::M);
    const bool atirar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::F);
    const bool fase1 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num1);
    const bool fase2 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num2);
    atualizarVistaInterface();
    const bool tecla3 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num3);
    const bool salvar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::S);
    const bool carregar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::L);
    sf::Vector2f posicaoClique;
    const bool clicou =
        gerenciadorGrafico_.consumirCliqueMouse(
            posicaoClique,
            vistaInterface_
        );

    if (estado_ == MenuPrincipal)
    {
        atualizarNomeJogador();
        if (enter || espaco || clicou)
        {
            estado_ = SelecaoFase;
        }
        else if (tecla3)
        {
            atualizarRanking();
            estado_ = Ranking;
        }
        atualizarCamera();
        return;
    }

    if (estado_ == Ranking)
    {
        if (enter || espaco || escape || clicou)
        {
            estado_ = MenuPrincipal;
        }
        atualizarCamera();
        return;
    }

    if (estado_ == SelecaoFase)
    {
        if (fase1 || fase2)
        {
            selecionarFase(fase2 ? 2 : 1);
            return;
        }
        else if (clicou &&
                 posicaoClique.y >= 215.0f &&
                 posicaoClique.y < 275.0f)
        {
            selecionarFase(1);
            return;
        }
        else if (clicou &&
                 posicaoClique.y >= 275.0f &&
                 posicaoClique.y < 340.0f)
        {
            selecionarFase(2);
            return;
        }
        else if (enter || espaco)
        {
            selecionarFase(1);
            return;
        }
        else if (escape)
        {
            estado_ = MenuPrincipal;
        }
        atualizarCamera();
        return;
    }

    if (estado_ == Introducao)
    {
        if (enter || espaco || clicou)
        {
            estado_ = Jogando;
        }
        atualizarCamera();
        return;
    }

    if (estado_ == Pausada)
    {
        if (voltarMenu)
        {
            reiniciarFase();
            faseSelecionada_ = 1;
            fundo_.setColor(sf::Color::White);
            estado_ = MenuPrincipal;
        }
        else if (reiniciar)
        {
            reiniciarFase();
            estado_ = Jogando;
        }
        else if (salvar)
        {
            mensagemStatus_ =
                salvarJogo() ? "JOGO SALVO" : "ERRO AO SALVAR O JOGO";
        }
        else if (carregar)
        {
            if (carregarJogo())
            {
                mensagemStatus_ = "JOGO CARREGADO";
                estado_ = Jogando;
            }
            else
            {
                mensagemStatus_ = "SAVE INEXISTENTE OU INVALIDO";
            }
        }
        else if (escape)
        {
            mensagemStatus_.clear();
            estado_ = Jogando;
        }
        else if (voltarMenu)
        {
            mensagemStatus_.clear();
            estado_ = MenuPrincipal;
        }
        return;
    }

    if (estado_ == Concluida || estado_ == GameOver)
    {
        if (!pontuacaoRegistrada_)
        {
            const bool salvouPontuacao = persistencia_.salvarPontuacao(
                nomeJogador_,
                sapoNinja_.getPontos()
            );
            if (!salvouPontuacao)
            {
                mensagemStatus_ = "ERRO AO SALVAR RANKING";
            }
            pontuacaoRegistrada_ = true;
        }
        if (enter)
        {
            if (estado_ == Concluida && faseSelecionada_ == 1)
            {
                selecionarFase(2);
            }
            else
            {
                reiniciarFase();
                estado_ = Introducao;
            }
        }
        return;
    }

    if (escape)
    {
        estado_ = Pausada;
        return;
    }
    if (reiniciar)
    {
        reiniciarFase();
        estado_ = Jogando;
        return;
    }

    tempoDesdeDisparo_ += tempoQuadro;
    if (tempoInvulneravel_ > 0.0f)
    {
        tempoInvulneravel_ =
            std::max(0.0f, tempoInvulneravel_ - tempoQuadro);
    }

    std::vector<sf::FloatRect> solidos = solidosEstaticos_;
    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        const Caixa& caixa = caixas_[rangeIndex];
        if (caixa.ativa && !caixa.quebrando)
        {
            solidos.push_back(caixa.sprite.getGlobalBounds());
        }
    }

    std::vector<sf::FloatRect> plataformas = plataformasAereas_;
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        const PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        if (plataforma.fase == faseSelecionada_)
        {
            const sf::FloatRect limites =
                plataforma.sprite.getGlobalBounds();
            plataformas.push_back(
                sf::FloatRect(limites.left, limites.top, limites.width, 2.0f)
            );
        }
    }

    sapoNinja_.configurarExecucao(
        tempoQuadro,
        larguraNivel_,
        solidos,
        plataformas
    );
    lista_ents_.percorrer();
    atualizarPlataformasMoveis(tempoQuadro);
    atualizarInimigos(tempoQuadro);

    const sf::FloatRect limitesSapo = sapoNinja_.getLimites();
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        Fruta& fruta = frutas_[rangeIndex];
        if (fruta.ativa &&
            GC_.verificarColisao(
                limitesSapo,
                fruta.sprite.getGlobalBounds()
            ))
        {
            fruta.ativa = false;
            ++frutasColetadas_;
            sapoNinja_.adicionarPontos(10);
        }
    }
    if (!checkpointAtivo_ &&
        GC_.verificarColisao(
            limitesSapo,
            checkpoint_.getGlobalBounds()
        ))
    {
        checkpointAtivo_ = true;
        const float posicaoRespawnX =
            checkpoint_.getPosition().x + TAMANHO_TILE;
        pontoCheckpoint_ = sf::Vector2f(
            posicaoRespawnX,
            obterAlturaSuperficie(posicaoRespawnX + 32.0f) - 64.0f
        );
        checkpoint_.setTexture(texturaCheckpointAtivo_, true);
        checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
        quadroCheckpoint_ = 0;
    }

    if (tempoInvulneravel_ <= 0.0f)
    {
        for (std::size_t rangeIndex = 0; rangeIndex < perigos_.size(); ++rangeIndex)
        {
            const Perigo& perigo = perigos_[rangeIndex];
            if (GC_.verificarColisao(limitesSapo, perigo.limites))
            {
                receberDano();
                break;
            }
        }
        for (std::size_t rangeIndex = 0;
             rangeIndex < inimigos_.size() && estado_ == Jogando;
             ++rangeIndex)
        {
            const Inimigo& inimigo = inimigos_[rangeIndex];
            if (inimigo.ativo &&
                (inimigo.fase == 0 || inimigo.fase == faseSelecionada_) &&
                GC_.verificarColisao(
                    limitesSapo,
                    limitesDeColisao(inimigo.sprite)
                ))
            {
                receberDano();
                break;
            }
        }
    }

    if (estado_ == Jogando &&
        sapoNinja_.getPosicao().y >
            ALTURA_NIVEL_TILES * TAMANHO_TILE + 48.0f)
    {
        receberDano();
    }

    if (estado_ == Jogando &&
        (atirar || clicou) &&
        tempoDesdeDisparo_ >= 0.2f)
    {
        dispararShuriken();
    }
    if (estado_ == Jogando)
    {
        atualizarShurikens(tempoQuadro);
    }

    if (estado_ == Jogando &&
        GC_.verificarColisao(
            limitesSapo,
            saida_.getGlobalBounds()
        ))
    {
        bool bossDerrotado = true;
        for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
        {
            const Inimigo& inimigo = inimigos_[rangeIndex];
            if (inimigo.boss &&
                inimigo.fase == faseSelecionada_ &&
                inimigo.ativo)
            {
                bossDerrotado = false;
                break;
            }
        }
        if (bossDerrotado)
        {
            estado_ = Concluida;
            saida_.setTexture(texturaSaidaAtiva_, true);
            saida_.setTextureRect(sf::IntRect(0, 0, 64, 64));
            quadroSaida_ = 0;
        }
    }

    atualizarCamera();
}

void Fase1::atualizarAnimacoes(float tempoQuadro)
{
    avancarQuadro(
        inicio_,
        quadroInicio_,
        tempoInicio_,
        tempoQuadro,
        0.08f,
        17,
        64,
        64
    );

    const unsigned int quadrosCheckpoint = checkpointAtivo_ ? 26 : 10;
    avancarQuadro(
        checkpoint_,
        quadroCheckpoint_,
        tempoCheckpoint_,
        tempoQuadro,
        0.1f,
        quadrosCheckpoint,
        64,
        64
    );

    if (estado_ == Concluida)
    {
        avancarQuadro(
            saida_,
            quadroSaida_,
            tempoSaida_,
            tempoQuadro,
            0.1f,
            8,
            64,
            64
        );
    }

    atualizarCaixas(tempoQuadro);
    atualizarFrutas(tempoQuadro);
    atualizarPerigos(tempoQuadro);
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        if (plataforma.fase != faseSelecionada_)
        {
            continue;
        }
        plataforma.tempoAnimacao += tempoQuadro;
        while (plataforma.tempoAnimacao >= 0.08f)
        {
            plataforma.tempoAnimacao -= 0.08f;
            plataforma.quadro = (plataforma.quadro + 1) % 8;
            plataforma.sprite.setTextureRect(
                sf::IntRect(
                    static_cast<int>(plataforma.quadro) * 32,
                    0,
                    32,
                    8
                )
            );
        }
    }
}

void Fase1::atualizarCaixas(float tempoQuadro)
{
    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        Caixa& caixa = caixas_[rangeIndex];
        if (!caixa.ativa || !caixa.quebrando)
        {
            continue;
        }
        caixa.tempoAnimacao += tempoQuadro;
        while (caixa.tempoAnimacao >= DURACAO_QUADRO_CAIXA)
        {
            caixa.tempoAnimacao -= DURACAO_QUADRO_CAIXA;
            ++caixa.quadro;
            if (caixa.quadro >= 4)
            {
                caixa.ativa = false;
                caixa.quebrando = false;
                for (std::size_t frutaIndex = 0; frutaIndex < 3; ++frutaIndex)
                {
                    frutas_[caixa.primeiraFrutaBonus + frutaIndex].ativa = true;
                }
                break;
            }
            caixa.sprite.setTextureRect(
                sf::IntRect(
                    static_cast<int>(caixa.quadro) * 28,
                    0,
                    28,
                    24
                )
            );
        }
    }
}

void Fase1::atualizarFrutas(float tempoQuadro)
{
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        Fruta& fruta = frutas_[rangeIndex];
        if (!fruta.ativa)
        {
            continue;
        }
        avancarQuadro(
            fruta.sprite,
            fruta.quadro,
            fruta.tempoAnimacao,
            tempoQuadro,
            DURACAO_QUADRO_FRUTA,
            17,
            32,
            32
        );
    }
}

void Fase1::atualizarPerigos(float tempoQuadro)
{
    for (std::size_t rangeIndex = 0; rangeIndex < perigos_.size(); ++rangeIndex)
    {
        Perigo& perigo = perigos_[rangeIndex];
        if (perigo.quantidadeQuadros > 1)
        {
            avancarQuadro(
                perigo.sprite,
                perigo.quadro,
                perigo.tempoAnimacao,
                tempoQuadro,
                perigo.duracaoQuadro,
                perigo.quantidadeQuadros,
                perigo.larguraQuadro,
                perigo.alturaQuadro
            );
        }

        if (!perigo.balanca)
        {
            continue;
        }

        perigo.tempoBalanco += tempoQuadro;
        const float angulo =
            std::sin(perigo.tempoBalanco * 1.8f) *
            perigo.amplitudeBalanco;
        const float comprimento = 180.0f;
        const float larguraBola = perigo.sprite.getGlobalBounds().width;
        const float alturaBola = perigo.sprite.getGlobalBounds().height;
        perigo.sprite.setPosition(
            perigo.ancora.x + std::sin(angulo) * comprimento -
                larguraBola * 0.5f,
            perigo.ancora.y + std::cos(angulo) * comprimento -
                alturaBola * 0.5f
        );

        const sf::FloatRect limites = perigo.sprite.getGlobalBounds();
        const float margemX = limites.width * 0.16f;
        const float margemY = limites.height * 0.14f;
        perigo.limites = sf::FloatRect(
            limites.left + margemX,
            limites.top + margemY,
            limites.width - 2.0f * margemX,
            limites.height - 2.0f * margemY
        );
    }
}

void Fase1::atualizarPlataformasMoveis(float tempoQuadro)
{
    const sf::FloatRect limitesJogador = sapoNinja_.getLimites();
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        if (plataforma.fase != faseSelecionada_)
        {
            continue;
        }

        const sf::FloatRect limitesAnteriores =
            plataforma.sprite.getGlobalBounds();
        const float baseJogador =
            limitesJogador.top + limitesJogador.height;
        const bool sobrepoeHorizontalmente =
            limitesJogador.left + limitesJogador.width >
                limitesAnteriores.left &&
            limitesJogador.left <
                limitesAnteriores.left + limitesAnteriores.width;
        const bool contatoComPlataforma =
            !sapoNinja_.estaSubindo() &&
            baseJogador >= limitesAnteriores.top - 12.0f &&
            baseJogador <= limitesAnteriores.top + 8.0f &&
            sobrepoeHorizontalmente;

        if (plataforma.jogadorEmCima &&
            (sapoNinja_.estaSubindo() ||
             !sobrepoeHorizontalmente ||
             baseJogador < limitesAnteriores.top - 16.0f ||
             baseJogador > limitesAnteriores.top + 16.0f))
        {
            plataforma.jogadorEmCima = false;
        }
        if (contatoComPlataforma)
        {
            plataforma.jogadorEmCima = true;
        }

        const sf::Vector2f posicaoJogador = sapoNinja_.getPosicao();
        if (plataforma.jogadorEmCima)
        {
            plataforma.deslocamentoJogadorX =
                posicaoJogador.x - limitesAnteriores.left;
        }

        sf::Vector2f posicao = plataforma.sprite.getPosition();
        posicao.x += plataforma.velocidadeX * tempoQuadro;
        if (posicao.x >= plataforma.fimX)
        {
            posicao.x = plataforma.fimX;
            plataforma.velocidadeX = -65.0f;
        }
        else if (posicao.x <= plataforma.inicioX)
        {
            posicao.x = plataforma.inicioX;
            plataforma.velocidadeX = 65.0f;
        }
        plataforma.sprite.setPosition(posicao);

        if (plataforma.jogadorEmCima)
        {
            const float posicaoAlvoX =
                posicao.x + plataforma.deslocamentoJogadorX;
            const float posicaoAlvoY =
                posicaoJogador.y + limitesAnteriores.top - baseJogador;
            sapoNinja_.fixarNaPlataforma(posicaoAlvoX, posicaoAlvoY);
        }
    }
}

void Fase1::atualizarInimigos(float tempoQuadro)
{
    for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
    {
        Inimigo& inimigo = inimigos_[rangeIndex];
        if (!inimigo.ativo ||
            (inimigo.fase != 0 && inimigo.fase != faseSelecionada_))
        {
            continue;
        }

        sf::Vector2f posicao = inimigo.sprite.getPosition();
        float velocidadeHorizontal = inimigo.boss ? 85.0f : 65.0f;
        float direcaoHorizontal =
            inimigo.olhandoParaEsquerda ? -1.0f : 1.0f;
        bool perseguindo = false;
        bool podeMover = true;

        if (inimigo.boss)
        {
            inimigo.tempoPulo += tempoQuadro;
            const sf::FloatRect limitesJogador = sapoNinja_.getLimites();
            const sf::FloatRect limitesBoss =
                inimigo.sprite.getGlobalBounds();
            const sf::FloatRect areaVisivel(
                cameraX_,
                0.0f,
                LARGURA_INTERFACE,
                ALTURA_INTERFACE
            );
            const bool bossVisivel = limitesBoss.intersects(areaVisivel);
            if (bossVisivel)
            {
                inimigo.tempoDisparo += tempoQuadro;
            }
            else
            {
                inimigo.tempoDisparo = 0.0f;
            }
            const float diferencaJogador =
                limitesJogador.left + limitesJogador.width * 0.5f -
                (limitesBoss.left + limitesBoss.width * 0.5f);
            inimigo.olhandoParaEsquerda = diferencaJogador < 0.0f;
            direcaoHorizontal = inimigo.olhandoParaEsquerda ? -1.0f : 1.0f;
            perseguindo = true;

            if (inimigo.tempoPulo >= 1.55f &&
                inimigo.velocidadeVertical == 0.0f)
            {
                inimigo.velocidadeVertical = -440.0f;
                inimigo.tempoPulo = 0.0f;
            }
            inimigo.velocidadeVertical += 1200.0f * tempoQuadro;
            posicao.y += inimigo.velocidadeVertical * tempoQuadro;
            if (posicao.y >= inimigo.posicaoBaseY)
            {
                posicao.y = inimigo.posicaoBaseY;
                inimigo.velocidadeVertical = 0.0f;
            }

            if (bossVisivel && inimigo.tempoDisparo >= 1.35f)
            {
                inimigo.tempoDisparo = 0.0f;
                for (std::size_t shurikenIndex = 6;
                     shurikenIndex < 12;
                     ++shurikenIndex)
                {
                    Shuriken& shuriken = shurikens_[shurikenIndex];
                    if (shuriken.ativo)
                    {
                        continue;
                    }

                    const sf::FloatRect limitesJogador =
                        sapoNinja_.getLimites();
                    const sf::FloatRect limitesAtualBoss =
                        inimigo.sprite.getGlobalBounds();
                    const float origemX =
                        limitesAtualBoss.left + limitesAtualBoss.width * 0.5f;
                    const float origemY =
                        limitesAtualBoss.top + limitesAtualBoss.height * 0.5f;
                    const float direcaoX =
                        limitesJogador.left + limitesJogador.width * 0.5f -
                        origemX;
                    const float direcaoY =
                        limitesJogador.top + limitesJogador.height * 0.5f -
                        origemY;
                    const float distancia =
                        std::sqrt(direcaoX * direcaoX + direcaoY * direcaoY);
                    shuriken.ativo = true;
                    shuriken.doJogador = false;
                    shuriken.velocidadeX =
                        distancia > 0.0f ? direcaoX / distancia * 420.0f : 0.0f;
                    shuriken.velocidadeY =
                        distancia > 0.0f ? direcaoY / distancia * 420.0f : 0.0f;
                    shuriken.quadro = 0;
                    shuriken.tempoAnimacao = 0.0f;
                    shuriken.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
                    shuriken.sprite.setPosition(origemX, origemY);
                    break;
                }
            }
        }
        else if (inimigo.tipo == INIMIGO_MASK)
        {
            const sf::FloatRect limitesJogador = sapoNinja_.getLimites();
            const sf::FloatRect limitesInimigo =
                inimigo.sprite.getGlobalBounds();
            const float diferencaJogador =
                limitesJogador.left + limitesJogador.width * 0.5f -
                (posicao.x + limitesInimigo.width * 0.5f);
            const float diferencaVertical =
                std::abs(limitesJogador.top - limitesInimigo.top);
            perseguindo =
                std::abs(diferencaJogador) <= ALCANCE_INIMIGO_MASK &&
                diferencaVertical <= 3.0f * TAMANHO_TILE;

            if (perseguindo)
            {
                direcaoHorizontal = diferencaJogador < 0.0f ? -1.0f : 1.0f;
                inimigo.olhandoParaEsquerda = direcaoHorizontal < 0.0f;
                velocidadeHorizontal =
                    std::abs(diferencaJogador) > DISTANCIA_PARADA_INIMIGO
                        ? 100.0f
                        : 0.0f;
            }
            else if (posicao.x < inimigo.limiteEsquerda)
            {
                direcaoHorizontal = 1.0f;
                inimigo.olhandoParaEsquerda = false;
            }
            else if (posicao.x > inimigo.limiteDireita)
            {
                direcaoHorizontal = -1.0f;
                inimigo.olhandoParaEsquerda = true;
            }
        }

        if (velocidadeHorizontal > 0.0f)
        {
            const float proximaPosicaoX =
                posicao.x + direcaoHorizontal * velocidadeHorizontal * tempoQuadro;
            const sf::FloatRect limitesSprite =
                inimigo.sprite.getGlobalBounds();
            const float baseInimigo = posicao.y + limitesSprite.height;
            const float centroProximo =
                proximaPosicaoX + limitesSprite.width * 0.5f;
            bool temChao = false;
            for (std::size_t solidIndex = 0;
                 solidIndex < solidosEstaticos_.size();
                 ++solidIndex)
            {
                const sf::FloatRect& solido = solidosEstaticos_[solidIndex];
                if (std::abs(solido.top - baseInimigo) <= 2.0f &&
                    centroProximo >= solido.left &&
                    centroProximo <= solido.left + solido.width)
                {
                    temChao = true;
                    break;
                }
            }
            for (std::size_t platformIndex = 0;
                 !temChao && platformIndex < plataformasAereas_.size();
                 ++platformIndex)
            {
                const sf::FloatRect& plataforma =
                    plataformasAereas_[platformIndex];
                if (std::abs(plataforma.top - baseInimigo) <= 2.0f &&
                    centroProximo >= plataforma.left &&
                    centroProximo <= plataforma.left + plataforma.width)
                {
                    temChao = true;
                }
            }

            const sf::FloatRect hitboxAtual =
                limitesDeColisao(inimigo.sprite);
            const sf::FloatRect hitboxPrevista(
                hitboxAtual.left + proximaPosicaoX - posicao.x,
                hitboxAtual.top +
                    posicao.y - inimigo.sprite.getPosition().y,
                hitboxAtual.width,
                hitboxAtual.height
            );
            bool bloqueadoPorPerigo = false;
            for (std::size_t perigoIndex = 0;
                 perigoIndex < perigos_.size();
                 ++perigoIndex)
            {
                if (hitboxPrevista.intersects(perigos_[perigoIndex].limites))
                {
                    bloqueadoPorPerigo = true;
                    break;
                }
            }

            podeMover = temChao && !bloqueadoPorPerigo;
            if (podeMover)
            {
                posicao.x = proximaPosicaoX;
            }
            else if (!inimigo.boss && !perseguindo)
            {
                inimigo.olhandoParaEsquerda = !inimigo.olhandoParaEsquerda;
            }
        }
        inimigo.sprite.setPosition(posicao);

        const bool correndo =
            velocidadeHorizontal > 0.0f &&
            podeMover;
        const unsigned int quantidadeQuadros = correndo ? 12 : 11;
        inimigo.tempoAnimacao += tempoQuadro;
        while (inimigo.tempoAnimacao >= 0.09f)
        {
            inimigo.tempoAnimacao -= 0.09f;
            inimigo.quadro = (inimigo.quadro + 1) % quantidadeQuadros;
        }
        inimigo.sprite.setTexture(
            correndo
                ? texturasInimigosCorrendo_[inimigo.tipo]
                : texturasInimigosParados_[inimigo.tipo]
        );
        inimigo.quadro %= quantidadeQuadros;
        const int quadroX = static_cast<int>(inimigo.quadro) * 32;
        inimigo.sprite.setTextureRect(
            inimigo.olhandoParaEsquerda
                ? sf::IntRect(quadroX + 32, 0, -32, 32)
                : sf::IntRect(quadroX, 0, 32, 32)
        );
    }
}

void Fase1::atualizarShurikens(float tempoQuadro)
{
    for (std::size_t rangeIndex = 0; rangeIndex < 12; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        if (!shuriken.ativo)
        {
            continue;
        }

        const sf::FloatRect limitesAnteriores =
            shuriken.sprite.getGlobalBounds();
        sf::Vector2f posicao = shuriken.sprite.getPosition();
        posicao.x += shuriken.velocidadeX * tempoQuadro;
        posicao.y += shuriken.velocidadeY * tempoQuadro;
        shuriken.sprite.setPosition(posicao);

        shuriken.tempoAnimacao += tempoQuadro;
        while (shuriken.tempoAnimacao >= 0.06f)
        {
            shuriken.tempoAnimacao -= 0.06f;
            shuriken.quadro = (shuriken.quadro + 1) % 8;
            shuriken.sprite.setTextureRect(
                sf::IntRect(
                    static_cast<int>(shuriken.quadro) * 32,
                    0,
                    32,
                    32
                )
            );
        }

        const sf::FloatRect limitesAtuais =
            shuriken.sprite.getGlobalBounds();
        const float esquerda =
            std::min(limitesAnteriores.left, limitesAtuais.left);
        const float topo =
            std::min(limitesAnteriores.top, limitesAtuais.top);
        const float direita =
            std::max(
                limitesAnteriores.left + limitesAnteriores.width,
                limitesAtuais.left + limitesAtuais.width
            );
        const float base =
            std::max(
                limitesAnteriores.top + limitesAnteriores.height,
                limitesAtuais.top + limitesAtuais.height
            );
        const sf::FloatRect areaPercorrida(
            esquerda,
            topo,
            direita - esquerda,
            base - topo
        );

        if (posicao.x < -32.0f || posicao.x > larguraNivel_ + 32.0f ||
            posicao.y < -32.0f ||
            posicao.y > ALTURA_NIVEL_TILES * TAMANHO_TILE + 32.0f)
        {
            shuriken.ativo = false;
            continue;
        }

        if (!shuriken.doJogador)
        {
            if (GC_.verificarColisao(areaPercorrida, sapoNinja_.getLimites()))
            {
                shuriken.ativo = false;
                receberDano();
            }
            continue;
        }

        for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
        {
            Caixa& caixa = caixas_[rangeIndex];
            if (caixa.ativa &&
                !caixa.quebrando &&
                GC_.verificarColisao(
                    areaPercorrida,
                    caixa.sprite.getGlobalBounds()
                ))
            {
                quebrarCaixa(caixa);
                shuriken.ativo = false;
                break;
            }
        }
        if (shuriken.ativo)
        {
            for (std::size_t enemyIndex = 0;
                 enemyIndex < inimigos_.size();
                 ++enemyIndex)
            {
                Inimigo& inimigo = inimigos_[enemyIndex];
                if (!inimigo.ativo ||
                    (inimigo.fase != 0 && inimigo.fase != faseSelecionada_) ||
                    !GC_.verificarColisao(
                        areaPercorrida,
                        limitesDeColisao(inimigo.sprite)
                    ))
                {
                    continue;
                }

                --inimigo.vidas;
                if (inimigo.vidas == 0)
                {
                    inimigo.ativo = false;
                    sapoNinja_.adicionarPontos(inimigo.boss ? 500 : 100);
                }
                shuriken.ativo = false;
                break;
            }
        }
    }
}

void Fase1::atualizarVistaInterface()
{
    const unsigned int larguraJanela =
        gerenciadorGrafico_.getLarguraJanela();
    const unsigned int alturaJanela =
        gerenciadorGrafico_.getAlturaJanela();
    if (larguraJanela == 0 || alturaJanela == 0)
    {
        return;
    }

    const float proporcaoJanela =
        static_cast<float>(larguraJanela) / alturaJanela;
    const float proporcaoInterface =
        LARGURA_INTERFACE / ALTURA_INTERFACE;
    sf::FloatRect viewport(0.0f, 0.0f, 1.0f, 1.0f);
    if (proporcaoJanela > proporcaoInterface)
    {
        viewport.width = proporcaoInterface / proporcaoJanela;
        viewport.left = (1.0f - viewport.width) * 0.5f;
    }
    else
    {
        viewport.height = proporcaoJanela / proporcaoInterface;
        viewport.top = (1.0f - viewport.height) * 0.5f;
    }

    vistaInterface_.reset(
        sf::FloatRect(0.0f, 0.0f, LARGURA_INTERFACE, ALTURA_INTERFACE)
    );
    vistaInterface_.setViewport(viewport);
    vistaMundo_.setViewport(viewport);
}

void Fase1::atualizarCamera()
{
    atualizarVistaInterface();
    const float centroJogador =
        sapoNinja_.getLimites().left +
        sapoNinja_.getLimites().width * 0.5f;
    cameraX_ = std::max(
        0.0f,
        std::min(
            centroJogador - LARGURA_INTERFACE * 0.4f,
            larguraNivel_ - LARGURA_INTERFACE
        )
    );
    vistaMundo_.reset(
        sf::FloatRect(
            cameraX_,
            0.0f,
            LARGURA_INTERFACE,
            ALTURA_INTERFACE
        )
    );
    vistaMundo_.setViewport(vistaInterface_.getViewport());
}

void Fase1::dispararShuriken()
{
    for (std::size_t rangeIndex = 0; rangeIndex < 6; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        if (shuriken.ativo)
        {
            continue;
        }

        const sf::FloatRect limitesSapo = sapoNinja_.getLimites();
        const bool olhandoParaEsquerda =
            sapoNinja_.olhandoParaEsquerda();
        shuriken.ativo = true;
        shuriken.velocidadeX = olhandoParaEsquerda ? -620.0f : 620.0f;
        shuriken.velocidadeY = 0.0f;
        shuriken.doJogador = true;
        shuriken.quadro = 0;
        shuriken.tempoAnimacao = 0.0f;
        shuriken.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
        shuriken.sprite.setRotation(0.0f);
        shuriken.sprite.setPosition(
            limitesSapo.left +
                (olhandoParaEsquerda ? -8.0f : limitesSapo.width + 8.0f),
            limitesSapo.top + limitesSapo.height * 0.48f
        );
        tempoDesdeDisparo_ = 0.0f;
        return;
    }
}

void Fase1::quebrarCaixa(Caixa& caixa)
{
    caixa.quebrando = true;
    caixa.quadro = 0;
    caixa.tempoAnimacao = 0.0f;
    caixa.sprite.setTexture(texturasQuebraCaixas_[caixa.tipo], true);
    caixa.sprite.setTextureRect(sf::IntRect(0, 0, 28, 24));
    sapoNinja_.adicionarPontos(100);
}

void Fase1::receberDano()
{
    if (tempoInvulneravel_ > 0.0f || estado_ != Jogando)
    {
        return;
    }

    sapoNinja_.receberDano();
    if (sapoNinja_.getVidas() == 0)
    {
        estado_ = GameOver;
        return;
    }

    sapoNinja_.reiniciar(pontoCheckpoint_.x, pontoCheckpoint_.y);
    tempoInvulneravel_ = 1.5f;
}

void Fase1::atualizarNomeJogador()
{
    if (gerenciadorGrafico_.consumirPressionamentoTecla(
            sf::Keyboard::BackSpace
        ))
    {
        if (!nomeJogador_.empty())
        {
            nomeJogador_.resize(nomeJogador_.size() - 1);
        }
        return;
    }

    if (nomeJogador_.size() >= 12)
    {
        return;
    }

    const sf::Keyboard::Key letras[] = {
        sf::Keyboard::A, sf::Keyboard::B, sf::Keyboard::C,
        sf::Keyboard::D, sf::Keyboard::E, sf::Keyboard::F,
        sf::Keyboard::G, sf::Keyboard::H, sf::Keyboard::I,
        sf::Keyboard::J, sf::Keyboard::K, sf::Keyboard::L,
        sf::Keyboard::M, sf::Keyboard::N, sf::Keyboard::O,
        sf::Keyboard::P, sf::Keyboard::Q, sf::Keyboard::R,
        sf::Keyboard::S, sf::Keyboard::T, sf::Keyboard::U,
        sf::Keyboard::V, sf::Keyboard::W, sf::Keyboard::X,
        sf::Keyboard::Y, sf::Keyboard::Z
    };
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (gerenciadorGrafico_.consumirPressionamentoTecla(letras[i]))
        {
            nomeJogador_.push_back(static_cast<char>('A' + i));
        }
    }
}

void Fase1::atualizarRanking()
{
    persistencia_.carregarRanking(ranking_);
}

bool Fase1::salvarJogo()
{
    Gerenciadores::EstadoJogo estado;
    estado.nomeJogador = nomeJogador_.empty() ? "JOGADOR" : nomeJogador_;
    estado.fase = faseSelecionada_;
    estado.vidas = static_cast<unsigned int>(sapoNinja_.getVidas());
    estado.pontos = sapoNinja_.getPontos();
    estado.frutasColetadas = frutasColetadas_;
    estado.checkpointAtivo = checkpointAtivo_;
    estado.jogadorX = sapoNinja_.getPosicao().x;
    estado.jogadorY = sapoNinja_.getPosicao().y;
    estado.checkpointX = pontoCheckpoint_.x;
    estado.checkpointY = pontoCheckpoint_.y;

    for (std::size_t i = 0; i < caixas_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "caixa";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = caixas_[i].sprite.getPosition().x;
        objeto.y = caixas_[i].sprite.getPosition().y;
        objeto.ativo = caixas_[i].ativa;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < frutas_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "fruta";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = frutas_[i].sprite.getPosition().x;
        objeto.y = frutas_[i].sprite.getPosition().y;
        objeto.ativo = frutas_[i].ativa;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < perigos_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "perigo";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = perigos_[i].sprite.getPosition().x;
        objeto.y = perigos_[i].sprite.getPosition().y;
        objeto.tempo = perigos_[i].tempoBalanco;
        objeto.ativo = true;
        estado.objetos.push_back(objeto);
    }

    return persistencia_.salvarJogo(estado);
}

bool Fase1::carregarJogo()
{
    Gerenciadores::EstadoJogo estado;
    if (!persistencia_.carregarJogo(estado))
    {
        return false;
    }

    nomeJogador_ = estado.nomeJogador.empty() ? "JOGADOR" : estado.nomeJogador;
    faseSelecionada_ = estado.fase == 2 ? 2 : 1;
    construirFase();
    reiniciarFase();
    sapoNinja_.setVidas(static_cast<int>(estado.vidas));
    sapoNinja_.setPontos(estado.pontos);
    frutasColetadas_ = estado.frutasColetadas;
    checkpointAtivo_ = estado.checkpointAtivo;
    pontoCheckpoint_ = sf::Vector2f(estado.checkpointX, estado.checkpointY);
    sapoNinja_.reiniciar(estado.jogadorX, estado.jogadorY);
    tempoInvulneravel_ = 0.0f;

    for (std::size_t i = 0; i < estado.objetos.size(); ++i)
    {
        const Gerenciadores::PosicaoObjeto& objeto = estado.objetos[i];
        if (objeto.tipo == "caixa" && objeto.indice < caixas_.size())
        {
            Caixa& caixa = caixas_[objeto.indice];
            caixa.ativa = objeto.ativo;
            caixa.quebrando = false;
            caixa.sprite.setPosition(objeto.x, objeto.y);
        }
        else if (objeto.tipo == "fruta" && objeto.indice < frutas_.size())
        {
            Fruta& fruta = frutas_[objeto.indice];
            fruta.ativa = objeto.ativo;
            fruta.sprite.setPosition(objeto.x, objeto.y);
        }
        else if (objeto.tipo == "perigo" && objeto.indice < perigos_.size())
        {
            Perigo& perigo = perigos_[objeto.indice];
            perigo.tempoBalanco = objeto.tempo;
            perigo.sprite.setPosition(objeto.x, objeto.y);
            const sf::FloatRect limites = perigo.sprite.getGlobalBounds();
            const float margemX = limites.width * 0.16f;
            const float margemY = limites.height * 0.14f;
            perigo.limites = sf::FloatRect(
                limites.left + margemX,
                limites.top + margemY,
                limites.width - 2.0f * margemX,
                limites.height - 2.0f * margemY
            );
        }
    }

    if (checkpointAtivo_)
    {
        checkpoint_.setTexture(texturaCheckpointAtivo_, true);
        checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    }
    atualizarCamera();
    return true;
}

void Fase1::desenharMundo()
{
    gerenciadorGrafico_.aplicarVista(vistaMundo_);

    const int deslocamentoFundo =
        static_cast<int>(cameraX_ * 0.2f);
    fundo_.setTextureRect(
        sf::IntRect(
            deslocamentoFundo,
            0,
            static_cast<int>(LARGURA_INTERFACE),
            static_cast<int>(ALTURA_INTERFACE)
        )
    );
    fundo_.setPosition(cameraX_, 0.0f);
    gerenciadorGrafico_.desenhar(fundo_);

    for (std::size_t rangeIndex = 0; rangeIndex < tiles_.size(); ++rangeIndex)
    {
        const sf::Sprite& tile = tiles_[rangeIndex];
        gerenciadorGrafico_.desenhar(tile);
    }
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        const PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        if (plataforma.fase != faseSelecionada_)
        {
            continue;
        }
        gerenciadorGrafico_.desenhar(plataforma.sprite);
    }
    gerenciadorGrafico_.desenhar(inicio_);
    gerenciadorGrafico_.desenhar(checkpoint_);
    gerenciadorGrafico_.desenhar(saida_);

    for (std::size_t rangeIndex = 0; rangeIndex < perigos_.size(); ++rangeIndex)
    {
        const Perigo& perigo = perigos_[rangeIndex];
        if (perigo.balanca)
        {
            const sf::FloatRect limites = perigo.sprite.getGlobalBounds();
            sf::VertexArray corrente(sf::Lines, 2);
            corrente[0].position = perigo.ancora;
            corrente[0].color = sf::Color(96, 93, 104);
            corrente[1].position = sf::Vector2f(
                limites.left + limites.width * 0.5f,
                limites.top + limites.height * 0.5f
            );
            corrente[1].color = sf::Color(96, 93, 104);
            gerenciadorGrafico_.desenhar(corrente);
        }
        gerenciadorGrafico_.desenhar(perigo.sprite);
    }
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        const Fruta& fruta = frutas_[rangeIndex];
        if (fruta.ativa)
        {
            gerenciadorGrafico_.desenhar(fruta.sprite);
        }
    }
    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        const Caixa& caixa = caixas_[rangeIndex];
        if (caixa.ativa)
        {
            gerenciadorGrafico_.desenhar(caixa.sprite);
        }
    }
    for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
    {
        const Inimigo& inimigo = inimigos_[rangeIndex];
        if (!inimigo.ativo ||
            (inimigo.fase != 0 && inimigo.fase != faseSelecionada_))
        {
            continue;
        }
        gerenciadorGrafico_.desenhar(inimigo.sprite);
        if (inimigo.boss || inimigo.tipo == INIMIGO_MASK)
        {
            const sf::FloatRect limites = inimigo.sprite.getGlobalBounds();
            const float larguraBarra = inimigo.boss ? 72.0f : 36.0f;
            const float alturaBarra = inimigo.boss ? 8.0f : 5.0f;
            const float deslocamentoBarra = inimigo.boss ? 6.0f : 2.0f;
            sf::RectangleShape barraFundo(
                sf::Vector2f(
                    larguraBarra + deslocamentoBarra * 2.0f,
                    alturaBarra
                )
            );
            barraFundo.setPosition(
                limites.left - deslocamentoBarra,
                limites.top - (inimigo.boss ? 16.0f : 10.0f)
            );
            barraFundo.setFillColor(sf::Color(30, 20, 32));
            gerenciadorGrafico_.desenhar(barraFundo);

            sf::RectangleShape barraVida(
                sf::Vector2f(
                    larguraBarra * inimigo.vidas / inimigo.vidasMaximas,
                    inimigo.boss ? 4.0f : 3.0f
                )
            );
            barraVida.setPosition(
                limites.left,
                limites.top - (inimigo.boss ? 14.0f : 9.0f)
            );
            barraVida.setFillColor(
                inimigo.boss
                    ? (inimigo.tipo == INIMIGO_ROSA
                           ? sf::Color(255, 104, 183)
                           : sf::Color(85, 172, 255))
                    : sf::Color(235, 70, 70)
            );
            gerenciadorGrafico_.desenhar(barraVida);
        }
    }
    for (std::size_t rangeIndex = 0; rangeIndex < 12; ++rangeIndex)
    {
        const Shuriken& shuriken = shurikens_[rangeIndex];
        if (shuriken.ativo)
        {
            gerenciadorGrafico_.desenhar(shuriken.sprite);
        }
    }

    const bool mostrarSapo =
        tempoInvulneravel_ <= 0.0f ||
        static_cast<unsigned int>(tempoInvulneravel_ * 12.0f) % 2 == 0;
    if (mostrarSapo)
    {
        gerenciadorGrafico_.desenharEnte(&sapoNinja_);
    }
    gerenciadorGrafico_.restaurarVistaPadrao();
}

void Fase1::desenharHud()
{
    barraHud_.setSize(
        sf::Vector2f(
            LARGURA_INTERFACE,
            44.0f
        )
    );
    barraHud_.setPosition(0.0f, 0.0f);
    gerenciadorGrafico_.desenhar(barraHud_);

    desenharTexto(
        faseSelecionada_ == 1
            ? "FASE 1 BOSQUE VERDE"
            : "FASE 2 BOSQUE NOTURNO",
        16.0f,
        11.0f,
        1.5f,
        sf::Color::White
    );
    desenharTexto(
        "FRUTAS " + numeroComoTexto(frutasColetadas_) +
            " DE " + numeroComoTexto(static_cast<unsigned int>(frutas_.size())),
        285.0f,
        11.0f,
        1.5f,
        sf::Color::White
    );
    desenharTexto(
        "PONTOS " + numeroComZeros(
            static_cast<unsigned int>(sapoNinja_.getPontos()),
            3
        ),
        500.0f,
        11.0f,
        1.5f,
        sf::Color::White
    );
    desenharTexto(
        "NOME " + nomeJogador_,
        16.0f,
        30.0f,
        1.0f,
        sf::Color(220, 230, 235)
    );
    desenharTexto(
        "VIDAS " + numeroComoTexto(
            static_cast<unsigned int>(sapoNinja_.getVidas())
        ),
        830.0f,
        11.0f,
        1.5f,
        sf::Color::White
    );

    bool bossAtivo = false;
    for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
    {
        const Inimigo& inimigo = inimigos_[rangeIndex];
        if (inimigo.boss &&
            inimigo.fase == faseSelecionada_ &&
            inimigo.ativo)
        {
            bossAtivo = true;
            break;
        }
    }
    if (bossAtivo &&
        GC_.verificarColisao(
            sapoNinja_.getLimites(),
            saida_.getGlobalBounds()
        ))
    {
        desenharTextoCentralizado(
            "DERROTE O BOSS PARA SAIR",
            490.0f,
            1.5f,
            sf::Color(255, 220, 130)
        );
    }
}

void Fase1::desenharOverlay(
    const std::string& titulo,
    const std::string& linha1,
    const std::string& linha2
)
{
    sf::RectangleShape fundoOverlay(
        sf::Vector2f(
            LARGURA_INTERFACE,
            ALTURA_INTERFACE
        )
    );
    fundoOverlay.setFillColor(sf::Color(11, 19, 23, 205));
    gerenciadorGrafico_.desenhar(fundoOverlay);

    desenharTextoCentralizado(
        titulo,
        142.0f,
        4.0f,
        sf::Color(246, 245, 220)
    );
    desenharTextoCentralizado(
        linha1,
        230.0f,
        2.0f,
        sf::Color(192, 230, 159)
    );
    desenharTextoCentralizado(
        linha2,
        278.0f,
        2.0f,
        sf::Color::White
    );
}

void Fase1::desenharTexto(
    const std::string& texto,
    float x,
    float y,
    float escala,
    const sf::Color& cor
)
{
    float posicaoX = x;
    for (std::size_t rangeIndex = 0; rangeIndex < texto.size(); ++rangeIndex)
    {
        char caractere = texto[rangeIndex];
        if (caractere == ' ')
        {
            posicaoX += 8.0f * escala;
            continue;
        }

        int indice = -1;
        if (caractere >= 'A' && caractere <= 'Z')
        {
            indice = caractere - 'A';
        }
        else if (caractere >= '0' && caractere <= '9')
        {
            indice = 30 + caractere - '0';
        }
        if (indice < 0)
        {
            posicaoX += 8.0f * escala;
            continue;
        }

        sf::Sprite glifo;
        glifo.setTexture(texturaFonte_);
        glifo.setTextureRect(
            sf::IntRect((indice % 10) * 8, (indice / 10) * 10, 8, 10)
        );
        glifo.setScale(escala, escala);
        glifo.setPosition(posicaoX, y);
        glifo.setColor(cor);
        gerenciadorGrafico_.desenhar(glifo);
        posicaoX += 8.0f * escala;
    }
}

void Fase1::desenharTextoCentralizado(
    const std::string& texto,
    float y,
    float escala,
    const sf::Color& cor
)
{
    const float largura =
        static_cast<float>(texto.size()) * 8.0f * escala;
    const float x =
        (LARGURA_INTERFACE - largura) / 2.0f;
    desenharTexto(texto, x, y, escala, cor);
}

void Fase1::desenhar()
{
    atualizarVistaInterface();
    if (estado_ == MenuPrincipal ||
        estado_ == SelecaoFase ||
        estado_ == Ranking)
    {
        gerenciadorGrafico_.aplicarVista(vistaInterface_);
        fundo_.setTextureRect(
            sf::IntRect(
                0,
                0,
                static_cast<int>(LARGURA_INTERFACE),
                static_cast<int>(ALTURA_INTERFACE)
            )
        );
        fundo_.setPosition(0.0f, 0.0f);
        gerenciadorGrafico_.desenhar(fundo_);
        sf::RectangleShape faixa(
            sf::Vector2f(
                LARGURA_INTERFACE,
                ALTURA_INTERFACE
            )
        );
        faixa.setFillColor(sf::Color(11, 19, 23, 150));
        gerenciadorGrafico_.desenhar(faixa);
        if (estado_ == MenuPrincipal)
        {
            desenharTextoCentralizado(
                "NINJA FROG",
                145.0f,
                5.0f,
                sf::Color(246, 245, 220)
            );
            gerenciadorGrafico_.desenhar(botaoJogar_);
            desenharTextoCentralizado(
                "ENTER OU CLIQUE PARA JOGAR",
                405.0f,
                1.5f,
                sf::Color(192, 230, 159)
            );
            desenharTextoCentralizado(
                "3 RANKING  |  NOME: " + nomeJogador_,
                435.0f,
                1.3f,
                sf::Color::White
            );
        }
        else if (estado_ == SelecaoFase)
        {
            desenharTextoCentralizado(
                "ESCOLHA A FASE",
                125.0f,
                3.5f,
                sf::Color(246, 245, 220)
            );
            desenharTextoCentralizado(
                "1 FASE 1 BOSQUE VERDE",
                235.0f,
                2.0f,
                sf::Color(192, 230, 159)
            );
            desenharTextoCentralizado(
                "2 FASE 2 BOSQUE NOTURNO",
                295.0f,
                2.0f,
                sf::Color(192, 230, 159)
            );
            desenharTextoCentralizado(
                "PRESSIONE 1 OU 2 PARA JOGAR",
                385.0f,
                1.5f,
                sf::Color::White
            );
            desenharTextoCentralizado(
                "ESC VOLTA AO MENU",
                425.0f,
                1.5f,
                sf::Color::White
            );
        }
        else
        {
            desenharTextoCentralizado(
                "RANKING",
                115.0f,
                3.5f,
                sf::Color(246, 245, 220)
            );
            if (ranking_.empty())
            {
                desenharTextoCentralizado(
                    "SEM PONTUACOES",
                    220.0f,
                    1.8f,
                    sf::Color::White
                );
            }
            else
            {
                for (std::size_t i = 0; i < ranking_.size(); ++i)
                {
                    const std::string linha =
                        numeroComoTexto(static_cast<unsigned int>(i + 1)) +
                        " " + ranking_[i].nome + " " +
                        numeroComZeros(
                            static_cast<unsigned int>(
                                ranking_[i].pontos > 0 ? ranking_[i].pontos : 0
                            ),
                            4
                        );
                    desenharTextoCentralizado(
                        linha,
                        170.0f + 32.0f * static_cast<float>(i),
                        1.7f,
                        sf::Color(192, 230, 159)
                    );
                }
            }
            desenharTextoCentralizado(
                "ENTER OU ESC VOLTA",
                450.0f,
                1.5f,
                sf::Color::White
            );
        }
        gerenciadorGrafico_.restaurarVistaPadrao();
        return;
    }

    desenharMundo();
    gerenciadorGrafico_.aplicarVista(vistaInterface_);
    desenharHud();

    if (estado_ == Introducao)
    {
        desenharOverlay(
            "NINJA FROG",
            faseSelecionada_ == 1
                ? "FASE 1 BOSQUE VERDE"
                : "FASE 2 BOSQUE NOTURNO",
            "ENTER PARA JOGAR"
        );
        gerenciadorGrafico_.desenhar(botaoJogar_);
        desenharTextoCentralizado(
            "AD MOVER  ESPACO PULO DUPLO",
            405.0f,
            1.4f,
            sf::Color::White
        );
        desenharTextoCentralizado(
            "F ATIRA SHURIKEN",
            435.0f,
            1.4f,
            sf::Color(192, 230, 159)
        );
    }
    else if (estado_ == Pausada)
    {
        desenharOverlay(
            "PAUSADO",
            mensagemStatus_.empty()
                ? "ESC CONTINUA  S SALVA  M MENU PRINCIPAL"
                : mensagemStatus_,
            "L CARREGA  R REINICIA"
        );
    }
    else if (estado_ == Concluida)
    {
        desenharOverlay(
            "FASE COMPLETA",
            "FRUTAS " + numeroComoTexto(frutasColetadas_) +
                " DE " + numeroComoTexto(
                    static_cast<unsigned int>(frutas_.size())
                ),
            faseSelecionada_ == 1
                ? "ENTER PROXIMA FASE"
                : "ENTER NOVA PARTIDA"
        );
    }
    else if (estado_ == GameOver)
    {
        desenharOverlay(
            "FIM DE JOGO",
            "PONTOS " + numeroComZeros(
                static_cast<unsigned int>(sapoNinja_.getPontos()),
                3
            ),
            mensagemStatus_.empty()
                ? "ENTER TENTAR DE NOVO"
                : mensagemStatus_
        );
    }
    gerenciadorGrafico_.restaurarVistaPadrao();
}
}
