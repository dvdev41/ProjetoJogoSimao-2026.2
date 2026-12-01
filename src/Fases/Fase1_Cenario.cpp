#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

    namespace
    {
        std::vector<float> sortearLocaisObrigatorios(
            const std::vector<float>& candidatas,
            unsigned int quantidade,
            float distanciaMinima,
            const std::vector<float>& ocupadas,
            std::mt19937& gerador
        )
        {
            std::vector<float> selecionadas;
            if (!sortearPosicoes(
                    candidatas,
                    quantidade,
                    distanciaMinima,
                    ocupadas,
                    gerador,
                    selecionadas
                ))
            {
                throw std::runtime_error(
                    "Nao ha posicoes suficientes para gerar a fase."
                );
            }
            return selecionadas;
        }
    }

void Fase1::construirFase()
{
    geradorAleatorio_.seed(sementeAleatoria_);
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

    construirGeometriaFase();

    pontoInicial_ = sf::Vector2f(
        2.0f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 64.0f
    );
    pontoCheckpoint_ = pontoInicial_;

    inicio_.setPosition(
        0.5f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 96.0f
    );
    const float colunaCheckpoint = faseSelecionada_ == 1 ? 41.0f : 42.0f;
    checkpoint_.setPosition(
        colunaCheckpoint * TAMANHO_TILE,
        obterAlturaSuperficie(
            (colunaCheckpoint + 1.0f) * TAMANHO_TILE
        ) - 96.0f
    );
    saida_.setPosition(
        84.0f * TAMANHO_TILE,
        LINHA_CHAO * TAMANHO_TILE - 96.0f
    );

    botaoJogar_.setPosition(
        (LARGURA_INTERFACE - botaoJogar_.getGlobalBounds().width) / 2.0f,
        335.0f
    );

    construirObjetosFase();
}

void Fase1::construirGeometriaFase()
{
    if (faseSelecionada_ == 1)
    {
        // Fase 1: um vao largo atravessado pela plataforma movel e degraus
        // de terreno menores nas laterais.
        adicionarChao(0, 12, LINHA_CHAO);
        adicionarChao(15, 30, LINHA_CHAO);
        adicionarChao(41, 47, LINHA_CHAO);
        adicionarChao(50, 66, LINHA_CHAO);
        adicionarChao(69, LARGURA_NIVEL_TILES, LINHA_CHAO);

        adicionarPlataforma(3, 7, 7);
        adicionarPlataforma(11, 15, 7);
        adicionarPlataforma(18, 23, 7);
        adicionarPlataforma(24, 29, 6);
        adicionarPlataforma(47, 52, 7);
        adicionarPlataforma(55, 60, 6);
        adicionarPlataforma(62, 67, 8);
        adicionarPlataformaMovel(
            1,
            30.0f * TAMANHO_TILE,
            9.0f * TAMANHO_TILE,
            9.0f * TAMANHO_TILE
        );
        adicionarPlataformasExtrasAleatorias();
    }
    else
    {
        // Fase 2: mais vertical, com blocos em degraus, corredores
        // estreitos e plataformas de destaque no lado direito.
        adicionarChao(0, 9, LINHA_CHAO);
        adicionarChao(12, 24, LINHA_CHAO);
        adicionarChao(27, 39, LINHA_CHAO);
        adicionarChao(42, 57, LINHA_CHAO);
        adicionarChao(66, 72, LINHA_CHAO);
        adicionarChao(75, LARGURA_NIVEL_TILES, LINHA_CHAO);

        adicionarPlataforma(4, 8, 7);
        adicionarPlataforma(9, 13, 6);
        adicionarPlataforma(16, 21, 6);
        adicionarPlataforma(23, 27, 8);
        adicionarPlataforma(29, 34, 6);
        adicionarPlataforma(36, 41, 8);
        adicionarPlataforma(44, 49, 7);
        adicionarPlataforma(79, 84, 7);
        const float centroPlataformasX =
            0.5f * (57.0f + 66.0f) * TAMANHO_TILE;
        adicionarPlataformaCircular(
            2,
            centroPlataformasX,
            270.0f,
            168.0f,
            1.5f * PI
        );
        adicionarPlataformasExtrasAleatorias();
    }
}

