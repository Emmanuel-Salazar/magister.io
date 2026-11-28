#include "Plataforma.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"

using namespace Magisterio;
using namespace Entidades;
using namespace Obstaculos;
using namespace Personagens;

Plataforma::Plataforma(sf::Vector2f pos) : Obstaculo() {
	danoso = false;

    sf::Texture* tex = carregarTextura("assets/plataforma.png");
    if (tex) {
        figura = new sf::Sprite(*tex);
        largura = static_cast<float>(tex->getSize().x); // 64px
        altura = static_cast<float>(tex->getSize().y);  // 14px
		//para aumentar o tamanho da plataforma 
        figura->setScale({ 2.5f, 2.5f });
        largura *= 2.5f;
        altura *= 2.5f;
    }
    coordenada.setPosicao(pos);
    if (figura)
        figura->setPosition(pos);
}

Plataforma::~Plataforma() = default;

void Plataforma::obstaculizar() {}

void Plataforma::executar() {
    Obstaculo::executar();

    if (danoso) {
        if (relogioEstado.getElapsedTime().asSeconds() >= 3.0f) {
            danoso = false;
            if (figura)
                figura->setColor(sf::Color::White);
            relogioSorteio.restart();
        }
        else if (figura) {
            figura->setColor(sf::Color(255, 70, 70));
        }
    }
    else if (relogioSorteio.getElapsedTime().asSeconds() >= 0.5f) {
        relogioSorteio.restart();
        if (std::rand() % 100 == 0) {
            danoso = true;
            relogioEstado.restart();
            if (figura)
                figura->setColor(sf::Color(255, 70, 70));
        }
    }
}

void Plataforma::obstaculizar(Personagens::Jogador* pJogador) {
    if (danoso && pJogador && relogioDano.getElapsedTime().asSeconds() >= 1.0f) {
        (*pJogador)--;
        relogioDano.restart();
        std::cout << "[Plataforma] Jogador sofreu dano da plataforma! Vidas restantes: "
                  << pJogador->getNumVidas() << std::endl;
    }
}
