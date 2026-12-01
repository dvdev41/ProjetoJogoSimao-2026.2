#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>

namespace Fases
{
    using namespace Fase1Detalhes;

void Fase1::selecionarFase(unsigned int fase)
{
    faseSelecionada_ = fase == 2 ? 2 : 1;
    sementeAleatoria_ = gerarSementeAleatoria();
    construirFase();
    reiniciarFase();
    estado_ = Jogando;
    atualizarCamera();
}

void Fase1::reiniciarFase()
{
    sapoNinja_.setVidas(3);
    sapoNinja_.setPontos(0);
    frutasColetadas_ = 0;
    checkpointAtivo_ = false;
    pontuacaoRegistrada_ = false;
    mensagemStatus_.clear();
    tempoInvulneravel_ = 0.0f;
    tempoDesdeDisparo_ = 1.0f;
    pontoCheckpoint_ = pontoInicial_;
    cameraX_ = 0.0f;

    sapoNinja_.reiniciar(pontoInicial_.x, pontoInicial_.y);

    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        Caixa& caixa = caixas_[rangeIndex];
        caixa.ativa = true;
        caixa.quebrando = false;
        caixa.quadro = 0;
        caixa.tempoAnimacao = 0.0f;
        caixa.sprite.setTexture(texturasCaixas_[caixa.tipo], true);
        caixa.sprite.setTextureRect(sf::IntRect(0, 0, 28, 24));
        caixa.sprite.setScale(2.0f, 2.0f);
    }
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        Fruta& fruta = frutas_[rangeIndex];
        fruta.ativa = !fruta.bonus;
        fruta.quadro = 0;
        fruta.tempoAnimacao = 0.0f;
        fruta.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    }
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        plataforma.quadro = 0;
        plataforma.tempoAnimacao = 0.0f;
        plataforma.deslocamentoJogadorX = 0.0f;
        plataforma.jogadorEmCima = false;
        plataforma.sprite.setTextureRect(sf::IntRect(0, 0, 32, 8));
        if (plataforma.circular)
        {
            plataforma.angulo = plataforma.anguloInicial;
            const sf::FloatRect limites =
                plataforma.sprite.getGlobalBounds();
            plataforma.sprite.setPosition(
                plataforma.centroX +
                    std::cos(plataforma.angulo) * plataforma.raio -
                    limites.width * 0.5f,
                plataforma.centroY +
                    std::sin(plataforma.angulo) * plataforma.raio -
                    limites.height * 0.5f
            );
        }
        else
        {
            plataforma.velocidadeX = 120.0f;
            plataforma.sprite.setPosition(
                plataforma.inicioX,
                plataforma.sprite.getPosition().y
            );
        }
    }
    for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
    {
        Inimigo& inimigo = *inimigos_[rangeIndex];
        inimigo.setVidas(static_cast<int>(inimigo.getVidasMaximas()));
        inimigo.quadro = 0;
        inimigo.velocidadeVertical = 0.0f;
        inimigo.tempoAnimacao = 0.0f;
        inimigo.tempoPulo = 0.0f;
        inimigo.tempoDisparo = 0.0f;
        inimigo.ativo = !inimigo.aguardandoChefeAnterior;
        inimigo.patrulhando = false;
        inimigo.olhandoParaEsquerda = false;
        inimigo.sprite.setTexture(texturasInimigosParados_[inimigo.tipo], true);
        inimigo.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
        inimigo.sprite.setPosition(
            (inimigo.limiteEsquerda + inimigo.limiteDireita) * 0.5f,
            inimigo.posicaoBaseY
        );
    }
    for (std::size_t rangeIndex = 0; rangeIndex < 12; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        shuriken.ativo = false;
        shuriken.quadro = 0;
        shuriken.tempoAnimacao = 0.0f;
    }

    checkpoint_.setTexture(texturaCheckpoint_, true);
    checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    saida_.setTexture(texturaSaida_, true);
    saida_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    quadroInicio_ = 0;
    quadroCheckpoint_ = 0;
    quadroSaida_ = 0;
    tempoInicio_ = 0.0f;
    tempoCheckpoint_ = 0.0f;
    tempoSaida_ = 0.0f;
}

