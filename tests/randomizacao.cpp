#include "Fase1_Utils.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <set>
#include <vector>

namespace
{
    void adicionarFaixas(
        std::vector<float>& candidatas,
        const unsigned int (*faixas)[2],
        std::size_t quantidade
    )
    {
        for (std::size_t i = 0; i < quantidade; ++i)
        {
            Fases::Fase1Detalhes::adicionarCandidatosDeColuna(
                candidatas,
                faixas[i][0],
                faixas[i][1]
            );
        }
    }

    void adicionarFrutas(
        std::vector<float>& frutas,
        const unsigned int* colunas,
        std::size_t quantidade
    )
    {
        for (std::size_t i = 0; i < quantidade; ++i)
        {
            frutas.push_back(
                colunas[i] * Fases::Fase1Detalhes::TAMANHO_TILE
            );
        }
    }

    void removerCandidatasPertoDeFrutas(
        std::vector<float>& candidatas,
        const std::vector<float>& frutas
    )
    {
        const float distancia =
            Fases::Fase1Detalhes::TAMANHO_TILE;
        for (std::size_t i = candidatas.size(); i > 0; --i)
        {
            for (std::size_t j = 0; j < frutas.size(); ++j)
            {
                if (std::fabs(candidatas[i - 1] - frutas[j]) < distancia)
                {
                    candidatas.erase(candidatas.begin() + (i - 1));
                    break;
                }
            }
        }
    }

    bool sortear(
        const std::vector<float>& candidatas,
        unsigned int quantidade,
        float distancia,
        const std::vector<float>& ocupadas,
        std::mt19937& gerador,
        std::vector<float>& selecionadas
    )
    {
        return Fases::Fase1Detalhes::sortearPosicoes(
            candidatas,
            quantidade,
            distancia,
            ocupadas,
            gerador,
            selecionadas
        );
    }

    bool sortearPerigoDaFase(
        unsigned int fase,
        unsigned int tipoPerigo,
        unsigned int semente,
        const std::vector<float>& frutas,
        std::vector<float>& ocupadas,
        std::vector<float>& perigosAnteriores,
        std::mt19937& gerador
    )
    {
        using namespace Fases::Fase1Detalhes;
        const unsigned int faixasFase1[][2] = {
            {8, 12}, {16, 30}, {41, 47}, {50, 66}, {69, 78}
        };
        const unsigned int faixasSerras[][2] = {
            {13, 25}, {27, 40}, {42, 58}, {65, 75}
        };
        const unsigned int faixasBolas[][2] = {
            {13, 25}, {27, 40}, {42, 58}
        };
        std::vector<float> candidatas;
        if (fase == 1)
        {
            adicionarFaixas(candidatas, faixasFase1, 5);
        }
        else if (tipoPerigo == 0)
        {
            adicionarFaixas(candidatas, faixasSerras, 4);
        }
        else
        {
            adicionarFaixas(candidatas, faixasBolas, 3);
        }
        removerCandidatasPertoDeFrutas(candidatas, frutas);
        const unsigned int quantidade = sortearQuantidade(gerador, 3, 5);
        const float distanciaMinima =
            fase == 2 && tipoPerigo == 1
                ? 2.5f * TAMANHO_TILE
                : 1.5f * TAMANHO_TILE;
        std::vector<float> perigos;
        bool posicoesValidas = sortear(
            candidatas,
            quantidade,
            distanciaMinima,
            ocupadas,
            gerador,
            perigos
        );
        if (!posicoesValidas)
        {
            posicoesValidas = sortear(
                candidatas,
                quantidade,
                distanciaMinima,
                perigosAnteriores,
                gerador,
                perigos
            );
        }
        if (!posicoesValidas)
        {
            std::cerr << "Falha na fase " << fase
                      << ", semente " << semente
                      << ", perigo " << tipoPerigo
                      << ", candidatas " << candidatas.size()
                      << ", desejadas " << quantidade
                      << ", selecionadas " << perigos.size()
                      << std::endl;
        }
        if (posicoesValidas)
        {
            ocupadas.insert(ocupadas.end(), perigos.begin(), perigos.end());
            perigosAnteriores.insert(
                perigosAnteriores.end(),
                perigos.begin(),
                perigos.end()
            );
        }
        return posicoesValidas;
    }

