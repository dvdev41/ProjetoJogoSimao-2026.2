#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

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
        const Inimigo& inimigo = *inimigos_[rangeIndex];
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
            const float larguraFundo =
                larguraBarra + deslocamentoBarra * 2.0f;
            sf::RectangleShape barraFundo(
                sf::Vector2f(
                    larguraFundo,
                    alturaBarra
                )
            );
            barraFundo.setPosition(
                limites.left + (limites.width - larguraFundo) * 0.5f,
                limites.top - (inimigo.boss ? 16.0f : 10.0f)
            );
            barraFundo.setFillColor(sf::Color(30, 20, 32));
            gerenciadorGrafico_.desenhar(barraFundo);

            sf::RectangleShape barraVida(
                sf::Vector2f(
                    larguraBarra * inimigo.getVidas() /
                        inimigo.getVidasMaximas(),
                    inimigo.boss ? 4.0f : 3.0f
                )
            );
            barraVida.setPosition(
                limites.left + (limites.width - larguraBarra) * 0.5f,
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
        const Inimigo& inimigo = *inimigos_[rangeIndex];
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
                "F6 CARREGAR  |  3 RANKING  |  ESC SAIR",
                435.0f,
                1.3f,
                sf::Color::White
            );
            desenharTextoCentralizado(
                "NOME: " + nomeJogador_,
                465.0f,
                1.3f,
                sf::Color::White
            );
            if (!mensagemStatus_.empty())
            {
                desenharTextoCentralizado(
                    mensagemStatus_,
                    495.0f,
                    1.2f,
                    sf::Color(255, 205, 120)
                );
            }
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
