#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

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
                    Fruta& fruta =
                        frutas_[caixa.primeiraFrutaBonus + frutaIndex];
                    fruta.sprite.setPosition(
                        caixa.sprite.getPosition().x - 8.0f +
                            frutaIndex * 40.0f,
                        caixa.sprite.getPosition().y
                    );
                    fruta.ativa = true;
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
        if (plataforma.circular)
        {
            plataforma.angulo +=
                plataforma.velocidadeAngular * tempoQuadro;
            while (plataforma.angulo >= 2.0f * PI)
            {
                plataforma.angulo -= 2.0f * PI;
            }
            const sf::FloatRect limites =
                plataforma.sprite.getGlobalBounds();
            posicao.x =
                plataforma.centroX +
                std::cos(plataforma.angulo) * plataforma.raio -
                limites.width * 0.5f;
            posicao.y =
                plataforma.centroY +
                std::sin(plataforma.angulo) * plataforma.raio -
                limites.height * 0.5f;
        }
        else
        {
            posicao.x += plataforma.velocidadeX * tempoQuadro;
            if (posicao.x >= plataforma.fimX)
            {
                posicao.x = plataforma.fimX;
                plataforma.velocidadeX =
                    -std::abs(plataforma.velocidadeX);
            }
            else if (posicao.x <= plataforma.inicioX)
            {
                posicao.x = plataforma.inicioX;
                plataforma.velocidadeX =
                    std::abs(plataforma.velocidadeX);
            }

            const float deslocamentoX =
                posicao.x - plataforma.sprite.getPosition().x;
            const sf::Vector2f tamanhoPlataforma(
                limitesAnteriores.width,
                limitesAnteriores.height
            );
            for (std::size_t solidIndex = 0;
                 solidIndex < solidosEstaticos_.size();
                 ++solidIndex)
            {
                const sf::FloatRect limitesPercorridos(
                    std::min(limitesAnteriores.left, posicao.x),
                    limitesAnteriores.top,
                    tamanhoPlataforma.x + std::abs(deslocamentoX),
                    tamanhoPlataforma.y
                );
                const sf::FloatRect& solido =
                    solidosEstaticos_[solidIndex];
                if (limitesAnteriores.intersects(solido) ||
                    !limitesPercorridos.intersects(solido))
                {
                    continue;
                }

                if (deslocamentoX > 0.0f)
                {
                    posicao.x = solido.left - tamanhoPlataforma.x;
                    plataforma.velocidadeX =
                        -std::abs(plataforma.velocidadeX);
                }
                else if (deslocamentoX < 0.0f)
                {
                    posicao.x = solido.left + solido.width;
                    plataforma.velocidadeX =
                        std::abs(plataforma.velocidadeX);
                }
                break;
            }
        }
        plataforma.sprite.setPosition(posicao);

        if (plataforma.jogadorEmCima)
        {
            const float posicaoAlvoX =
                posicao.x + plataforma.deslocamentoJogadorX;
            const sf::FloatRect limitesAtuais =
                plataforma.sprite.getGlobalBounds();
            const float posicaoAlvoY =
                posicaoJogador.y + limitesAtuais.top - baseJogador;
            sapoNinja_.fixarNaPlataforma(posicaoAlvoX, posicaoAlvoY);
        }
    }
}
}
