#pragma once

#ifndef _INIMIGO_HPP_
#define _INIMIGO_HPP_

#include "Personagem.hpp"
#include <array>

namespace Magisterio::Entidades::Personagens {

	class Jogador;

	class Inimigo : public Personagem
	{
	protected:

		int nivelMaldade;
		std::array<sf::Clock, 2> relogioDano;
		std::array<bool, 2> jaCausouDano;
		float limiteMinX;
		float limiteMaxX;
		Jogador* pAlvo;

		int indiceJogador(const Jogador* pJogador) const;

	public:

		explicit Inimigo(int nivel = 1, float vel = 0.f);
		~Inimigo() override;

		virtual void danificar();
		virtual void danificar(Jogador* pJogador);
		void salvar() override;
		void mover(float deltaTime) override;
		void atacar() override;
		virtual void perseguir();
		void executar() override;

		void setLimitesPatrulha(float minX, float maxX);
		void setAlvo(Jogador* pJ);
		int getNivelMaldade() const;
	};
}
#endif