    void testarFaseAleatoria(unsigned int fase, unsigned int semente)
    {
        using namespace Fases::Fase1Detalhes;
        std::mt19937 gerador(semente);
        std::vector<unsigned int> plataformasExtras;
        const unsigned int maximoPlataformas = fase == 1 ? 5 : 4;
        for (unsigned int i = 0; i < maximoPlataformas; ++i)
        {
            plataformasExtras.push_back(i);
        }
        std::shuffle(
            plataformasExtras.begin(),
            plataformasExtras.end(),
            gerador
        );
        sortearQuantidade(
            gerador,
            3,
            maximoPlataformas
        );

        std::vector<float> ocupadas;
        ocupadas.push_back(2.0f * TAMANHO_TILE);
        ocupadas.push_back(42.0f * TAMANHO_TILE);
        ocupadas.push_back(84.0f * TAMANHO_TILE);
        std::vector<float> frutas;

        if (fase == 1)
        {
            const unsigned int colunasFrutas[] = {
                3, 6, 12, 20, 26, 34, 47, 49, 57, 64, 65, 69
            };
            adicionarFrutas(frutas, colunasFrutas, 12);

            const unsigned int faixasCaixas[][2] = {
                {8, 12}, {16, 30}, {41, 47}, {50, 66}
            };
            std::vector<float> candidatasCaixas;
            adicionarFaixas(candidatasCaixas, faixasCaixas, 4);
            std::vector<float> caixas;
            const unsigned int quantidadeCaixas =
                sortearQuantidade(gerador, 3, 5);
            assert(sortear(
                candidatasCaixas,
                quantidadeCaixas,
                2.5f * TAMANHO_TILE,
                ocupadas,
                gerador,
                caixas
            ));
            for (std::size_t i = 0; i < caixas.size(); ++i)
            {
                ocupadas.push_back(caixas[i]);
                sortearQuantidade(gerador, 0, 2);
                frutas.push_back(caixas[i] - 8.0f);
                frutas.push_back(caixas[i] + 32.0f);
                frutas.push_back(caixas[i] + 72.0f);
            }
        }
        else
        {
            const unsigned int colunasFrutas[] = {
                4, 10, 17, 24, 31, 38, 46, 53, 61, 72, 80
            };
            adicionarFrutas(frutas, colunasFrutas, 11);
        }

        std::vector<float> candidatasMask;
        if (fase == 1)
        {
            const unsigned int faixasMask[][2] = {
                {16, 30}, {41, 47}, {50, 66}
            };
            adicionarFaixas(candidatasMask, faixasMask, 3);
        }
        else
        {
            const unsigned int faixasMask[][2] = {
                {13, 24}, {27, 39}, {42, 57}, {66, 73}
            };
            adicionarFaixas(candidatasMask, faixasMask, 4);
        }
        std::vector<float> inimigos;
        const unsigned int quantidadeMask = sortearQuantidade(gerador, 3, 5);
        const bool maskValido = sortear(
            candidatasMask,
            quantidadeMask,
            2.5f * TAMANHO_TILE,
            ocupadas,
            gerador,
            inimigos
        );
        if (!maskValido)
        {
            std::cerr << "Falha Mask na fase " << fase
                      << ", semente " << semente << std::endl;
        }
        assert(maskValido);
        ocupadas.insert(ocupadas.end(), inimigos.begin(), inimigos.end());

        std::vector<float> candidatasChefes;
        Fases::Fase1Detalhes::adicionarCandidatosDeColuna(
            candidatasChefes,
            fase == 1 ? 73 : 76,
            83
        );
        std::vector<float> chefes;
        const unsigned int quantidadeChefes = sortearQuantidade(gerador, 3, 4);
        assert(sortear(
            candidatasChefes,
            quantidadeChefes,
            1.5f * TAMANHO_TILE,
            ocupadas,
            gerador,
            chefes
        ));
        ocupadas.insert(ocupadas.end(), chefes.begin(), chefes.end());

        std::vector<float> perigosAnteriores;
        perigosAnteriores.push_back(2.0f * TAMANHO_TILE);
        perigosAnteriores.push_back(42.0f * TAMANHO_TILE);
        perigosAnteriores.push_back(84.0f * TAMANHO_TILE);
        assert(sortearPerigoDaFase(
            fase, 0, semente, frutas, ocupadas, perigosAnteriores, gerador
        ));
        assert(sortearPerigoDaFase(
            fase, 1, semente, frutas, ocupadas, perigosAnteriores, gerador
        ));
    }
}

