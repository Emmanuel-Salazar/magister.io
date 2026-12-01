#include "Esqueleto.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace Magisterio;
using namespace Entidades;
using namespace Personagens;

Esqueleto::Esqueleto(sf::Vector2f pos) :
    Inimigo(1, (65.f + static_cast<float>(std::rand() % 45)) * ((std::rand() % 2 == 0) ? 1.f : -1.f)),
    intervaloTroca(1.2f + static_cast<float>(std::rand() % 23) * 0.1f)
{
    sf::Texture* tex = carregarTextura("assets/esqueleto.png");
    if (tex) {
        tex->setSmooth(false);
        this->figura = new sf::Sprite(*tex);
        float escala = 1.5f;
        figura->setScale({ escala, escala });
        largura = static_cast<float>(tex->getSize().x) * escala;
        altura = static_cast<float>(tex->getSize().y) * escala;
    }

    coordenada.setPosicao(pos);
    coordAnt.setPosicao(pos);
    if (figura)
        figura->setPosition(pos);
}

Esqueleto::~Esqueleto() = default;


void Esqueleto::executar() {
    if (relogioTrocaDirecao.getElapsedTime().asSeconds() >= intervaloTroca) {
        if (std::rand() % 2 == 0)
            velocidade = -velocidade;
        intervaloTroca = 1.2f + static_cast<float>(std::rand() % 23) * 0.1f;
        relogioTrocaDirecao.restart();
    }

    mover();

    if (figura) {
        float texW = static_cast<float>(figura->getTexture().getSize().x);
        float escalaY = figura->getScale().y;
        if (velocidade >= 0.f) {
            figura->setOrigin({ 0.f, 0.f });
            figura->setScale({ std::abs(escalaY), escalaY });
        }
        else {
            figura->setOrigin({ texW, 0.f });
            figura->setScale({ -std::abs(escalaY), escalaY });
        }
    }
}

void Esqueleto::mover() {
    float dt = relogioMovimento.restart().asSeconds();
    if (dt > 0.05f)
        dt = 0.05f;

    sf::Vector2f pos = getCoordenada();
    pos.x += velocidade * dt;

    velY += gravidade * dt;
    pos.y += velY * dt;

    if (pos.x < limiteMinX) {
        pos.x = limiteMinX;
        if (velocidade < 0.f)
            velocidade = -velocidade;
    }
    else if (pos.x + largura > limiteMaxX) {
        pos.x = limiteMaxX - largura;
        if (pos.x < limiteMinX)
            pos.x = limiteMinX;
        if (velocidade > 0.f)
            velocidade = -velocidade;
    }

    if (pos.y + altura >= 585.f) {
        pos.y = 585.f - altura;
        velY = 0.f;
    }

    setCoordenada(pos);
}

void Esqueleto::salvar() {
    if (numVidas <= 0)
        return;
    salvarDataBuffer();
    if (buffer && buffer->is_open()) {
        sf::Vector2f pos = getCoordenada();
        (*buffer) << "ESQUELETO " << pos.x << ' ' << pos.y << ' '
                  << numVidas << ' ' << velocidade << ' ' << velY << ' '
                  << limiteMinX << ' ' << limiteMaxX << '\n';
        buffer->close();
    }
}

void Esqueleto::danificar(Jogador* pJogador) {
    if (!pJogador)
        return;

    int idx = indiceJogador(pJogador);
    if (!jaCausouDano[idx] || relogioDano[idx].getElapsedTime().asSeconds() >= 1.0f) {
        (*pJogador)--;
        jaCausouDano[idx] = true;
        relogioDano[idx].restart();
        std::cout << "[Esqueleto] Jogador atingido pelo esqueleto! Vidas restantes: "
                  << pJogador->getNumVidas() << std::endl;
    }
}
