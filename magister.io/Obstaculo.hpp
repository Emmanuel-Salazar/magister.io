#pragma once

#ifndef _OBSTACULO_HPP_
#define _OBSTACULO_HPP_

#include "Entidade.hpp"
#include <array>

namespace Magisterio::Entidades::Personagens {
	class Jogador;
}

namespace Magisterio::Entidades::Obstaculos {

	class Obstaculo : public Entidade {

	 protected:
		bool danoso;
		bool solido;
		std::array<sf::Clock, 2> relogioDano;
		sf::Clock relogioSorteio;
		sf::Clock relogioEstado;

		int indiceJogador(const Personagens::Jogador* pJogador) const;

	 public:

		Obstaculo();
		~Obstaculo() override;
		virtual void obstaculizar() {}
		virtual void obstaculizar(Personagens::Jogador* pJogador) = 0;
		void executar() override;
		void salvar() override;
		bool getDanoso() const;
		bool getSolido() const;
	};
}
#endif
