#ifndef INIMIGO_H
#define INIMIGO_H

#include "Entidades/Personagens/Personagem.h"

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>

namespace Entidades
{
    namespace Personagens
    {
        class Jogador;

        enum TipoInimigo
        {
            TipoMaskDude = 0,
            TipoPinkMan = 1,
            TipoVirtualGuy = 2
        };

        class Inimigo : public Personagem
        {
        public:
            sf::Sprite sprite;
            unsigned int tipo;
            unsigned int fase;
            unsigned int vidasMaximas;
            unsigned int quadro;
            float limiteEsquerda;
            float limiteDireita;
            float velocidadeVertical;
            float tempoAnimacao;
            float tempoPulo;
            float tempoDisparo;
            float posicaoBaseY;
            bool ativo;
            bool boss;
            bool aguardandoChefeAnterior;
            bool patrulhando;
            bool podePular;
            bool olhandoParaEsquerda;

        protected:
            Inimigo(float x, unsigned int fase, unsigned int tipo, bool boss, int vidas);

        public:
            virtual ~Inimigo();
            virtual void mover();
            virtual void executar();
            virtual void salvar();
            virtual void danificar(Jogador* pJogador) = 0;
            virtual bool receberAcerto();
            virtual sf::FloatRect getLimites() const;

            void definirPosicao(const sf::Vector2f& posicao);
            unsigned int getTipo() const;
            bool ehChefe() const;
            unsigned int getVidasMaximas() const;
        };

        class InimigoMaskDude : public Inimigo
        {
        public:
            explicit InimigoMaskDude(float x);
            virtual void danificar(Jogador* pJogador);
        };

        class ChefePinkMan : public Inimigo
        {
        public:
            explicit ChefePinkMan(float x, unsigned int fase);
            virtual void danificar(Jogador* pJogador);
        };

        class ChefeVirtualGuy : public Inimigo
        {
        public:
            explicit ChefeVirtualGuy(float x, unsigned int fase);
            virtual void danificar(Jogador* pJogador);
        };
    }
}

#endif
