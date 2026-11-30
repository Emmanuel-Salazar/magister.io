#include "Obstaculo.hpp"
#include "Jogador.hpp"
#include "Plataforma.hpp"
#include "Gelo.hpp"
#include "Lava.hpp"

using namespace Magisterio;
using namespace Entidades;
using namespace Obstaculos;

Obstaculo::Obstaculo() : danoso(false), solido(true) {}

Obstaculo::~Obstaculo() = default;

int Obstaculo::indiceJogador(const Personagens::Jogador* pJogador) const {
	return (pJogador && pJogador->getIdJogador() == 2) ? 1 : 0;
}

void Obstaculo::executar() {
	if (figura)
		figura->setPosition(coordenada.getPosicao());
}

void Obstaculo::salvar() {
	salvarDataBuffer();
	if (!buffer || !buffer->is_open())
		return;

	sf::Vector2f pos = getCoordenada();
	if (const auto* pPlat = dynamic_cast<const Plataforma*>(this)) {
		(*buffer) << "PLATAFORMA " << pos.x << ' ' << pos.y << ' ' << pPlat->getLargura() << '\n';
	}
	else if (const auto* pGelo = dynamic_cast<const Gelo*>(this)) {
		(*buffer) << "GELO " << pos.x << ' ' << pos.y << ' ' << pGelo->getAtrito() << '\n';
	}
	else if (const auto* pLava = dynamic_cast<const Lava*>(this)) {
		(*buffer) << "LAVA " << pos.x << ' ' << pos.y << ' ' << pLava->getDanosidade() << '\n';
	}
	buffer->close();
}

bool Obstaculo::getDanoso() const {
	return danoso;
}

bool Obstaculo::getSolido() const {
	return solido;
}
