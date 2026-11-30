#include "Inimigo.hpp"
#include "Jogador.hpp"
#include <iostream>

using namespace Magisterio;
using namespace Entidades;
using namespace Personagens;

Inimigo::Inimigo(int nivel, float vel) :
	Personagem(nivel, vel),
	nivelMaldade(nivel),
	jaCausouDano{ false, false },
	limiteMinX(10.f),
	limiteMaxX(790.f),
	pAlvo(nullptr)
{
}

Inimigo::~Inimigo() = default;

int Inimigo::indiceJogador(const Jogador* pJogador) const {
	return (pJogador && pJogador->getIdJogador() == 2) ? 1 : 0;
}

void Inimigo::salvar() {
	if (numVidas <= 0)
		return;
	salvarDataBuffer();
	if (buffer && buffer->is_open()) {
		sf::Vector2f pos = getCoordenada();
		(*buffer) << "INIMIGO " << pos.x << ' ' << pos.y << ' '
		          << numVidas << ' ' << velocidade << ' ' << velY << ' '
		          << limiteMinX << ' ' << limiteMaxX << '\n';
		buffer->close();
	}
}

void Inimigo::danificar(Jogador* pJogador) {
	if (!pJogador)
		return;

	int idx = indiceJogador(pJogador);
	if (!jaCausouDano[idx] || relogioDano[idx].getElapsedTime().asSeconds() >= 1.0f) {
		(*pJogador)--;
		jaCausouDano[idx] = true;
		relogioDano[idx].restart();
		std::cout << "[Inimigo] Jogador atingido! Vidas restantes: "
		          << pJogador->getNumVidas() << std::endl;
	}
}

void Inimigo::setLimitesPatrulha(float minX, float maxX) {
	limiteMinX = minX;
	limiteMaxX = maxX;
}

void Inimigo::setAlvo(Jogador* pJ) {
	pAlvo = pJ;
}

int Inimigo::getNivelMaldade() const { return nivelMaldade; }
