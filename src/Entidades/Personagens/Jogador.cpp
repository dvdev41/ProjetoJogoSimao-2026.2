#include "Entidades/Personagens/Jogador.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>

#include <stdexcept>

namespace Entidades
{
    namespace Personagens
    {
        namespace
        {
            const float VELOCIDADE_HORIZONTAL = 260.0f;
            const float ACELERACAO_GRAVIDADE = 1350.0f;
            const float ESCALA_SPRITE = 2.0f;
            const float DURACAO_QUADRO = 0.07f;
            const int TAMANHO_QUADRO = 32;
        }

        Jogador::Jogador(float posicaoX, float posicaoY)
            : Personagem(posicaoX, posicaoY, 3),
              animacaoAtual_(Parado),
              animacao_(),
              olhandoParaEsquerda_(false),
              tocouPuloDuplo_(false),
              pontos_(0),
              tempoQuadroExecucao_(0.0f),
              larguraNivelExecucao_(0.0f),
              pSolidosExecucao_(0),
              pPlataformasExecucao_(0),
              pCaixasExecucao_(0)
        {
            const std::string pasta =
                "assets/Pixel Adventure 1/Free/Main Characters/Ninja Frog/";
            pGG_->carregarTextura(texturaParado_, pasta + "Idle (32x32).png");
            pGG_->carregarTextura(texturaCorrendo_, pasta + "Run (32x32).png");
            pGG_->carregarTextura(texturaPulando_, pasta + "Jump (32x32).png");
            pGG_->carregarTextura(
                texturaPuloDuplo_,
                pasta + "Double Jump (32x32).png"
            );
            pGG_->carregarTextura(texturaCaindo_, pasta + "Fall (32x32).png");

            sprite_.setTexture(texturaParado_);
            sprite_.setTextureRect(sf::IntRect(0, 0, TAMANHO_QUADRO, TAMANHO_QUADRO));
            sprite_.setScale(ESCALA_SPRITE, ESCALA_SPRITE);
            sprite_.setPosition(posicaoX, posicaoY);
            animacao_.configurar(11, DURACAO_QUADRO);
            setFigura(&sprite_);
        }

        void Jogador::reiniciar(float posicaoX, float posicaoY)
        {
            velocidadeVertical_ = 0.0f;
            estaNoChao_ = true;
            teclaPuloPressionadaAnteriormente_ = false;
            pulosDisponiveis_ = 2;
            olhandoParaEsquerda_ = false;
            tocouPuloDuplo_ = false;
            animacaoAtual_ = Parado;
            animacao_.configurar(11, DURACAO_QUADRO);
            sprite_.setTexture(texturaParado_, true);
            sprite_.setTextureRect(sf::IntRect(0, 0, TAMANHO_QUADRO, TAMANHO_QUADRO));
            sprite_.setScale(ESCALA_SPRITE, ESCALA_SPRITE);
            sprite_.setPosition(posicaoX, posicaoY);
            x_ = posicaoX;
            y_ = posicaoY;
        }

        void Jogador::configurarExecucao(
            float tempoQuadro,
            float larguraNivel,
            const std::vector<sf::FloatRect>& solidos,
            const std::vector<sf::FloatRect>& plataformas,
            const std::vector<sf::FloatRect>& caixas
        )
        {
            tempoQuadroExecucao_ = tempoQuadro;
            larguraNivelExecucao_ = larguraNivel;
            pSolidosExecucao_ = &solidos;
            pPlataformasExecucao_ = &plataformas;
            pCaixasExecucao_ = &caixas;
        }

        void Jogador::fixarNaPlataforma(float posicaoX, float posicaoY)
        {
            sprite_.setPosition(posicaoX, posicaoY);
            x_ = posicaoX;
            y_ = posicaoY;
            velocidadeVertical_ = 0.0f;
            estaNoChao_ = true;
            pulosDisponiveis_ = 2;
            tocouPuloDuplo_ = false;
        }

        void Jogador::mover()
        {
            if (pSolidosExecucao_ == 0 ||
                pPlataformasExecucao_ == 0 ||
                pCaixasExecucao_ == 0)
            {
                throw std::logic_error(
                    "Contexto de movimento do jogador nao configurado."
                );
            }
            atualizar(
                tempoQuadroExecucao_,
                larguraNivelExecucao_,
                *pSolidosExecucao_,
                *pPlataformasExecucao_,
                *pCaixasExecucao_
            );
        }

