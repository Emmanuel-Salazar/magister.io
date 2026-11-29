#include "Plataforma.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"

using namespace Magisterio;
using namespace Entidades;
using namespace Obstaculos;
using namespace Personagens;

Plataforma::Plataforma(sf::Vector2f pos, float larg) :
    Obstaculo(),
    largura(larg)
{
	danoso = false;

    sf::Texture* tex = carregarTextura("assets/plataforma.png");
    if (tex) {
        figura = new sf::Sprite(*tex);
        float larguraTex = static_cast<float>(tex->getSize().x); // 64px
        float alturaTex = static_cast<float>(tex->getSize().y);  // 14px
        float escalaX = (larguraTex > 0.f) ? (this->largura / larguraTex) : 2.5f;
        float escalaY = 2.5f;
		//para aumentar o tamanho da plataforma usando a largura configurada
        figura->setScale({ escalaX, escalaY });
        Ente::largura = this->largura;
        altura = alturaTex * escalaY;
    }
    else {
        Ente::largura = this->largura;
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
    if (!danoso || !pJogador)
        return;

    int idx = indiceJogador(pJogador);
    if (relogioDano[idx].getElapsedTime().asSeconds() >= 1.0f) {
        (*pJogador)--;
        relogioDano[idx].restart();
        std::cout << "[Plataforma] Jogador sofreu dano da plataforma! Vidas restantes: "
                  << pJogador->getNumVidas() << std::endl;
    }
}

float Plataforma::getLargura() const {
    return largura;
}

void Plataforma::setLargura(float larg) {
    if (larg <= 0.f)
        return;

    largura = larg;
    Ente::largura = larg;

    if (figura) {
        float larguraTex = static_cast<float>(figura->getTexture().getSize().x);
        if (larguraTex > 0.f) {
            sf::Vector2f escalaAtual = figura->getScale();
            figura->setScale({ largura / larguraTex, escalaAtual.y });
        }
    }
}
