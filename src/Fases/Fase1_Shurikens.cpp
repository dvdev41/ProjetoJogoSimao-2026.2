#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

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

        bool colidiuComTerra = false;
        for (std::size_t solidIndex = 0;
             solidIndex < solidosEstaticos_.size();
             ++solidIndex)
        {
            if (shurikenAtingeRetangulo(
                    limitesAnteriores,
                    limitesAtuais,
                    solidosEstaticos_[solidIndex]
                ))
            {
                shuriken.ativo = false;
                colidiuComTerra = true;
                break;
            }
        }
        if (colidiuComTerra)
        {
            continue;
        }

        if (!shuriken.doJogador)
        {
            if (shurikenAtingeRetangulo(
                    limitesAnteriores,
                    limitesAtuais,
                    sapoNinja_.getLimites()
                ))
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
                    if (inimigo.boss)
                    {
                        for (std::size_t nextIndex = 0;
                             nextIndex < inimigos_.size();
                             ++nextIndex)
                        {
                            Inimigo& proximoInimigo =
                                inimigos_[nextIndex];
                            if (proximoInimigo.aguardandoChefeAnterior &&
                                proximoInimigo.fase == inimigo.fase &&
                                proximoInimigo.vidas > 0)
                            {
                                proximoInimigo.ativo = true;
                                break;
                            }
                        }
                    }
                }
                shuriken.ativo = false;
                break;
            }
        }
    }
}
}
