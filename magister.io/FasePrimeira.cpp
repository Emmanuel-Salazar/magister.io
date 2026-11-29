#include "FasePrimeira.hpp"
#include "GerenciadorGrafico.hpp"
#include "Gelo.hpp"
#include "Esqueleto.hpp"
#include "Goblin.hpp"
#include <cstdlib>

using namespace Magisterio;
using namespace Fases;
using namespace Gerenciadores;
using namespace Entidades;
using namespace Obstaculos;
using namespace Personagens;

FasePrimeira::FasePrimeira() :
	FasePrimeira(nullptr, nullptr)
{
}

FasePrimeira::FasePrimeira(Jogador* pJog1, Jogador* pJog2) :
	Fase(pJog1, pJog2),
	minEsqueletos(3),
	maxEsqueletos(5),
	minGelo(3),
	maxGelo(4)
{
	sf::Texture* pTexturaFundo = carregarTextura("assets/wallpaper_fases.png");
	if (pTexturaFundo) {
		figura = new sf::Sprite(*pTexturaFundo);
		float escalaX = 800.f / static_cast<float>(pTexturaFundo->getSize().x);
		float escalaY = 600.f / static_cast<float>(pTexturaFundo->getSize().y);
		figura->setScale({ escalaX, escalaY });
	}
	criarPlataformas();
	criarObstaculos();
	criarInimigos();
}

FasePrimeira::~FasePrimeira() = default;

void FasePrimeira::executar() {
	int tam = entidades.tamanho();
	for (int i = 0; i < tam; i++) {
		Goblin* pGoblin = dynamic_cast<Goblin*>(entidades[i]);
		if (pGoblin && pGoblin->getNumVidas() > 0) {
			pGoblin->setAlvo(obterAlvoMaisProximo(pGoblin->getCoordenada()));
		}
	}

	entidades.executar();
	gc.atualizar(entidades);
}

void FasePrimeira::criarObstaculos() {
	int qntd = std::rand() % (maxGelo - minGelo + 1) + minGelo;
	std::vector<Gelo*> gelosCriados;
	gelosCriados.reserve(qntd);

	for (int i = 0; i < qntd; i++) {
		Gelo* pGelo = new Gelo();
		if (pGelo == nullptr) {
			cerr << "Tentativa de incluir gelo nulo na lista de entidades." << endl;
		}
		else {
			gelosCriados.push_back(pGelo);
		}
	}

	if (gelosCriados.empty())
		return;

	float alt = 14.f;
	if (gelosCriados[0]->getFigura()) {
		alt = gelosCriados[0]->getFigura()->getGlobalBounds().size.y;
	}

	std::vector<sf::Vector2f> posicoes = gerarPosicoesNoChao(static_cast<int>(gelosCriados.size()), alt);
	for (size_t i = 0; i < gelosCriados.size() && i < posicoes.size(); i++) {
		gelosCriados[i]->setCoordenada(posicoes[i]);
		entidades.inserir(gelosCriados[i]);
		gc.incluirObstaculo(gelosCriados[i]);
	}
}
void FasePrimeira::criarInimigos() {
	int qntd = std::rand() % (maxEsqueletos - minEsqueletos + 1) + minEsqueletos;

	std::vector<size_t> plataformasLivres;
	for (size_t idx = 0; idx < plataformasCriadas.size(); idx++) {
		plataformasLivres.push_back(idx);
	}
	for (int i = static_cast<int>(plataformasLivres.size()) - 1; i > 0; i--) {
		int j = std::rand() % (i + 1);
		std::swap(plataformasLivres[i], plataformasLivres[j]);
	}

	int qntdEmPlataforma = qntd / 2;
	if (qntdEmPlataforma < 1 && !plataformasLivres.empty())
		qntdEmPlataforma = 1;

	for (int i = 0; i < qntd; i++) {
		Esqueleto* pEsq = new Esqueleto();
		if (pEsq == nullptr) {
			cerr << "Tentativa de incluir esqueleto nulo na lista de entidades." << endl;
		}
		else {
			bool colocarEmPlataforma = (i < qntdEmPlataforma);
			posicionarInimigo(pEsq, colocarEmPlataforma, plataformasLivres);
			entidades.inserir(pEsq);
			gc.incluirInimigo(pEsq);
		}
	}

	int maxG = (maxGoblins >= minGoblins) ? maxGoblins : minGoblins;
	int qntdGoblins = std::rand() % (maxG - minGoblins + 1) + minGoblins;
	for (int i = 0; i < qntdGoblins; i++) {
		Goblin* pGoblin = new Goblin();
		if (pGoblin == nullptr) {
			cerr << "Tentativa de incluir goblin nulo na lista de entidades." << endl;
		}
		else {
			bool colocarEmPlataforma = (!plataformasLivres.empty() && i % 2 == 0);
			posicionarInimigo(pGoblin, colocarEmPlataforma, plataformasLivres);
			pGoblin->setAlvo(pJ1);
			entidades.inserir(pGoblin);
			gc.incluirInimigo(pGoblin);
		}
	}
}