void Fase1::atualizar(float tempoQuadro)
{
    tempoQuadro = std::min(tempoQuadro, 0.1f);
    setTempoQuadro(tempoQuadro);
    atualizarAnimacoes(tempoQuadro);

    const Comandos comandos = capturarComandos();
    if (atualizarEstadosDeMenu(comandos) ||
        atualizarPausa(comandos) ||
        atualizarResultado(comandos))
    {
        return;
    }

    atualizarPartida(tempoQuadro, comandos);
}

Fase1::Comandos Fase1::capturarComandos()
{
    Comandos comandos;
    comandos.enter =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Enter);
    comandos.espaco =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Space);
    comandos.escape =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Escape);
    comandos.reiniciar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::R);
    comandos.voltarMenu =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::M);
    comandos.atirar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::F);
    comandos.fase1 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num1);
    comandos.fase2 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num2);
    atualizarVistaInterface();
    comandos.tecla3 =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::Num3);
    comandos.salvar =
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::S);
    comandos.carregar = estado_ == Pausada &&
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::L);
    comandos.carregarMenu = estado_ == MenuPrincipal &&
        gerenciadorGrafico_.consumirPressionamentoTecla(sf::Keyboard::F6);
    comandos.clicou = gerenciadorGrafico_.consumirCliqueMouse(
        comandos.posicaoClique,
        vistaInterface_
    );
    return comandos;
}

bool Fase1::atualizarEstadosDeMenu(const Comandos& comandos)
{
    if (estado_ == MenuPrincipal)
    {
        atualizarNomeJogador();
        if (comandos.escape)
        {
            gerenciadorGrafico_.fechar();
        }
        else if (comandos.carregarMenu)
        {
            if (carregarJogo())
            {
                mensagemStatus_ = "JOGO CARREGADO";
                estado_ = Jogando;
            }
            else
            {
                mensagemStatus_ = "SAVE INEXISTENTE OU INVALIDO";
            }
        }
        else if (comandos.enter || comandos.espaco || comandos.clicou)
        {
            estado_ = SelecaoFase;
        }
        else if (comandos.tecla3)
        {
            atualizarRanking();
            estado_ = Ranking;
        }
        atualizarCamera();
        return true;
    }

    if (estado_ == Ranking)
    {
        if (comandos.enter || comandos.espaco ||
            comandos.escape || comandos.clicou)
        {
            estado_ = MenuPrincipal;
        }
        atualizarCamera();
        return true;
    }

    if (estado_ == SelecaoFase)
    {
        if (comandos.fase1 || comandos.fase2)
        {
            selecionarFase(comandos.fase2 ? 2 : 1);
            return true;
        }
        else if (comandos.clicou &&
                 comandos.posicaoClique.y >= 215.0f &&
                 comandos.posicaoClique.y < 275.0f)
        {
            selecionarFase(1);
            return true;
        }
        else if (comandos.clicou &&
                 comandos.posicaoClique.y >= 275.0f &&
                 comandos.posicaoClique.y < 340.0f)
        {
            selecionarFase(2);
            return true;
        }
        else if (comandos.enter || comandos.espaco)
        {
            selecionarFase(1);
            return true;
        }
        else if (comandos.escape)
        {
            estado_ = MenuPrincipal;
        }
        atualizarCamera();
        return true;
    }

    if (estado_ == Introducao)
    {
        if (comandos.enter || comandos.espaco || comandos.clicou)
        {
            estado_ = Jogando;
        }
        atualizarCamera();
        return true;
    }
    return false;
}

