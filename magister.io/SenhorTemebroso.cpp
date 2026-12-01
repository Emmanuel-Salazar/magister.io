#include "SenhorTemebroso.hpp"
#include "Jogador.hpp"
#include "Projetil.hpp"
#include "GerenciadorGrafico.hpp"
#include <cmath>
#include <cstdlib>

using namespace Magisterio;
using namespace Entidades;
using namespace Personagens;

SenhorTemebroso::SenhorTemebroso(sf::Vector2f pos) :
    Inimigo(3, 85.f),
    forca(3),
    distanciaAtivacao(350.f),
    ativo(false),
    intervaloDisparo(2.0f + static_cast<float>(std::rand() % 16) * 0.1f)
{
    sf::Texture* tex = carregarTextura("assets/mago_tenebroso.png");
    if (tex) {
        tex->setSmooth(false);
        this->figura = new sf::Sprite(*tex);
        float escala = 1.6f;
        figura->setScale({ escala, escala });
        largura = static_cast<float>(tex->getSize().x) * escala;
        altura = static_cast<float>(tex->getSize().y) * escala;
    }

    coordenada.setPosicao(pos);
    coordAnt.setPosicao(pos);
    if (figura)
        figura->setPosition(pos);
}

SenhorTemebroso::~SenhorTemebroso() = default;

void SenhorTemebroso::executar() {
    direcaoX = 0;

    if (pAlvo) {
        sf::Vector2f posMago = getCoordenada();
        sf::Vector2f posAlvo = pAlvo->getCoordenada();

        float centroMagoX = posMago.x + (largura * 0.5f);
        float centroAlvoX = posAlvo.x + 28.f;
        float dx = centroAlvoX - centroMagoX;
        float dy = posAlvo.y - posMago.y;
        float dist = std::hypot(dx, dy);

        if (!ativo && dist <= distanciaAtivacao) {
            ativo = true;
            relogioDisparo.restart();
        }

        if (ativo) {
            if (dx > 10.f) {
                direcaoX = 1;
                if (figura) {
                    float escalaY = figura->getScale().y;
                    figura->setOrigin({ 0.f, 0.f });
                    figura->setScale({ std::abs(escalaY), escalaY });
                }
            }
            else if (dx < -10.f) {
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

void SenhorTemebroso::mover() {
    float dt = relogioMovimento.restart().asSeconds();
    if (dt > 0.05f)
        dt = 0.05f;

    sf::Vector2f posMago = getCoordenada();
    posMago.x += static_cast<float>(direcaoX) * velocidade * dt;

    velY += gravidade * dt;
    posMago.y += velY * dt;

    if (posMago.x < limiteMinX) {
        posMago.x = limiteMinX;
    }
    else if (posMago.x + largura > limiteMaxX) {
        posMago.x = limiteMaxX - largura;
    }

    if (posMago.y + altura >= 585.f) {
        posMago.y = 585.f - altura;
        velY = 0.f;
    }

    setCoordenada(posMago);
}

void SenhorTemebroso::salvar() {
    if (numVidas <= 0)
        return;
    salvarDataBuffer();
    if (buffer && buffer->is_open()) {
        sf::Vector2f pos = getCoordenada();
        (*buffer) << "SENHOR " << pos.x << ' ' << pos.y << ' '
                  << numVidas << ' ' << velocidade << ' ' << velY << ' '
                  << limiteMinX << ' ' << limiteMaxX << '\n';
        buffer->close();
    }
}

short SenhorTemebroso::getForca() const { return forca; }

Projetil* SenhorTemebroso::tentarDisparar(Jogador* pAlvoAtual) {
    if (pAlvoAtual)
        pAlvo = pAlvoAtual;

    if (!pAlvo || !ativo)
        return nullptr;

    if (relogioDisparo.getElapsedTime().asSeconds() < intervaloDisparo)
        return nullptr;

    relogioDisparo.restart();
    intervaloDisparo = 2.0f + static_cast<float>(std::rand() % 16) * 0.1f;

    sf::Vector2f posMago = getCoordenada();
    sf::Vector2f posAlvo = pAlvo->getCoordenada();

    float dir = (posAlvo.x >= posMago.x) ? 1.f : -1.f;
    float saidaX = (dir >= 0.f) ? (posMago.x + largura) : (posMago.x - 68.f);
    float saidaY = posMago.y + (altura * 0.45f);

    Projetil* pProj = new Projetil(
        { saidaX, saidaY },
        dir * 340.f,
        false,
        static_cast<int>(forca),
        "assets/bola_fogo_mago_tenebroso.png"
    );
    pProj->lancar();
    return pProj;
}
