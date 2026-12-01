#pragma once

#ifndef _ENTE_HPP_
#define _ENTE_HPP_

#include "stdafx.hpp"

namespace Magisterio {
namespace Gerenciadores {
	class GerenciadorGrafico;
}
}



namespace Magisterio {

	class Ente {
	 protected:
		int id;
		float altura;
		float largura;
		static Gerenciadores::GerenciadorGrafico* pGG;
		sf::Sprite* figura;
		static int cont;

		sf::Texture* carregarTextura(const std::string& caminho);

	 public:

		 Ente();
		 virtual ~Ente();

		 virtual void executar() = 0;
		 static void setGG(Gerenciadores::GerenciadorGrafico* pGG);

		 sf::Sprite* getFigura() const;

		 //sobrecarga?
		 void desenhar();
		 virtual void desenhar(sf::RenderTarget& destino);
	};
}
#endif