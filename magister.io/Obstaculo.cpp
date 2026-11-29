#include "Obstaculo.hpp"
#include "Jogador.hpp"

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

void Obstaculo::salvar() {}

bool Obstaculo::getDanoso() const {
	return danoso;
}

bool Obstaculo::getSolido() const {
	return solido;
}