        void Jogador::executar()
        {
            mover();
        }

        void Jogador::salvar()
        {
            salvarDataBuffer();
            buffer_ << id_ << ' ' << x_ << ' ' << y_ << ' '
                    << num_vidas_ << ' ' << pontos_ << ' '
                    << velocidadeVertical_ << ' ' << pulosDisponiveis_;
        }

        void Jogador::atualizarMovimentoHorizontal(
            sf::Vector2f& posicao,
            float direcaoHorizontal,
            float tempoQuadro,
            float larguraNivel,
            const std::vector<sf::FloatRect>& solidos,
            const std::vector<sf::FloatRect>& caixas
        )
        {
            const sf::FloatRect limitesAntes = sprite_.getGlobalBounds();
            const sf::FloatRect limitesColisaoAntes = getLimites();
            const float larguraJogador = limitesAntes.width;
            const float alturaJogador = limitesAntes.height;
            posicao.x += direcaoHorizontal * VELOCIDADE_HORIZONTAL * tempoQuadro;

            std::size_t i;
            for (i = 0; i < solidos.size(); ++i)
            {
                const sf::FloatRect limitesMovidos(
                    posicao.x,
                    posicao.y,
                    larguraJogador,
                    alturaJogador
                );
                if (!limitesMovidos.intersects(solidos[i]))
                {
                    continue;
                }
                if (limitesAntes.intersects(solidos[i]))
                {
                    continue;
                }
                if (direcaoHorizontal > 0.0f)
                {
                    posicao.x = solidos[i].left - larguraJogador;
                }
                else if (direcaoHorizontal < 0.0f)
                {
                    posicao.x = solidos[i].left + solidos[i].width;
                }
            }

            for (i = 0; i < caixas.size(); ++i)
            {
                const float deslocamentoLimiteX =
                    limitesColisaoAntes.left - limitesAntes.left;
                const float deslocamentoLimiteY =
                    limitesColisaoAntes.top - limitesAntes.top;
                const sf::FloatRect limitesMovidos(
                    posicao.x + deslocamentoLimiteX,
                    posicao.y + deslocamentoLimiteY,
                    limitesColisaoAntes.width,
                    limitesColisaoAntes.height
                );
                if (!limitesMovidos.intersects(caixas[i]))
                {
                    continue;
                }

                if (limitesColisaoAntes.intersects(caixas[i]))
                {
                    const float centroJogadorAntes =
                        limitesColisaoAntes.left +
                        limitesColisaoAntes.width * 0.5f;
                    const float centroCaixa =
                        caixas[i].left + caixas[i].width * 0.5f;
                    if ((direcaoHorizontal > 0.0f &&
                         centroJogadorAntes >= centroCaixa) ||
                        (direcaoHorizontal < 0.0f &&
                         centroJogadorAntes <= centroCaixa))
                    {
                        continue;
                    }
                }

                if (direcaoHorizontal > 0.0f)
                {
                    posicao.x =
                        caixas[i].left -
                        deslocamentoLimiteX -
                        limitesColisaoAntes.width;
                }
                else if (direcaoHorizontal < 0.0f)
                {
                    posicao.x =
                        caixas[i].left + caixas[i].width -
                        deslocamentoLimiteX;
                }
            }

            const float limiteDireito =
                larguraNivel > larguraJogador ? larguraNivel - larguraJogador : 0.0f;
            if (posicao.x < 0.0f)
            {
                posicao.x = 0.0f;
            }
            else if (posicao.x > limiteDireito)
            {
                posicao.x = limiteDireito;
            }
        }

        float Jogador::atualizarMovimentoVertical(
            const sf::Vector2f& posicao,
            float tempoQuadro,
            float larguraJogador,
            float alturaJogador,
            const std::vector<sf::FloatRect>& solidos,
            const std::vector<sf::FloatRect>& plataformas,
            const std::vector<sf::FloatRect>& caixas
        )
        {
            std::size_t i;
            const bool teclaPuloPressionada =
                sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::W);
            if (pularSeSolicitado(teclaPuloPressionada))
            {
                tocouPuloDuplo_ = true;
            }

