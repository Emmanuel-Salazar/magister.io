#pragma once

#ifndef _MENU_HPP_
#define _MENU_HPP_

#include "stdafx.hpp"
#include "Ente.hpp"

namespace Magisterio {

    class Jogo;

    enum class OpcaoMenu {
        Nenhuma,
        JogarFase1,
        JogarFase2,
        CarregarJogo,
        Ranking,
        ComoJogar,
        Retomar,
        Sair,
        Iniciar1Jogador,
        Iniciar2Jogadores,
        ConfirmarSaida,
        CancelarSaida,
        SalvarPartida,
        VoltarMenuFaseConcluida,
        AvancarFase2
    };

    enum class TelaMenu {
        Principal,
        SelecaoJogadores,
        EntradaNomes,
        Ranking,
        ComoJogar
    };

    class Menu : public Ente {
    private:
        Jogo* pJogo;
        bool visivel;
        bool confirmandoSaida;
        bool mostrandoFimFase1;
        TelaMenu telaAtual;
        unsigned int opcaoSelecionada;
        unsigned int opcaoJogadores;
        unsigned int opcaoConfirmacao; // 0 = Continuar, 1 = Salvar, 2 = Sair
        unsigned int opcaoFimFase1;
        bool pedindoDoisJogadores;
        int campoNomeAtivo; // 0 = Jogador 1, 1 = Jogador 2
        std::string nomeJogador1;
        std::string nomeJogador2;

        list<std::optional<sf::Text>> opcoesMenu;

        sf::RectangleShape botaoFase1;
        sf::RectangleShape botaoFase2;
        sf::RectangleShape botaoCarregar;
        sf::RectangleShape botaoRanking;
        sf::RectangleShape botaoComoJogar;
        sf::RectangleShape botaoSair;

        // Tela de selecao de jogadores (1 ou 2)
        sf::RectangleShape botao1Jogador;
        sf::RectangleShape botao2Jogadores;
        sf::RectangleShape botaoVoltarJogadores;
        std::optional<sf::Text> textoTituloJogadores;
        std::optional<sf::Text> texto1Jogador;
        std::optional<sf::Text> texto2Jogadores;
        std::optional<sf::Text> textoVoltarJogadores;
        std::optional<sf::Text> textoControlesJogadores;

        // Tela de entrada de nomes
        sf::RectangleShape caixaNomes;
        sf::RectangleShape campoNome1;
        sf::RectangleShape campoNome2;
        sf::RectangleShape botaoVoltarNomes;
        sf::RectangleShape botaoIniciarNomes;
        std::optional<sf::Text> textoTituloNomes;
        std::optional<sf::Text> textoLabelNome1;
        std::optional<sf::Text> textoLabelNome2;
        std::optional<sf::Text> textoVoltarNomes;
        std::optional<sf::Text> textoIniciarNomes;

        // Tela de ranking (memoria local)
        sf::RectangleShape caixaRanking;
        sf::RectangleShape botaoVoltarRanking;
        std::optional<sf::Text> textoTituloRanking;
        std::optional<sf::Text> textoVoltarRanking;

        // Tela de como jogar
        std::optional<sf::Sprite> spriteComoJogar;

        sf::RectangleShape fundoConfirmacao;
        sf::RectangleShape caixaConfirmacao;
        sf::RectangleShape botaoRecusar;
        sf::RectangleShape botaoSalvar;
        sf::RectangleShape botaoAceitar;

        std::optional<sf::Text> textoTituloConfirmacao;
        std::optional<sf::Text> textoAvisoConfirmacao;
        std::optional<sf::Text> textoRecusar;
        std::optional<sf::Text> textoSalvar;
        std::optional<sf::Text> textoAceitar;

        sf::RectangleShape botaoVoltarMenuFase1;
        sf::RectangleShape botaoSeguirFase2;
        std::optional<sf::Text> textoTituloFimFase1;
        std::optional<sf::Text> textoAvisoFimFase1;
        std::optional<sf::Text> textoVoltarMenuFase1;
        std::optional<sf::Text> textoSeguirFase2;

        sf::Font fonte;

     public:
        Menu();
        ~Menu() override;

        void setJogo(Jogo* pJ);
        void executar() override;
        void mostrar();
        void ocultar();
        bool estaVisivel() const;
        void mostrarSelecaoJogadores();
        void mostrarEntradaNomes(bool doisJogadores);
        void mostrarRanking();
        void mostrarComoJogar();
        void voltarPrincipal();
        const std::string& getNomeJogador1() const;
        const std::string& getNomeJogador2() const;
        OpcaoMenu processarEvento(const sf::Event& evento);
        void desenhar(sf::RenderTarget& destino) override;

        void mostrarConfirmacaoSaida();
        void ocultarConfirmacaoSaida();
        bool estaConfirmandoSaida() const;
        OpcaoMenu processarEventoConfirmacao(const sf::Event& evento);
        void desenharConfirmacao(sf::RenderWindow& destino);

        void mostrarFimFase1();
        void ocultarFimFase1();
        bool estaMostrandoFimFase1() const;
        OpcaoMenu processarEventoFimFase1(const sf::Event& evento);
        void desenharFimFase1(sf::RenderWindow& destino);
    };
}
#endif