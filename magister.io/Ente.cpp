#include "Ente.hpp"
#include "GerenciadorGrafico.hpp"
#include <stdexcept>
using namespace Magisterio;
using namespace Gerenciadores;

Gerenciadores::GerenciadorGrafico* Ente::pGG = nullptr;
int Ente::cont = 0;

Ente::Ente():
	id(cont++),
	altura(0.f),
	largura(0.f),
	figura(nullptr)
{
	
}

Ente::~Ente(){
	delete figura;
	figura = nullptr;
}

void Ente::setGG(Gerenciadores::GerenciadorGrafico* p) { pGG = p; }

sf::Texture* Ente::carregarTextura(const std::string& caminho) {
	try {
		if (!pGG) {
			throw std::runtime_error("GerenciadorGrafico nao inicializado ao carregar: " + caminho);
		}
		return pGG->carregarTextura(caminho);
	}
	catch (const std::exception& e) {
		std::cerr << "[Erro de Textura] " << e.what() << std::endl;
		return nullptr;
	}
}

void Ente::desenhar() {
	if (pGG && figura)
		pGG->desenharEnte(this);

}

sf::Sprite* Ente::getFigura() const
{
	return figura;
}

void Ente::desenhar(sf::RenderTarget& destino) {
	if (figura) {
		destino.draw(*figura);
	}
}