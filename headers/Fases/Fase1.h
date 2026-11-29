#ifndef FASE1_H
#define FASE1_H

#include "Entidades/Personagens/Jogador.h"
#include "Fases/Fase.h"
#include "Gerenciadores/Camera.h"
#include "Gerenciadores/Gerenciador_Persistencia.h"

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>
#include <vector>

namespace Fases
{
    class Fase1 : public Fase
    {
    private:
        enum Estado
        {
            MenuPrincipal,
            SelecaoFase,
            Ranking,
            Introducao,
            Jogando,
            Pausada,
            Concluida,
            GameOver
        };

        struct Caixa
        {
            sf::Sprite sprite;
            unsigned int tipo;
            unsigned int quadro;
            std::size_t primeiraFrutaBonus;
            float tempoAnimacao;
            bool ativa;
            bool quebrando;
        };

        struct Fruta
        {
            sf::Sprite sprite;
            unsigned int tipo;
            unsigned int quadro;
            float tempoAnimacao;
            bool ativa;
            bool bonus;
        };

        struct Moeda
        {
            sf::CircleShape forma;
            bool ativa;
        };

        struct Perigo
        {
            sf::Sprite sprite;
            sf::FloatRect limites;
            unsigned int quadro;
            unsigned int quantidadeQuadros;
            int larguraQuadro;
            int alturaQuadro;
            float tempoAnimacao;
            float duracaoQuadro;
            bool balanca;
            float amplitudeBalanco;
            float tempoBalanco;
            sf::Vector2f ancora;
        };

        struct PlataformaMovel
        {
            sf::Sprite sprite;
            sf::Sprite correnteEsquerda;
            sf::Sprite correnteDireita;
            unsigned int fase;
            unsigned int quadro;
            float inicioX;
            float fimX;
            float velocidadeX;
            float tempoAnimacao;
        };

        struct Inimigo
        {
            sf::Sprite sprite;
            unsigned int tipo;
            unsigned int fase;
            unsigned int vidas;
            unsigned int vidasMaximas;
            unsigned int quadro;
            float limiteEsquerda;
            float limiteDireita;
            float velocidadeVertical;
            float tempoAnimacao;
            float tempoPadrao;
            float posicaoBaseY;
            bool ativo;
            bool boss;
            bool olhandoParaEsquerda;
        };

        struct Shuriken
        {
            sf::Sprite sprite;
            float velocidadeX;
            float tempoAnimacao;
            unsigned int quadro;
            bool ativo;
        };

        Entidades::Personagens::Jogador sapoNinja_;
        Estado estado_;

    sf::Texture texturaFundo_;
    sf::Texture texturaFundoNoturno_;
    sf::Texture texturaTerreno_;
    sf::Texture texturaFonte_;
    sf::Texture texturaBotaoJogar_;
    sf::Texture texturaInicio_;
    sf::Texture texturaCheckpoint_;
    sf::Texture texturaCheckpointAtivo_;
    sf::Texture texturaSaida_;
    sf::Texture texturaSaidaAtiva_;
    sf::Texture texturaShuriken_;
    sf::Texture texturaFogo_;
    sf::Texture texturaSerra_;
    sf::Texture texturaEspinhos_;
    sf::Texture texturaBolaEspinhos_;
    sf::Texture texturaPlataformaMovel_;
    sf::Texture texturaCorrente_;
    sf::Texture texturasInimigosParados_[3];
    sf::Texture texturasInimigosCorrendo_[3];
    sf::Texture texturasCaixas_[3];
    sf::Texture texturasQuebraCaixas_[3];
    sf::Texture texturasFrutas_[8];

    sf::Sprite fundo_;
    sf::Sprite botaoJogar_;
    sf::Sprite inicio_;
    sf::Sprite checkpoint_;
    sf::Sprite saida_;
    Gerenciadores::Camera camera_;
    sf::View vistaMundo_;
    sf::View vistaInterface_;
    sf::RectangleShape barraHud_;

