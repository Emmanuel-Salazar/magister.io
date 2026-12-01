#include "Goblin.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace Magisterio;
using namespace Entidades;
using namespace Personagens;

Goblin::Goblin(sf::Vector2f pos, float raioPerseguicao) :
    Inimigo(2, 45.f + static_cast<float>(std::rand() % 20)),
    raio(raioPerseguicao)
{
    sf::Texture* tex = carregarTextura("assets/goblin.png");
    if (tex) {
        tex->setSmooth(false);
        this->figura = new sf::Sprite(*tex);
        float escala = 1.8f;
        figura->setScale({ escala, escala });
        largura = static_cast<float>(tex->getSize().x) * escala;
        altura = static_cast<float>(tex->getSize().y) * escala;
    }

    coordenada.setPosicao(pos);
    coordAnt.setPosicao(pos);
    if (figura)
        figura->setPosition(pos);
}

Goblin::~Goblin() = default;

void Goblin::executar() {
    direcaoX = 0;

    if (pAlvo) {
        sf::Vector2f posGoblin = getCoordenada();
        sf::Vector2f posAlvo = pAlvo->getCoordenada();
        float dx = posAlvo.x - posGoblin.x;
        float dy = posAlvo.y - posGoblin.y;

        if (std::hypot(dx, dy) <= raio) {
            if (dx > 8.f) {
                direcaoX = 1;
                if (figura) {
                    float escalaY = figura->getScale().y;
                    figura->setOrigin({ 0.f, 0.f });
                    figura->setScale({ std::abs(escalaY), escalaY });
                }
            }
            else if (dx < -8.f) {
                direcaoX = -1;
                if (figura) {
                    float texW = static_cast<float>(figura->getTexture().getSize().x);
                    float escalaY = figura->getScale().y;
                    figura->setOrigin({ texW, 0.f });
                    figura->setScale({ -std::abs(escalaY), escalaY });
                }
            }
        }
    }

    mover();
}

void Goblin::mover() {
    float dt = relogioMovimento.restart().asSeconds();
    if (dt > 0.05f)
        dt = 0.05f;

    sf::Vector2f posGoblin = getCoordenada();
    posGoblin.x += static_cast<float>(direcaoX) * velocidade * dt;

    // Gravidade
    velY += gravidade * dt;
    posGoblin.y += velY * dt;

    if (posGoblin.x < 10.f)
        posGoblin.x = 10.f;
    else if (posGoblin.x + largura > 790.f)
        posGoblin.x = 790.f - largura;

    if (posGoblin.y + altura >= 585.f) {
        posGoblin.y = 585.f - altura;
        velY = 0.f;
    }

    setCoordenada(posGoblin);
}

void Goblin::salvar() {
    if (numVidas <= 0)
        return;
    salvarDataBuffer();
    if (buffer && buffer->is_open()) {
        sf::Vector2f pos = getCoordenada();
        (*buffer) << "GOBLIN " << pos.x << ' ' << pos.y << ' '
                  << numVidas << ' ' << velocidade << ' ' << velY << ' '
                  << limiteMinX << ' ' << limiteMaxX << ' ' << raio << '\n';
        buffer->close();
    }
}

void Goblin::danificar(Jogador* pJogador) {
    if (!pJogador)
        return;

    int idx = indiceJogador(pJogador);
    if (!jaCausouDano[idx] || relogioDano[idx].getElapsedTime().asSeconds() >= 1.0f) {
        (*pJogador)--;
        jaCausouDano[idx] = true;
        relogioDano[idx].restart();
        std::cout << "[Goblin] Jogador atingido pelo goblin! Vidas restantes: "
                  << pJogador->getNumVidas() << std::endl;
    }
}

float Goblin::getRaio() const {
    return raio;
}

void Goblin::setRaio(float r) {
    if (r >= 0.f)
        raio = r;
}
