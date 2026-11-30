#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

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
        const sf::FloatRect limitesSprite =
            inimigo.sprite.getGlobalBounds();
        const float limiteDireitoMovimento =
            std::min(
                inimigo.limiteDireita,
                larguraNivel_ - limitesSprite.width
            );
        float velocidadeHorizontal = inimigo.boss ? 85.0f : 65.0f;
        float direcaoHorizontal =
            inimigo.olhandoParaEsquerda ? -1.0f : 1.0f;
        bool perseguindo = false;
        bool podeMover = true;

        if (inimigo.boss)
        {
            if (inimigo.podePular)
            {
                inimigo.tempoPulo += tempoQuadro;
            }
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
            const float centroJogador =
                limitesJogador.left + limitesJogador.width * 0.5f;
            const float limiteCentroEsquerda =
                inimigo.limiteEsquerda + limitesBoss.width * 0.5f;
            const float limiteCentroDireita =
                limiteDireitoMovimento + limitesBoss.width * 0.5f;
            const bool jogadorDentroPatrulha =
                centroJogador >= limiteCentroEsquerda &&
                centroJogador <= limiteCentroDireita;

            if (jogadorDentroPatrulha)
            {
                inimigo.patrulhando = false;
                inimigo.olhandoParaEsquerda = diferencaJogador < 0.0f;
            }
            else if (!inimigo.patrulhando)
            {
                inimigo.patrulhando = true;
                inimigo.olhandoParaEsquerda = diferencaJogador < 0.0f;
            }
            else if (posicao.x <= inimigo.limiteEsquerda + 0.001f)
            {
                inimigo.olhandoParaEsquerda = false;
            }
            else if (posicao.x >= limiteDireitoMovimento - 0.001f)
            {
                inimigo.olhandoParaEsquerda = true;
            }
            direcaoHorizontal = inimigo.olhandoParaEsquerda ? -1.0f : 1.0f;
            perseguindo = true;

            if (inimigo.podePular &&
                inimigo.tempoPulo >= 1.55f &&
                inimigo.velocidadeVertical == 0.0f)
            {
                inimigo.velocidadeVertical = -440.0f;
                inimigo.tempoPulo = 0.0f;
            }
            if (inimigo.podePular)
            {
                inimigo.velocidadeVertical += 1200.0f * tempoQuadro;
                posicao.y += inimigo.velocidadeVertical * tempoQuadro;
                if (posicao.y >= inimigo.posicaoBaseY)
                {
                    posicao.y = inimigo.posicaoBaseY;
                    inimigo.velocidadeVertical = 0.0f;
                }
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
            const float posicaoLimitadaX =
                inimigo.boss
                    ? std::max(
                          inimigo.limiteEsquerda,
                          std::min(
                              proximaPosicaoX,
                              limiteDireitoMovimento
                          )
                      )
                    : proximaPosicaoX;
            const float baseInimigo = posicao.y + limitesSprite.height;
            const float centroProximo =
                posicaoLimitadaX + limitesSprite.width * 0.5f;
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
                hitboxAtual.left + posicaoLimitadaX - posicao.x,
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

            podeMover =
                temChao &&
                !bloqueadoPorPerigo &&
                std::abs(posicaoLimitadaX - posicao.x) > 0.0001f;
            if (podeMover)
            {
                posicao.x = posicaoLimitadaX;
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
}