    std::vector<sf::Sprite> tiles_;
    std::vector<sf::FloatRect> solidosEstaticos_;
    std::vector<sf::FloatRect> plataformasAereas_;
    std::vector<Caixa> caixas_;
    std::vector<Fruta> frutas_;
    std::vector<Moeda> moedas_;
    std::vector<Perigo> perigos_;
    std::vector<PlataformaMovel> plataformasMoveis_;
    std::vector<Inimigo> inimigos_;
    Shuriken shurikens_[6];
    Gerenciadores::Gerenciador_Persistencia persistencia_;
    std::vector<Gerenciadores::RegistroRanking> ranking_;
    std::string nomeJogador_;
    std::string mensagemStatus_;

    sf::Vector2f pontoInicial_;
    sf::Vector2f pontoCheckpoint_;
    float larguraNivel_;
    float cameraX_;
    float tempoInvulneravel_;
    float tempoDesdeDisparo_;
    float tempoInicio_;
    float tempoCheckpoint_;
    float tempoSaida_;
    unsigned int faseSelecionada_;
    unsigned int quadroInicio_;
    unsigned int quadroCheckpoint_;
    unsigned int quadroSaida_;
    unsigned int frutasColetadas_;
    unsigned int moedasColetadas_;
    bool checkpointAtivo_;
    bool pontuacaoRegistrada_;

    void carregarTextura(sf::Texture& textura, const std::string& caminho);
    void carregarAssets();
    void construirFase();
    void adicionarTile(
        unsigned int colunaAtlas,
        unsigned int linhaAtlas,
        float x,
        float y
    );
    void adicionarChao(
        unsigned int inicio,
        unsigned int fim,
        unsigned int linha
    );
    void adicionarPlataforma(
        unsigned int inicio,
        unsigned int fim,
        unsigned int linha
    );
    void adicionarCaixa(unsigned int coluna, unsigned int linha, unsigned int tipo);
    void adicionarFruta(
        unsigned int coluna,
        unsigned int linha,
        unsigned int tipo
    );
    void adicionarMoeda(unsigned int coluna, unsigned int linha);
    void adicionarFrutaNaPosicao(
        float x,
        float y,
        unsigned int tipo,
        bool bonus
    );
    void adicionarPerigo(
        const sf::Texture& textura,
        float x,
        float y,
        int larguraQuadro,
        int alturaQuadro,
        unsigned int quantidadeQuadros,
        float escala,
        float duracaoQuadro
    );
    void selecionarFase(unsigned int fase);
    void adicionarPlataformaMovel(
        unsigned int fase,
        float x,
        float y,
        float distancia
    );
    void adicionarInimigo(
        unsigned int tipo,
        unsigned int fase,
        float x,
        bool boss
    );

    void reiniciarFase();
    void atualizarAnimacoes(float tempoQuadro);
    void atualizarCaixas(float tempoQuadro);
    void atualizarFrutas(float tempoQuadro);
    void atualizarPerigos(float tempoQuadro);
    void atualizarPlataformasMoveis(float tempoQuadro);
    void atualizarInimigos(float tempoQuadro);
    void atualizarShurikens(float tempoQuadro);
    void atualizarVistaInterface();
    void atualizarCamera();
    void dispararShuriken();
    void quebrarCaixa(Caixa& caixa);
    void receberDano();
    bool salvarJogo();
    bool carregarJogo();
    void atualizarRanking();
    void atualizarNomeJogador();

    void desenharMundo();
    void desenharHud();
    void desenharOverlay(
        const std::string& titulo,
        const std::string& linha1,
        const std::string& linha2
    );
    void desenharTexto(
        const std::string& texto,
        float x,
        float y,
        float escala,
        const sf::Color& cor
    );
    void desenharTextoCentralizado(
        const std::string& texto,
        float y,
        float escala,
        const sf::Color& cor
    );

    public:
        explicit Fase1(Gerenciadores::Gerenciador_Grafico& gerenciadorGrafico);
        virtual void executar();
        void atualizar(float tempoQuadro);
        virtual void desenhar();
    };
}

#endif