bool Fase1::atualizarPausa(const Comandos& comandos)
{
    if (estado_ != Pausada)
    {
        return false;
    }

    if (comandos.voltarMenu)
    {
        reiniciarFase();
        faseSelecionada_ = 1;
        fundo_.setColor(sf::Color::White);
        estado_ = MenuPrincipal;
    }
    else if (comandos.reiniciar)
    {
        reiniciarFase();
        estado_ = Jogando;
    }
    else if (comandos.salvar)
    {
        mensagemStatus_ =
            salvarJogo() ? "JOGO SALVO" : "ERRO AO SALVAR O JOGO";
    }
    else if (comandos.carregar)
    {
        if (carregarJogo())
        {
            mensagemStatus_ = "JOGO CARREGADO";
            estado_ = Jogando;
        }
        else
        {
            mensagemStatus_ = "SAVE INEXISTENTE OU INVALIDO";
        }
    }
    else if (comandos.escape)
    {
        mensagemStatus_.clear();
        estado_ = Jogando;
    }
    return true;
}

bool Fase1::atualizarResultado(const Comandos& comandos)
{
    if (estado_ != Concluida && estado_ != GameOver)
    {
        return false;
    }

    if (!pontuacaoRegistrada_)
    {
        const bool salvouPontuacao = persistencia_.salvarPontuacao(
            nomeJogador_,
            sapoNinja_.getPontos()
        );
        if (!salvouPontuacao)
        {
            mensagemStatus_ = "ERRO AO SALVAR RANKING";
        }
        pontuacaoRegistrada_ = true;
    }
    if (comandos.enter)
    {
        if (estado_ == Concluida && faseSelecionada_ == 1)
        {
            selecionarFase(2);
        }
        else
        {
            reiniciarFase();
            estado_ = Introducao;
        }
    }
    return true;
}

