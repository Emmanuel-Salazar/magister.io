#include "Gelo.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"

using namespace Magisterio;
using namespace Entidades;
using namespace Obstaculos;
using namespace Personagens;

Gelo::Gelo(sf::Vector2f pos, float coefAtrito) : 
    Obstaculo(),
    atrito(coefAtrito)
{
    danoso = false;
	solido = false;

    sf::Texture* tex = carregarTextura("assets/gelo.png");
    if (!tex) {
        tex = carregarTextura("assets/plataforma.png");
    }

    if (tex) {
        figura = new sf::Sprite(*tex);
        float escala = 0.11f;
        if (tex->getSize().x <= 64) {
            escala = 0.8f;
        }
        largura = static_cast<float>(tex->getSize().x) * escala;
        altura = static_cast<float>(tex->getSize().y) * escala;
        figura->setScale({ escala, escala });
    }
    coordenada.setPosicao(pos);
    if (figura)
        figura->setPosition(pos);
}

Gelo::~Gelo() = default;

void Gelo::obstaculizar() {}

void Gelo::executar() {
    Obstaculo::executar();

    if (danoso) {
        if (relogioEstado.getElapsedTime().asSeconds() >= 3.0f) {
            danoso = false;
            if (figura)
                figura->setColor(sf::Color::White);
            relogioSorteio.restart();
        }
        else if (figura) {
            figura->setColor(sf::Color(90, 180, 255));
        }
    }
    else if (relogioSorteio.getElapsedTime().asSeconds() >= 0.5f) {
        relogioSorteio.restart();
        if (std::rand() % 100 == 0) {
            danoso = true;
            relogioEstado.restart();
            if (figura)
                figura->setColor(sf::Color(90, 180, 255));
        }
    }
}

void Gelo::obstaculizar(Jogador* pJogador) {
    if (pJogador) {
        pJogador->setVelocidade(pJogador->getVelocidadePadrao() * atrito);
        int idx = indiceJogador(pJogador);
        if (danoso && !pJogador->estaCongelado() && relogioDano[idx].getElapsedTime().asSeconds() >= 3.0f) {
            pJogador->congelar(2.0f);
            relogioDano[idx].restart();
            std::cout << "[Gelo] Jogador congelado no eixo X por 2s!" << std::endl;
        }
    }
}

float Gelo::getAtrito() const {
    return atrito;
}

void Gelo::setAtrito(float coef) {
    atrito = coef;
}