int main()
{
    std::mt19937 geradorContagens(142);
    std::set<unsigned int> contagens;
    for (unsigned int i = 0; i < 100; ++i)
    {
        const unsigned int quantidade =
            Fases::Fase1Detalhes::sortearQuantidade(
                geradorContagens,
                3,
                5
            );
        assert(quantidade >= 3);
        assert(quantidade <= 5);
        contagens.insert(quantidade);
    }
    assert(contagens.size() > 1);

    std::vector<float> candidatas;
    for (unsigned int i = 0; i < 100; ++i)
    {
        candidatas.push_back(static_cast<float>(i * 12));
    }
    const std::vector<float> ocupadas(1, 180.0f);
    std::vector<float> primeira;
    std::vector<float> segunda;
    std::mt19937 geradorPrimeiro(17);
    std::mt19937 geradorSegundo(91);
    assert(Fases::Fase1Detalhes::sortearPosicoes(
        candidatas,
        5,
        48.0f,
        ocupadas,
        geradorPrimeiro,
        primeira
    ));
    assert(Fases::Fase1Detalhes::sortearPosicoes(
        candidatas,
        5,
        48.0f,
        ocupadas,
        geradorSegundo,
        segunda
    ));
    assert(primeira.size() == 5);
    assert(segunda.size() == 5);
    assert(primeira != segunda);
    for (std::size_t i = 0; i < primeira.size(); ++i)
    {
        assert(std::fabs(primeira[i] - ocupadas[0]) >= 48.0f);
        for (std::size_t j = i + 1; j < primeira.size(); ++j)
        {
            assert(std::fabs(primeira[i] - primeira[j]) >= 48.0f);
        }
    }

    std::vector<float> candidatasChefes;
    Fases::Fase1Detalhes::adicionarCandidatosDeColuna(
        candidatasChefes,
        73,
        83
    );
    std::vector<float> limitesFase;
    limitesFase.push_back(2.0f * Fases::Fase1Detalhes::TAMANHO_TILE);
    limitesFase.push_back(42.0f * Fases::Fase1Detalhes::TAMANHO_TILE);
    limitesFase.push_back(84.0f * Fases::Fase1Detalhes::TAMANHO_TILE);
    for (unsigned int semente = 0; semente < 2000; ++semente)
    {
        std::mt19937 geradorChefe(semente);
        std::vector<float> chefes;
        assert(Fases::Fase1Detalhes::sortearPosicoes(
            candidatasChefes,
            4,
            1.5f * Fases::Fase1Detalhes::TAMANHO_TILE,
            limitesFase,
            geradorChefe,
            chefes
        ));
        assert(chefes.size() == 4);
    }

    for (unsigned int semente = 0; semente < 256; ++semente)
    {
        testarFaseAleatoria(1, semente);
        testarFaseAleatoria(2, semente);
    }

    std::vector<float> impossiveis;
    impossiveis.push_back(1.0f);
    std::vector<float> naoSelecionadas;
    assert(!Fases::Fase1Detalhes::sortearPosicoes(
        impossiveis,
        2,
        48.0f,
        ocupadas,
        geradorPrimeiro,
        naoSelecionadas
    ));
    return 0;
}