void Fase1::adicionarPlataformasExtrasAleatorias()
{
    struct CandidataPlataforma
    {
        unsigned int inicio;
        unsigned int fim;
        unsigned int linha;
    };

    std::vector<CandidataPlataforma> candidatas;
    if (faseSelecionada_ == 1)
    {
        const CandidataPlataforma opcoes[] = {
            {8, 10, 8},
            {31, 34, 8},
            {36, 39, 7},
            {43, 46, 8},
            {70, 73, 8}
        };
        candidatas.assign(opcoes, opcoes + 5);
    }
    else
    {
        const CandidataPlataforma opcoes[] = {
            {51, 54, 8},
            {58, 61, 7},
            {66, 69, 8},
            {72, 75, 7}
        };
        candidatas.assign(opcoes, opcoes + 4);
    }

    std::shuffle(
        candidatas.begin(),
        candidatas.end(),
        geradorAleatorio_
    );
    const unsigned int quantidade = sortearQuantidade(
        geradorAleatorio_,
        3,
        static_cast<unsigned int>(candidatas.size())
    );
    for (unsigned int i = 0; i < quantidade; ++i)
    {
        adicionarPlataforma(
            candidatas[i].inicio,
            candidatas[i].fim,
            candidatas[i].linha
        );
    }
}

