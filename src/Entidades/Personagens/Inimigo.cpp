#include "Entidades/Personagens/Inimigo.h"

#include "Entidades/Personagens/Jogador.h"

namespace Entidades
{
    namespace Personagens
    {
        Inimigo::Inimigo(
            float x,
            unsigned int faseInimigo,
            unsigned int tipoInimigo,
            bool eChefe,
            int vidas
        )
            : Personagem(x, 0.0f, vidas),
              sprite(),
              tipo(tipoInimigo),
              fase(faseInimigo),
              vidasMaximas(static_cast<unsigned int>(vidas)),
              quadro(0),
              limiteEsquerda(0.0f),
              limiteDireita(0.0f),
              velocidadeVertical(0.0f),
              tempoAnimacao(0.0f),
              tempoPulo(0.0f),
              tempoDisparo(0.0f),
              posicaoBaseY(0.0f),
              ativo(true),
              boss(eChefe),
              aguardandoChefeAnterior(false),
              patrulhando(false),
              podePular(eChefe),
              olhandoParaEsquerda(false)
        {
            sprite.setScale(2.0f, 2.0f);
            setFigura(&sprite);
        }

        Inimigo::~Inimigo()
        {
        }

        void Inimigo::mover()
        {
            sprite.setPosition(x_, y_);
        }

        void Inimigo::executar()
        {
            mover();
        }

        void Inimigo::salvar()
        {
            salvarDataBuffer();
            buffer_ << tipo << ' ' << fase << ' ' << num_vidas_ << ' '
                    << x_ << ' ' << y_ << ' ' << (ativo ? 1 : 0);
        }

        bool Inimigo::receberAcerto()
        {
            if (num_vidas_ <= 0)
            {
                return false;
            }
            --num_vidas_;
            return num_vidas_ == 0;
        }

        sf::FloatRect Inimigo::getLimites() const
        {
            return sprite.getGlobalBounds();
        }

        void Inimigo::definirPosicao(const sf::Vector2f& posicao)
        {
            x_ = posicao.x;
            y_ = posicao.y;
            executar();
        }

        unsigned int Inimigo::getTipo() const
        {
            return tipo;
        }

        bool Inimigo::ehChefe() const
        {
            return boss;
        }

        unsigned int Inimigo::getVidasMaximas() const
        {
            return vidasMaximas;
        }

        InimigoMaskDude::InimigoMaskDude(float x)
            : Inimigo(x, 0, TipoMaskDude, false, 3)
        {
        }

        void InimigoMaskDude::danificar(Jogador* pJogador)
        {
            if (pJogador != 0)
            {
                pJogador->receberDano();
            }
        }

        ChefePinkMan::ChefePinkMan(float x, unsigned int fase)
            : Inimigo(x, fase, TipoPinkMan, true, 7)
        {
        }

        void ChefePinkMan::danificar(Jogador* pJogador)
        {
            if (pJogador != 0)
            {
                pJogador->receberDano();
            }
        }

        ChefeVirtualGuy::ChefeVirtualGuy(float x, unsigned int fase)
            : Inimigo(x, fase, TipoVirtualGuy, true, 9)
        {
        }

        void ChefeVirtualGuy::danificar(Jogador* pJogador)
        {
            if (pJogador != 0)
            {
                pJogador->receberDano();
            }
        }
    }
}