            const float posicaoYAnterior = posicao.y;
            const float baseAnterior = posicaoYAnterior + alturaJogador;
            const float margemColisaoX = larguraJogador * 0.16f;
            const float esquerdaColisaoX = posicao.x + margemColisaoX;
            const float larguraColisaoX =
                larguraJogador - margemColisaoX * 2.0f;
            velocidadeVertical_ += ACELERACAO_GRAVIDADE * tempoQuadro;
            float proximaPosicaoY = posicao.y + velocidadeVertical_ * tempoQuadro;
            estaNoChao_ = false;

            if (velocidadeVertical_ >= 0.0f)
            {
                float topoColisao = 0.0f;
                bool encontrouPiso = false;
                for (i = 0; i < solidos.size(); ++i)
                {
                    const bool sobrepoeHorizontalmente =
                        esquerdaColisaoX + larguraColisaoX >
                            solidos[i].left &&
                        esquerdaColisaoX <
                            solidos[i].left + solidos[i].width;
                    if (sobrepoeHorizontalmente &&
                        baseAnterior <= solidos[i].top + 2.0f &&
                        proximaPosicaoY + alturaJogador >= solidos[i].top &&
                        (!encontrouPiso || solidos[i].top < topoColisao))
                    {
                        topoColisao = solidos[i].top;
                        encontrouPiso = true;
                    }
                }
                for (i = 0; i < caixas.size(); ++i)
                {
                    const bool sobrepoeHorizontalmente =
                        esquerdaColisaoX + larguraColisaoX > caixas[i].left &&
                        esquerdaColisaoX < caixas[i].left + caixas[i].width;
                    if (sobrepoeHorizontalmente &&
                        baseAnterior <= caixas[i].top + 2.0f &&
                        proximaPosicaoY + alturaJogador >= caixas[i].top &&
                        (!encontrouPiso || caixas[i].top < topoColisao))
                    {
                        topoColisao = caixas[i].top;
                        encontrouPiso = true;
                    }
                }
                for (i = 0; i < plataformas.size(); ++i)
                {
                    const bool sobrepoeHorizontalmente =
                        esquerdaColisaoX + larguraColisaoX >
                            plataformas[i].left &&
                        esquerdaColisaoX <
                            plataformas[i].left + plataformas[i].width;
                    if (sobrepoeHorizontalmente &&
                        baseAnterior <= plataformas[i].top + 2.0f &&
                        proximaPosicaoY + alturaJogador >= plataformas[i].top &&
                        (!encontrouPiso || plataformas[i].top < topoColisao))
                    {
                        topoColisao = plataformas[i].top;
                        encontrouPiso = true;
                    }
                }
                if (encontrouPiso)
                {
                    proximaPosicaoY = topoColisao - alturaJogador;
                    velocidadeVertical_ = 0.0f;
                    estaNoChao_ = true;
                    pulosDisponiveis_ = 2;
                    tocouPuloDuplo_ = false;
                }
            }
            else
            {
                for (i = 0; i < solidos.size(); ++i)
                {
                    const float baseSolido = solidos[i].top + solidos[i].height;
                    const bool sobrepoeHorizontalmente =
                        posicao.x + larguraJogador > solidos[i].left &&
                        posicao.x < solidos[i].left + solidos[i].width;
                    if (sobrepoeHorizontalmente &&
                        posicaoYAnterior >= baseSolido - 2.0f &&
                        proximaPosicaoY <= baseSolido)
                    {
                        proximaPosicaoY = baseSolido;
                        velocidadeVertical_ = 0.0f;
                        break;
                    }
                }
                for (i = 0; i < caixas.size(); ++i)
                {
                    const float baseCaixa =
                        caixas[i].top + caixas[i].height;
                    const bool sobrepoeHorizontalmente =
                        esquerdaColisaoX + larguraColisaoX > caixas[i].left &&
                        esquerdaColisaoX < caixas[i].left + caixas[i].width;
                    if (sobrepoeHorizontalmente &&
                        posicaoYAnterior >= baseCaixa - 2.0f &&
                        proximaPosicaoY <= baseCaixa)
                    {
                        proximaPosicaoY = baseCaixa;
                        velocidadeVertical_ = 0.0f;
                        break;
                    }
                }
            }

            if (proximaPosicaoY < 0.0f)
            {
                proximaPosicaoY = 0.0f;
                if (velocidadeVertical_ < 0.0f)
                {
                    velocidadeVertical_ = 0.0f;
                }
            }
            return proximaPosicaoY;
        }

