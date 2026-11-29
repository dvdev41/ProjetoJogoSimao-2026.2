#ifndef ANIMACAO_H
#define ANIMACAO_H

namespace Entidades
{
    class Animacao
    {
    private:
        unsigned int quantidadeQuadros_;
        unsigned int quadroAtual_;
        float duracaoQuadro_;
        float tempoAcumulado_;

    public:
        Animacao();

        void configurar(unsigned int quantidadeQuadros, float duracaoQuadro);
        void reiniciar();
        void atualizar(float tempoQuadro);
        unsigned int getQuadroAtual() const;
    };
}

#endif
