#include "Entidade.hpp"

using namespace Magisterio;
using namespace Entidades;

Entidade::Entidade() : Ente(), buffer(nullptr)
{
}

Entidade::~Entidade()
{
    delete buffer;
    buffer = nullptr;
}

void Entidade::salvarDataBuffer()
{
    if (!buffer)
        buffer = new std::ofstream();
    if (!buffer->is_open())
        buffer->open("save.txt", std::ios::app);
}

void Entidade::desenhar(sf::RenderTarget& destino)
{
    if (figura) {
        figura->setPosition(coordenada.getPosicao());
        destino.draw(*figura);
    }
}

sf::Vector2f Entidade::getCoordenada() const
{
    return coordenada.getPosicao();
}

void Entidade::setCoordenada(sf::Vector2f novaCoordenada)
{
    coordAnt.setPosicao(coordenada.getPosicao());
    coordenada.setPosicao(novaCoordenada);

    if (figura)
        figura->setPosition(novaCoordenada);
}

sf::Vector2f Entidade::getCoordAnt() const
{
    return coordAnt.getPosicao();
}