void Fase1::atualizarPartida(float tempoQuadro, const Comandos& comandos)
{
    if (comandos.escape)
    {
        estado_ = Pausada;
        return;
    }
    if (comandos.reiniciar)
    {
        reiniciarFase();
        estado_ = Jogando;
        return;
    }

    tempoDesdeDisparo_ += tempoQuadro;
    if (tempoInvulneravel_ > 0.0f)
    {
        tempoInvulneravel_ =
            std::max(0.0f, tempoInvulneravel_ - tempoQuadro);
    }

    std::vector<sf::FloatRect> solidos = solidosEstaticos_;
    std::vector<sf::FloatRect> limitesCaixas;
    for (std::size_t rangeIndex = 0; rangeIndex < caixas_.size(); ++rangeIndex)
    {
        const Caixa& caixa = caixas_[rangeIndex];
        if (caixa.ativa && !caixa.quebrando)
        {
            limitesCaixas.push_back(limitesVisiveisCaixa(caixa.sprite));
        }
    }

    std::vector<sf::FloatRect> plataformas = plataformasAereas_;
    for (std::size_t rangeIndex = 0;
         rangeIndex < plataformasMoveis_.size();
         ++rangeIndex)
    {
        const PlataformaMovel& plataforma = plataformasMoveis_[rangeIndex];
        if (plataforma.fase == faseSelecionada_)
        {
            const sf::FloatRect limites =
                plataforma.sprite.getGlobalBounds();
            plataformas.push_back(
                sf::FloatRect(limites.left, limites.top, limites.width, 2.0f)
            );
        }
    }

    sapoNinja_.configurarExecucao(
        tempoQuadro,
        larguraNivel_,
        solidos,
        plataformas,
        limitesCaixas
    );
    lista_ents_.percorrer();
    atualizarPlataformasMoveis(tempoQuadro);
    atualizarInimigos(tempoQuadro);

    const sf::FloatRect limitesSapo = sapoNinja_.getLimites();
    for (std::size_t rangeIndex = 0; rangeIndex < frutas_.size(); ++rangeIndex)
    {
        Fruta& fruta = frutas_[rangeIndex];
        if (fruta.ativa &&
            GC_.verificarColisao(
                limitesSapo,
                fruta.sprite.getGlobalBounds()
            ))
        {
            fruta.ativa = false;
            ++frutasColetadas_;
            sapoNinja_.adicionarPontos(10);
        }
    }
    if (!checkpointAtivo_ &&
        GC_.verificarColisao(
            limitesSapo,
            checkpoint_.getGlobalBounds()
        ))
    {
        checkpointAtivo_ = true;
        const float posicaoRespawnX =
            checkpoint_.getPosition().x + TAMANHO_TILE;
        pontoCheckpoint_ = sf::Vector2f(
            posicaoRespawnX,
            obterAlturaSuperficie(posicaoRespawnX + 32.0f) - 64.0f
        );
        checkpoint_.setTexture(texturaCheckpointAtivo_, true);
        checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
        quadroCheckpoint_ = 0;
    }

    if (tempoInvulneravel_ <= 0.0f)
    {
        for (std::size_t rangeIndex = 0; rangeIndex < perigos_.size(); ++rangeIndex)
        {
            const Perigo& perigo = perigos_[rangeIndex];
            if (GC_.verificarColisao(limitesSapo, perigo.limites))
            {
                receberDano();
                break;
            }
        }
        for (std::size_t rangeIndex = 0;
             rangeIndex < inimigos_.size() && estado_ == Jogando;
             ++rangeIndex)
        {
            Inimigo& inimigo = *inimigos_[rangeIndex];
            if (inimigo.ativo &&
                (inimigo.fase == 0 || inimigo.fase == faseSelecionada_) &&
                GC_.verificarColisao(
                    limitesSapo,
                    limitesDeColisao(inimigo.sprite)
                ))
            {
                inimigo.danificar(&sapoNinja_);
                receberDano(true);
                break;
            }
        }
    }

    if (estado_ == Jogando &&
        sapoNinja_.getPosicao().y >
            ALTURA_NIVEL_TILES * TAMANHO_TILE + 48.0f)
    {
        receberDano();
    }

    if (estado_ == Jogando &&
        (comandos.atirar || comandos.clicou) &&
        tempoDesdeDisparo_ >= 0.2f)
    {
        dispararShuriken();
    }
    if (estado_ == Jogando)
    {
        atualizarShurikens(tempoQuadro);
    }

    if (estado_ == Jogando &&
        GC_.verificarColisao(
            limitesSapo,
            saida_.getGlobalBounds()
        ))
    {
        bool bossDerrotado = true;
        for (std::size_t rangeIndex = 0; rangeIndex < inimigos_.size(); ++rangeIndex)
        {
            const Inimigo& inimigo = *inimigos_[rangeIndex];
            if (inimigo.boss &&
                inimigo.fase == faseSelecionada_ &&
                inimigo.ativo)
            {
                bossDerrotado = false;
                break;
            }
        }
        if (bossDerrotado)
        {
            estado_ = Concluida;
            saida_.setTexture(texturaSaidaAtiva_, true);
            saida_.setTextureRect(sf::IntRect(0, 0, 64, 64));
            quadroSaida_ = 0;
        }
    }

    atualizarCamera();
}

void Fase1::atualizarVistaInterface()
{
    const unsigned int larguraJanela =
        gerenciadorGrafico_.getLarguraJanela();
    const unsigned int alturaJanela =
        gerenciadorGrafico_.getAlturaJanela();
    if (larguraJanela == 0 || alturaJanela == 0)
    {
        return;
    }

    const float proporcaoJanela =
        static_cast<float>(larguraJanela) / alturaJanela;
    const float proporcaoInterface =
        LARGURA_INTERFACE / ALTURA_INTERFACE;
    sf::FloatRect viewport(0.0f, 0.0f, 1.0f, 1.0f);
    if (proporcaoJanela > proporcaoInterface)
    {
        viewport.width = proporcaoInterface / proporcaoJanela;
        viewport.left = (1.0f - viewport.width) * 0.5f;
    }
    else
    {
        viewport.height = proporcaoJanela / proporcaoInterface;
        viewport.top = (1.0f - viewport.height) * 0.5f;
    }

    vistaInterface_.reset(
        sf::FloatRect(0.0f, 0.0f, LARGURA_INTERFACE, ALTURA_INTERFACE)
    );
    vistaInterface_.setViewport(viewport);
    vistaMundo_.setViewport(viewport);
}

