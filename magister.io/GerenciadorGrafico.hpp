#pragma once

#ifndef GERENCIADOR_GRAFICO_HPP_
#define GERENCIADOR_GRAFICO_HPP_

#include "stdafx.hpp"

#include "Ente.hpp"

namespace Magisterio::Gerenciadores {

	class GerenciadorGrafico {

	 private:
		sf::RenderWindow janela;
		static GerenciadorGrafico* pGrafico;
		std::map<std::string, sf::Texture*> mapaTexturas;

		GerenciadorGrafico();
		GerenciadorGrafico(const GerenciadorGrafico&) = delete;
		GerenciadorGrafico& operator=(const GerenciadorGrafico&) = delete;

	 public:
		 ~GerenciadorGrafico();
		 sf::RenderWindow* getJanela() { return &janela; }
		 static GerenciadorGrafico* getGerenciadorGrafico();
		 static void destruirGGrafico();
		 void desenharEnte(Magisterio::Ente* pE);
		 sf::Texture* carregarTextura(const std::string& caminho);
	};
}

#endif