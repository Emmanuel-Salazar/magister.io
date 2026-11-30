#include "Projetil.hpp"
#include "Jogador.hpp"
#include "GerenciadorGrafico.hpp"

using namespace Magisterio;
using namespace Entidades;

Projetil::Projetil(sf::Vector2f pos, float velX, bool origemJogador, int valorDano, const std::string& caminhoTextura, Personagens::Jogador* dono) :
	ativo(false),
	doJogador(origemJogador),
	velocidadeX(velX),
	velocidadeY(-60.f),
	gravidade(260.f),
	dano(valorDano),
	pDono(dono)
{
	sf::Texture* tex = carregarTextura(caminhoTextura);
	if (!tex && !origemJogador) {
		tex = carregarTextura("assets/bola_fogo_mago_tenebroso.png");
	}
	if (tex) {
		figura = new sf::Sprite(*tex);
		float texW = static_cast<float>(tex->getSize().x);
		float texH = static_cast<float>(tex->getSize().y);
		float escala = (texW > 0.f) ? (68.f / texW) : 0.15f;
		largura = texW * escala;
		altura = texH * escala;
		if (velocidadeX >= 0.f) {
			figura->setOrigin({ 0.f, 0.f });
			figura->setScale({ escala, escala });
		}
		else {
			figura->setOrigin({ texW, 0.f });
			figura->setScale({ -escala, escala });
		}
	}

	coordenada.setPosicao(pos);
	coordAnt.setPosicao(pos);
	if (figura)
		figura->setPosition(pos);
}

Projetil::~Projetil() = default;

void Projetil::executar() {
	if (!ativo)
		return;

	float dt = relogioMovimento.restart().asSeconds();
	if (dt > 0.05f)
		dt = 0.05f;

	sf::Vector2f pos = getCoordenada();
	velocidadeY += gravidade * dt;
	pos.x += velocidadeX * dt;
	pos.y += velocidadeY * dt;

	if (pos.x + largura < 0.f || pos.x > 800.f || pos.y + altura >= 585.f) {
		ativo = false;
		return;
	}

	setCoordenada(pos);
}

void Projetil::salvar() {
	if (!ativo)
		return;
	salvarDataBuffer();
	if (buffer && buffer->is_open()) {
		sf::Vector2f pos = getCoordenada();
		int idDono = pDono ? pDono->getIdJogador() : 0;
		(*buffer) << "PROJETIL " << pos.x << ' ' << pos.y << ' '
		          << velocidadeX << ' ' << (doJogador ? 1 : 0) << ' '
		          << dano << ' ' << idDono << '\n';
		buffer->close();
	}
}

void Projetil::lancar() {
	ativo = true;
	relogioMovimento.restart();
}

void Projetil::desativar() {
	ativo = false;
}

bool Projetil::estaAtivo() const { return ativo; }

bool Projetil::ehDoJogador() const { return doJogador; }

int Projetil::getDano() const { return dano; }

Personagens::Jogador* Projetil::getDono() const { return pDono; }