void Fase1::atualizarCamera()
{
    atualizarVistaInterface();
    const float centroJogador =
        sapoNinja_.getLimites().left +
        sapoNinja_.getLimites().width * 0.5f;
    cameraX_ = std::max(
        0.0f,
        std::min(
            centroJogador - LARGURA_INTERFACE * 0.4f,
            larguraNivel_ - LARGURA_INTERFACE
        )
    );
    vistaMundo_.reset(
        sf::FloatRect(
            cameraX_,
            0.0f,
            LARGURA_INTERFACE,
            ALTURA_INTERFACE
        )
    );
    vistaMundo_.setViewport(vistaInterface_.getViewport());
}

void Fase1::dispararShuriken()
{
    for (std::size_t rangeIndex = 0; rangeIndex < 6; ++rangeIndex)
    {
        Shuriken& shuriken = shurikens_[rangeIndex];
        if (shuriken.ativo)
        {
            continue;
        }

        const sf::FloatRect limitesSapo = sapoNinja_.getLimites();
        const bool olhandoParaEsquerda =
            sapoNinja_.olhandoParaEsquerda();
        shuriken.ativo = true;
        shuriken.velocidadeX = olhandoParaEsquerda ? -620.0f : 620.0f;
        shuriken.velocidadeY = 0.0f;
        shuriken.doJogador = true;
        shuriken.quadro = 0;
        shuriken.tempoAnimacao = 0.0f;
        shuriken.sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
        shuriken.sprite.setRotation(0.0f);
        shuriken.sprite.setPosition(
            limitesSapo.left +
                (olhandoParaEsquerda ? -8.0f : limitesSapo.width + 8.0f),
            limitesSapo.top + limitesSapo.height * 0.48f
        );
        tempoDesdeDisparo_ = 0.0f;
        return;
    }
}

void Fase1::quebrarCaixa(Caixa& caixa)
{
    caixa.quebrando = true;
    caixa.quadro = 0;
    caixa.tempoAnimacao = 0.0f;
    caixa.sprite.setTexture(texturasQuebraCaixas_[caixa.tipo], true);
    caixa.sprite.setTextureRect(sf::IntRect(0, 0, 28, 24));
    sapoNinja_.adicionarPontos(100);
}

void Fase1::receberDano(bool vidaJaRemovida)
{
    if (tempoInvulneravel_ > 0.0f || estado_ != Jogando)
    {
        return;
    }

    if (!vidaJaRemovida)
    {
        sapoNinja_.receberDano();
    }
    if (sapoNinja_.getVidas() == 0)
    {
        estado_ = GameOver;
        return;
    }

    sapoNinja_.reiniciar(pontoCheckpoint_.x, pontoCheckpoint_.y);
    tempoInvulneravel_ = 1.5f;
}

void Fase1::atualizarNomeJogador()
{
    if (gerenciadorGrafico_.consumirPressionamentoTecla(
            sf::Keyboard::BackSpace
        ))
    {
        if (!nomeJogador_.empty())
        {
            nomeJogador_.resize(nomeJogador_.size() - 1);
        }
        return;
    }

    if (nomeJogador_.size() >= 12)
    {
        return;
    }

    const sf::Keyboard::Key letras[] = {
        sf::Keyboard::A, sf::Keyboard::B, sf::Keyboard::C,
        sf::Keyboard::D, sf::Keyboard::E, sf::Keyboard::F,
        sf::Keyboard::G, sf::Keyboard::H, sf::Keyboard::I,
        sf::Keyboard::J, sf::Keyboard::K, sf::Keyboard::L,
        sf::Keyboard::M, sf::Keyboard::N, sf::Keyboard::O,
        sf::Keyboard::P, sf::Keyboard::Q, sf::Keyboard::R,
        sf::Keyboard::S, sf::Keyboard::T, sf::Keyboard::U,
        sf::Keyboard::V, sf::Keyboard::W, sf::Keyboard::X,
        sf::Keyboard::Y, sf::Keyboard::Z
    };
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (gerenciadorGrafico_.consumirPressionamentoTecla(letras[i]))
        {
            nomeJogador_.push_back(static_cast<char>('A' + i));
        }
    }
}
}