        void Jogador::atualizar(
            float tempoQuadro,
            float larguraNivel,
            const std::vector<sf::FloatRect>& solidos,
            const std::vector<sf::FloatRect>& plataformas,
            const std::vector<sf::FloatRect>& caixas
        )
        {
            float direcaoHorizontal = 0.0f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            {
                direcaoHorizontal -= 1.0f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            {
                direcaoHorizontal += 1.0f;
            }

            sf::Vector2f posicao = sprite_.getPosition();
            const sf::FloatRect limitesAntes = sprite_.getGlobalBounds();
            const float larguraJogador = limitesAntes.width;
            const float alturaJogador = limitesAntes.height;
            if (direcaoHorizontal != 0.0f)
            {
                olhandoParaEsquerda_ = direcaoHorizontal < 0.0f;
            }

            atualizarMovimentoHorizontal(
                posicao,
                direcaoHorizontal,
                tempoQuadro,
                larguraNivel,
                solidos,
                caixas
            );
            posicao.y = atualizarMovimentoVertical(
                posicao,
                tempoQuadro,
                larguraJogador,
                alturaJogador,
                solidos,
                plataformas,
                caixas
            );
            sprite_.setPosition(posicao);
            x_ = posicao.x;
            y_ = posicao.y;
            atualizarAnimacao(tempoQuadro, direcaoHorizontal != 0.0f);
        }

        void Jogador::atualizarAnimacao(
            float tempoQuadro,
            bool movendoHorizontalmente
        )
        {
            if (estaNoChao_)
            {
                tocouPuloDuplo_ = false;
            }

            Animacao proximaAnimacao;
            const sf::Texture* textura;
            unsigned int quantidadeQuadros;

            if (!estaNoChao_ && tocouPuloDuplo_)
            {
                proximaAnimacao = PuloDuplo;
                textura = &texturaPuloDuplo_;
                quantidadeQuadros = 6;
            }
            else if (!estaNoChao_)
            {
                proximaAnimacao =
                    velocidadeVertical_ < 0.0f ? Pulando : Caindo;
                textura =
                    velocidadeVertical_ < 0.0f ? &texturaPulando_ : &texturaCaindo_;
                quantidadeQuadros = 1;
            }
            else if (movendoHorizontalmente)
            {
                proximaAnimacao = Correndo;
                textura = &texturaCorrendo_;
                quantidadeQuadros = 12;
            }
            else
            {
                proximaAnimacao = Parado;
                textura = &texturaParado_;
                quantidadeQuadros = 11;
            }

            if (proximaAnimacao != animacaoAtual_)
            {
                animacaoAtual_ = proximaAnimacao;
                animacao_.configurar(quantidadeQuadros, DURACAO_QUADRO);
                sprite_.setTexture(*textura, true);
            }
            else if (quantidadeQuadros > 1)
            {
                animacao_.atualizar(tempoQuadro);
            }

            const unsigned int quadroAnimacao_ = animacao_.getQuadroAtual();
            const int esquerda =
                static_cast<int>(quadroAnimacao_) * TAMANHO_QUADRO;
            sprite_.setTextureRect(
                olhandoParaEsquerda_
                    ? sf::IntRect(
                          esquerda + TAMANHO_QUADRO,
                          0,
                          -TAMANHO_QUADRO,
                          TAMANHO_QUADRO
                      )
                    : sf::IntRect(esquerda, 0, TAMANHO_QUADRO, TAMANHO_QUADRO)
            );
        }

        sf::FloatRect Jogador::getLimites() const
        {
            const sf::FloatRect limites = sprite_.getGlobalBounds();
            const float margemX = limites.width * 0.16f;
            const float margemY = limites.height * 0.12f;
            return sf::FloatRect(
                limites.left + margemX,
                limites.top + margemY,
                limites.width - 2.0f * margemX,
                limites.height - margemY
            );
        }

        sf::Vector2f Jogador::getPosicao() const
        {
            return sprite_.getPosition();
        }

        bool Jogador::estaSubindo() const
        {
            return velocidadeVertical_ < 0.0f;
        }

        bool Jogador::olhandoParaEsquerda() const
        {
            return olhandoParaEsquerda_;
        }

        int Jogador::getPontos() const
        {
            return pontos_;
        }

        void Jogador::adicionarPontos(int pontos)
        {
            pontos_ += pontos;
        }

        void Jogador::setPontos(int pontos)
        {
            pontos_ = pontos;
        }

        void Jogador::receberDano()
        {
            if (num_vidas_ > 0)
            {
                --num_vidas_;
            }
        }
    }
}