void Fase1::construirObjetosFase()
{
    if (faseSelecionada_ == 1)
    {
        adicionarFruta(3, 6, 2);
        adicionarFruta(12, 6, 0);
        adicionarFruta(20, 6, 6);
        adicionarFruta(26, 5, 1);
        adicionarFruta(34, 7, 3);
        adicionarFruta(47, 6, 4);
        adicionarFruta(49, 6, 5);
        adicionarFruta(57, 5, 7);
        adicionarFruta(64, 7, 2);
        adicionarFruta(65, 7, 0);
        adicionarFruta(69, 9, 6);

        std::vector<float> posicoesOcupadas;
        posicoesOcupadas.push_back(pontoInicial_.x);
        posicoesOcupadas.push_back(checkpoint_.getPosition().x);
        posicoesOcupadas.push_back(saida_.getPosition().x);

        std::vector<float> candidatasCaixas;
        adicionarCandidatosDeColuna(candidatasCaixas, 8, 12);
        adicionarCandidatosDeColuna(candidatasCaixas, 16, 30);
        adicionarCandidatosDeColuna(candidatasCaixas, 41, 47);
        adicionarCandidatosDeColuna(candidatasCaixas, 50, 66);
        const unsigned int quantidadeCaixas =
            sortearQuantidade(geradorAleatorio_, 3, 5);
        const std::vector<float> posicoesCaixas = sortearLocaisObrigatorios(
            candidatasCaixas,
            quantidadeCaixas,
            2.5f * TAMANHO_TILE,
            posicoesOcupadas,
            geradorAleatorio_
        );
        for (std::size_t i = 0; i < posicoesCaixas.size(); ++i)
        {
            adicionarCaixa(
                posicoesCaixas[i] / TAMANHO_TILE,
                LINHA_CHAO,
                sortearQuantidade(geradorAleatorio_, 0, 2)
            );
            posicoesOcupadas.push_back(posicoesCaixas[i]);
        }

        std::vector<float> candidatasMask;
        adicionarCandidatosDeColuna(candidatasMask, 16, 30);
        adicionarCandidatosDeColuna(candidatasMask, 41, 47);
        adicionarCandidatosDeColuna(candidatasMask, 50, 66);
        const unsigned int quantidadeMask =
            sortearQuantidade(geradorAleatorio_, 3, 5);
        const std::vector<float> posicoesMask = sortearLocaisObrigatorios(
            candidatasMask,
            quantidadeMask,
            2.5f * TAMANHO_TILE,
            posicoesOcupadas,
            geradorAleatorio_
        );
        for (std::size_t i = 0; i < posicoesMask.size(); ++i)
        {
            adicionarInimigo(INIMIGO_MASK, 0, posicoesMask[i], false);
            posicoesOcupadas.push_back(posicoesMask[i]);
        }

        std::vector<float> candidatasChefes;
        adicionarCandidatosDeColuna(candidatasChefes, 73, 83);
        const unsigned int quantidadeChefes =
            sortearQuantidade(geradorAleatorio_, 3, 4);
        const std::vector<float> posicoesChefes = sortearLocaisObrigatorios(
            candidatasChefes,
            quantidadeChefes,
            1.5f * TAMANHO_TILE,
            posicoesOcupadas,
            geradorAleatorio_
        );
        for (std::size_t i = 0; i < posicoesChefes.size(); ++i)
        {
            adicionarInimigo(
                INIMIGO_ROSA,
                1,
                posicoesChefes[i],
                true
            );
            posicoesOcupadas.push_back(posicoesChefes[i]);
            if (i > 0)
            {
                inimigos_.back()->aguardandoChefeAnterior = true;
                inimigos_.back()->ativo = false;
            }
        }
        inimigos_.back()->limiteEsquerda = 73.0f * TAMANHO_TILE;
        inimigos_.back()->limiteDireita =
            saida_.getPosition().x -
            inimigos_.back()->sprite.getGlobalBounds().width;
        std::vector<float> posicoesPerigos;
        posicoesPerigos.push_back(pontoInicial_.x);
        posicoesPerigos.push_back(checkpoint_.getPosition().x);
        posicoesPerigos.push_back(saida_.getPosition().x);
        adicionarPerigosAleatorios(
            FogoAleatorio,
            posicoesOcupadas,
            posicoesPerigos
        );
        adicionarPerigosAleatorios(
            EspinhosAleatorios,
            posicoesOcupadas,
            posicoesPerigos
        );
    }
    else
    {
        adicionarFruta(4, 6, 4);
        adicionarFruta(10, 5, 1);
        adicionarFruta(17, 5, 3);
        adicionarFruta(24, 7, 7);
        adicionarFruta(31, 4, 5);
        adicionarFruta(38, 7, 0);
        adicionarFruta(46, 6, 2);
        adicionarFruta(53, 9, 6);
        adicionarFruta(61, 7, 1);
        adicionarFruta(72, 7, 4);
        adicionarFruta(80, 6, 3);

        std::vector<float> posicoesOcupadas;
        posicoesOcupadas.push_back(pontoInicial_.x);
        posicoesOcupadas.push_back(checkpoint_.getPosition().x);
        posicoesOcupadas.push_back(saida_.getPosition().x);

        std::vector<float> candidatasMask;
        adicionarCandidatosDeColuna(candidatasMask, 13, 24);
        adicionarCandidatosDeColuna(candidatasMask, 27, 39);
        adicionarCandidatosDeColuna(candidatasMask, 42, 57);
        adicionarCandidatosDeColuna(candidatasMask, 66, 73);
        const unsigned int quantidadeMask =
            sortearQuantidade(geradorAleatorio_, 3, 5);
        const std::vector<float> posicoesMask = sortearLocaisObrigatorios(
            candidatasMask,
            quantidadeMask,
            1.5f * TAMANHO_TILE,
            posicoesOcupadas,
            geradorAleatorio_
        );
        for (std::size_t i = 0; i < posicoesMask.size(); ++i)
        {
            adicionarInimigo(
                INIMIGO_MASK,
                0,
                posicoesMask[i],
                false
            );
            posicoesOcupadas.push_back(posicoesMask[i]);
        }

        std::vector<float> candidatasChefes;
        adicionarCandidatosDeColuna(candidatasChefes, 76, 83);
        const unsigned int quantidadeChefes =
            sortearQuantidade(geradorAleatorio_, 3, 4);
        const std::vector<float> posicoesChefes = sortearLocaisObrigatorios(
            candidatasChefes,
            quantidadeChefes,
            1.5f * TAMANHO_TILE,
            posicoesOcupadas,
            geradorAleatorio_
        );
        for (std::size_t i = 0; i < posicoesChefes.size(); ++i)
        {
            adicionarInimigo(
                INIMIGO_AZUL,
                2,
                posicoesChefes[i],
                true
            );
            posicoesOcupadas.push_back(posicoesChefes[i]);
        }
        std::vector<float> posicoesPerigos;
        posicoesPerigos.push_back(pontoInicial_.x);
        posicoesPerigos.push_back(checkpoint_.getPosition().x);
        posicoesPerigos.push_back(saida_.getPosition().x);
        adicionarPerigosAleatorios(
            SerraAleatoria,
            posicoesOcupadas,
            posicoesPerigos
        );
        adicionarPerigosAleatorios(
            BolaEspinhosAleatoria,
            posicoesOcupadas,
            posicoesPerigos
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
    const float altura = TAMANHO_TILE;
    solidosEstaticos_.push_back(
        sf::FloatRect(x, y, largura, altura)
    );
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
    float coluna,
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
    const float x = coluna * TAMANHO_TILE;
    const sf::FloatRect limitesSprite = caixa.sprite.getGlobalBounds();
    const sf::FloatRect limitesVisiveis =
        limitesVisiveisCaixa(caixa.sprite);
    const float superficie = std::min(
        linha * TAMANHO_TILE,
        obterAlturaSuperficie(x + limitesSprite.width * 0.5f)
    );
    caixa.sprite.setPosition(
        x,
        superficie -
            (limitesVisiveis.top - limitesSprite.top) -
            limitesVisiveis.height
    );
    for (unsigned int i = 0; i < 3; ++i)
    {
        const float frutaX = x - 8.0f + i * 40.0f;
        const float frutaY = caixa.sprite.getPosition().y;
        adicionarFrutaNaPosicao(
            frutaX,
            frutaY,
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
    plataforma.velocidadeX = 120.0f;
    plataforma.tempoAnimacao = 0.0f;
    plataforma.deslocamentoJogadorX = 0.0f;
    plataforma.centroX = 0.0f;
    plataforma.centroY = 0.0f;
    plataforma.raio = 0.0f;
    plataforma.angulo = 0.0f;
    plataforma.anguloInicial = 0.0f;
    plataforma.velocidadeAngular = 0.0f;
    plataforma.circular = false;
    plataforma.jogadorEmCima = false;
    plataforma.sprite.setTexture(texturaPlataformaMovel_);
    plataforma.sprite.setTextureRect(sf::IntRect(0, 0, 32, 8));
    plataforma.sprite.setScale(3.0f, 3.0f);
    plataforma.sprite.setPosition(x, y);

    plataformasMoveis_.push_back(plataforma);
}

void Fase1::adicionarPlataformaCircular(
    unsigned int fase,
    float centroX,
    float centroY,
    float raio,
    float anguloInicial
)
{
    PlataformaMovel plataforma;
    plataforma.fase = fase;
    plataforma.quadro = 0;
    plataforma.inicioX = 0.0f;
    plataforma.fimX = 0.0f;
    plataforma.velocidadeX = 0.0f;
    plataforma.tempoAnimacao = 0.0f;
    plataforma.deslocamentoJogadorX = 0.0f;
    plataforma.centroX = centroX;
    plataforma.centroY = centroY;
    plataforma.raio = raio;
    plataforma.angulo = anguloInicial;
    plataforma.anguloInicial = anguloInicial;
    plataforma.velocidadeAngular = VELOCIDADE_ANGULAR_PLATAFORMA;
    plataforma.circular = true;
    plataforma.jogadorEmCima = false;
    plataforma.sprite.setTexture(texturaPlataformaMovel_);
    plataforma.sprite.setTextureRect(sf::IntRect(0, 0, 32, 8));
    plataforma.sprite.setScale(3.0f, 3.0f);
    const sf::FloatRect limites = plataforma.sprite.getGlobalBounds();
    plataforma.sprite.setPosition(
        centroX + std::cos(anguloInicial) * raio - limites.width * 0.5f,
        centroY + std::sin(anguloInicial) * raio - limites.height * 0.5f
    );

    plataformasMoveis_.push_back(plataforma);
}

void Fase1::adicionarInimigo(
    unsigned int tipo,
    unsigned int fase,
    float x,
    bool boss
)
{
    std::unique_ptr<Entidades::Personagens::Inimigo> inimigo;
    if (!boss)
    {
        inimigo.reset(new Entidades::Personagens::InimigoMaskDude(x));
    }
    else if (tipo == INIMIGO_ROSA)
    {
        inimigo.reset(new Entidades::Personagens::ChefePinkMan(x, fase));
    }
    else
    {
        inimigo.reset(new Entidades::Personagens::ChefeVirtualGuy(x, fase));
    }
    inimigo->limiteEsquerda =
        x - (boss ? 1.5f : 1.0f) * TAMANHO_TILE;
    inimigo->limiteDireita =
        x + (boss ? 1.5f : 1.0f) * TAMANHO_TILE;
    inimigo->sprite.setTexture(texturasInimigosParados_[tipo]);
    inimigo->sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    const sf::FloatRect limites = inimigo->sprite.getGlobalBounds();
    inimigo->posicaoBaseY =
        obterAlturaSuperficie(x + limites.width * 0.5f) - limites.height;
    inimigo->definirPosicao(sf::Vector2f(x, inimigo->posicaoBaseY));
    inimigos_.push_back(std::move(inimigo));
}

void Fase1::adicionarPerigosAleatorios(
    TipoPerigoAleatorio tipo,
    std::vector<float>& posicoesOcupadas,
    std::vector<float>& posicoesPerigos
)
{
    std::vector<float> candidatas;
    if (faseSelecionada_ == 1)
    {
        adicionarCandidatosDeColuna(candidatas, 8, 12);
        adicionarCandidatosDeColuna(candidatas, 16, 30);
        adicionarCandidatosDeColuna(candidatas, 41, 47);
        adicionarCandidatosDeColuna(candidatas, 50, 66);
        adicionarCandidatosDeColuna(candidatas, 69, 78);
    }
    else if (tipo == BolaEspinhosAleatoria)
    {
        adicionarCandidatosDeColuna(candidatas, 13, 25);
        adicionarCandidatosDeColuna(candidatas, 27, 40);
        adicionarCandidatosDeColuna(candidatas, 42, 58);
    }
    else
    {
        adicionarCandidatosDeColuna(candidatas, 13, 25);
        adicionarCandidatosDeColuna(candidatas, 27, 40);
        adicionarCandidatosDeColuna(candidatas, 42, 58);
        adicionarCandidatosDeColuna(candidatas, 65, 75);
    }

    for (std::size_t i = candidatas.size(); i > 0; --i)
    {
        bool pertoDeFruta = false;
        for (std::size_t j = 0; j < frutas_.size(); ++j)
        {
            if (std::abs(
                    candidatas[i - 1] -
                    frutas_[j].sprite.getPosition().x
                ) < TAMANHO_TILE)
            {
                pertoDeFruta = true;
                break;
            }
        }
        if (pertoDeFruta)
        {
            candidatas.erase(candidatas.begin() + (i - 1));
        }
    }

    const unsigned int quantidade =
        sortearQuantidade(geradorAleatorio_, 3, 5);
    const float distanciaMinima =
        tipo == BolaEspinhosAleatoria
            ? 2.5f * TAMANHO_TILE
            : 1.5f * TAMANHO_TILE;
    std::vector<float> posicoes;
    if (!sortearPosicoes(
            candidatas,
            quantidade,
            distanciaMinima,
            posicoesOcupadas,
            geradorAleatorio_,
            posicoes
        ) &&
        !sortearPosicoes(
            candidatas,
            quantidade,
            distanciaMinima,
            posicoesPerigos,
            geradorAleatorio_,
            posicoes
        ))
    {
        throw std::runtime_error(
            "Nao ha posicoes suficientes para gerar os perigos da fase."
        );
    }

    for (std::size_t i = 0; i < posicoes.size(); ++i)
    {
        const float x = posicoes[i];
        const float superficie = obterAlturaSuperficie(
            x + 0.5f * TAMANHO_TILE
        );
        if (tipo == FogoAleatorio)
        {
            adicionarPerigo(
                texturaFogo_,
                x,
                superficie - 80.0f,
                16,
                32,
                3,
                2.5f,
                0.12f
            );
        }
        else if (tipo == EspinhosAleatorios)
        {
            adicionarPerigo(
                texturaEspinhos_,
                x,
                superficie - TAMANHO_TILE,
                16,
                16,
                1,
                3.0f,
                0.1f
            );
        }
        else if (tipo == SerraAleatoria)
        {
            adicionarPerigo(
                texturaSerra_,
                x,
                superficie - 48.0f,
                38,
                38,
                8,
                1.25f,
                0.08f
            );
        }
        else
        {
            adicionarPerigo(
                texturaBolaEspinhos_,
                x,
                3.0f * TAMANHO_TILE,
                28,
                28,
                1,
                1.5f,
                0.1f
            );
            Perigo& perigo = perigos_.back();
            perigo.balanca = true;
            perigo.amplitudeBalanco = 0.75f;
            perigo.ancora = sf::Vector2f(
                x + TAMANHO_TILE,
                1.0f * TAMANHO_TILE
            );
        }
        posicoesOcupadas.push_back(x);
        posicoesPerigos.push_back(x);
    }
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
}
