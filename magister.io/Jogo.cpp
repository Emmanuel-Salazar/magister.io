#include "Jogo.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>

#include "GerenciadorGrafico.hpp"
#include "Jogador.hpp"
#include "Projetil.hpp"
#include "Plataforma.hpp"
#include "Gelo.hpp"
#include "Lava.hpp"
#include "Esqueleto.hpp"
#include "Goblin.hpp"
#include "SenhorTemebroso.hpp"
#include "Coordenada.hpp"
#include "Ente.hpp"
#include "stdafx.hpp"

using namespace Magisterio;
using namespace Entidades;
using namespace Gerenciadores;
using namespace Personagens;

Magisterio::Jogo::Jogo():
	pGG(Gerenciadores::GerenciadorGrafico::getGerenciadorGrafico()),
	menuAtivo(true),
	doisJogadores(false),
	faseSelecionada(1),
	jogadorUm(1),
	jogadorDois(2),
	fase(&jogadorUm),
	faseSegunda(&jogadorUm),
	faseAtual(&fase),
	fonteHudCarregada(false)
{
	menu.setJogo(this);
	jogadorUm.setFaseAtual(faseAtual);
	fonteHudCarregada = fonteHud.openFromFile("assets/arial.ttf") ||
	                    fonteHud.openFromFile("C:/Windows/Fonts/arial.ttf");

	std::ifstream arqRanking("ranking.txt");
	if (arqRanking.is_open()) {
		std::string linha;
		while (std::getline(arqRanking, linha)) {
			size_t sep = linha.rfind(';');
			if (sep == std::string::npos || sep == 0 || sep + 1 >= linha.size())
				continue;
			try {
				std::string nomeStr = linha.substr(0, sep);
				int pts = std::stoi(linha.substr(sep + 1));
				if (pts > 0) {
					std::wstring nomeW(nomeStr.begin(), nomeStr.end());
					ranking.push_back({ nomeW, pts });
				}
			}
			catch (...) {
			}
		}
		std::sort(ranking.begin(), ranking.end(), [](const RegistroRanking& a, const RegistroRanking& b) {
			return a.pontos > b.pontos;
		});
		if (ranking.size() > 5)
			ranking.resize(5);
	}
}

Magisterio::Jogo::~Jogo()
{
	pGG = nullptr;
	faseAtual = nullptr;
}

void Magisterio::Jogo::iniciarFase(int numFase, bool modoDoisJogadores)
{
	doisJogadores = modoDoisJogadores;
	faseSelecionada = numFase;

	jogadorUm.setNome(menu.getNomeJogador1());
	jogadorDois.setNome(menu.getNomeJogador2());
	jogadorUm.resetar();
	jogadorDois.resetar();

	if (numFase == 2)
		faseAtual = &faseSegunda;
	else
		faseAtual = &fase;

	faseAtual->reiniciar();
	faseAtual->setJogadores(&jogadorUm, doisJogadores ? &jogadorDois : nullptr);

	menu.ocultar();
	menu.ocultarFimFase1();
	menuAtivo = false;
}

void Magisterio::Jogo::avancarParaFase2()
{
	faseSelecionada = 2;
	faseAtual = &faseSegunda;

	jogadorUm.prepararProximaFase();
	if (doisJogadores)
		jogadorDois.prepararProximaFase();

	faseAtual->reiniciar();
	faseAtual->setJogadores(&jogadorUm, doisJogadores ? &jogadorDois : nullptr);

	menu.ocultarFimFase1();
}

void Magisterio::Jogo::registrarRanking()
{
	auto registrarJogador = [this](const Jogador& jog) {
		int pts = jog.getPontos();
		if (pts <= 0)
			return;

		const std::string& nomeStr = jog.getNome();
		std::wstring nomeW(nomeStr.begin(), nomeStr.end());

		auto it = std::find_if(ranking.begin(), ranking.end(), [&nomeW](const RegistroRanking& r) {
			return r.descricao == nomeW;
		});

		if (it != ranking.end()) {
			if (pts > it->pontos)
				it->pontos = pts;
		}
		else {
			ranking.push_back({ nomeW, pts });
		}
	};

	registrarJogador(jogadorUm);
	if (doisJogadores)
		registrarJogador(jogadorDois);

	std::sort(ranking.begin(), ranking.end(), [](const RegistroRanking& a, const RegistroRanking& b) {
		return a.pontos > b.pontos;
	});

	if (ranking.size() > 5)
		ranking.resize(5);

	std::ofstream arqRanking("ranking.txt");
	if (arqRanking.is_open()) {
		for (const auto& r : ranking) {
			std::string nomeStr;
			nomeStr.reserve(r.descricao.size());
			for (wchar_t c : r.descricao)
				nomeStr.push_back(static_cast<char>(c));
			arqRanking << nomeStr << ';' << r.pontos << '\n';
		}
	}
}

void Magisterio::Jogo::desenharHudPontuacao(sf::RenderWindow& janela)
{
	if (!fonteHudCarregada)
		return;

	sf::Text textoP1(fonteHud, "Pts: " + std::to_string(jogadorUm.getPontos()), 18);
	textoP1.setFillColor(sf::Color::White);
	textoP1.setOutlineColor(sf::Color::Black);
	textoP1.setOutlineThickness(1.5f);
	textoP1.setPosition({ 16.f, 64.f });
	janela.draw(textoP1);

	if (doisJogadores) {
		sf::Text textoP2(fonteHud, "Pts: " + std::to_string(jogadorDois.getPontos()), 18);
		textoP2.setFillColor(sf::Color(150, 210, 255));
		textoP2.setOutlineColor(sf::Color::Black);
		textoP2.setOutlineThickness(1.5f);
		sf::FloatRect b = textoP2.getLocalBounds();
		textoP2.setPosition({ 800.f - 16.f - b.size.x - b.position.x, 64.f });
		janela.draw(textoP2);
	}
}

void Magisterio::Jogo::executar()
{
	sf::RenderWindow* janela = pGG->getJanela();

	while (janela->isOpen())
	{
		while (const std::optional event = janela->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				janela->close();
				continue;
			}

			if (menuAtivo)
			{
				switch (menu.processarEvento(*event))
				{
				case OpcaoMenu::JogarFase1:
					faseSelecionada = 1;
					menu.mostrarSelecaoJogadores();
					break;

				case OpcaoMenu::JogarFase2:
					faseSelecionada = 2;
					menu.mostrarSelecaoJogadores();
					break;

				case OpcaoMenu::CarregarJogo:
				{
					std::ifstream arqSave("save.txt");
					if (!arqSave.is_open())
						break;

					std::string linha;
					if (!std::getline(arqSave, linha))
						break;

					std::istringstream issCab(linha);
					std::string tagCab;
					int numFaseSalva = 1;
					int modo2PSalvo = 0;
					if (!(issCab >> tagCab >> numFaseSalva >> modo2PSalvo) || tagCab != "FASE")
						break;

					faseSelecionada = (numFaseSalva == 2) ? 2 : 1;
					doisJogadores = (modo2PSalvo != 0);

					jogadorUm.resetar();
					jogadorDois.resetar();

					if (faseSelecionada == 2)
						faseAtual = &faseSegunda;
					else
						faseAtual = &fase;

					faseAtual->limparEntidades();
					faseAtual->setJogadores(&jogadorUm, doisJogadores ? &jogadorDois : nullptr);

					while (std::getline(arqSave, linha)) {
						if (linha.empty())
							continue;

						std::istringstream iss(linha);
						std::string tipo;
						iss >> tipo;

						if (tipo == "JOGADOR") {
							int idJog = 1, vidas = 14, pts = 0;
							float x = 0.f, y = 500.f, velY = 0.f;
							if (iss >> idJog >> x >> y >> vidas >> pts >> velY) {
								std::string nomeJog;
								std::getline(iss >> std::ws, nomeJog);
								Jogador& alvo = (idJog == 2) ? jogadorDois : jogadorUm;
								alvo.setNome(nomeJog);
								alvo.setCoordenada({ x, y });
								alvo.setNumVidas(vidas);
								alvo.addPontos(pts);
								alvo.setVelY(velY);
								alvo.reiniciarRelogio();
							}
						}
						else if (tipo == "PLATAFORMA") {
							float x = 0.f, y = 0.f, larg = 160.f;
							if (iss >> x >> y >> larg) {
								auto* pPlat = new Obstaculos::Plataforma({ x, y }, larg);
								if (pPlat->getFigura())
									faseAtual->plataformasCriadas.push_back(pPlat->getFigura()->getGlobalBounds());
								faseAtual->entidades.inserir(pPlat);
								faseAtual->gc.incluirObstaculo(pPlat);
							}
						}
						else if (tipo == "GELO") {
							float x = 0.f, y = 0.f, atrito = 0.4f;
							if (iss >> x >> y >> atrito) {
								auto* pGelo = new Obstaculos::Gelo({ x, y }, atrito);
								faseAtual->entidades.inserir(pGelo);
								faseAtual->gc.incluirObstaculo(pGelo);
							}
						}
						else if (tipo == "LAVA") {
							float x = 0.f, y = 0.f;
							short dano = 1;
							if (iss >> x >> y >> dano) {
								auto* pLava = new Obstaculos::Lava({ x, y }, dano);
								faseAtual->entidades.inserir(pLava);
								faseAtual->gc.incluirObstaculo(pLava);
							}
						}
						else if (tipo == "ESQUELETO") {
							float x = 0.f, y = 0.f, vel = 0.f, velY = 0.f, minX = 10.f, maxX = 790.f;
							int vidas = 1;
							if (iss >> x >> y >> vidas >> vel >> velY >> minX >> maxX) {
								auto* pEsq = new Esqueleto({ x, y });
								pEsq->setNumVidas(vidas);
								pEsq->setVelocidade(vel);
								pEsq->setVelY(velY);
								pEsq->setLimitesPatrulha(minX, maxX);
								faseAtual->entidades.inserir(pEsq);
								faseAtual->gc.incluirInimigo(pEsq);
							}
						}
						else if (tipo == "GOBLIN") {
							float x = 0.f, y = 0.f, vel = 0.f, velY = 0.f, minX = 10.f, maxX = 790.f, raio = 1200.f;
							int vidas = 2;
							if (iss >> x >> y >> vidas >> vel >> velY >> minX >> maxX >> raio) {
								auto* pGob = new Goblin({ x, y }, raio);
								pGob->setNumVidas(vidas);
								pGob->setVelocidade(vel);
								pGob->setVelY(velY);
								pGob->setLimitesPatrulha(minX, maxX);
								pGob->setAlvo(&jogadorUm);
								faseAtual->entidades.inserir(pGob);
								faseAtual->gc.incluirInimigo(pGob);
							}
						}
						else if (tipo == "SENHOR") {
							float x = 0.f, y = 0.f, vel = 0.f, velY = 0.f, minX = 10.f, maxX = 790.f;
							int vidas = 3;
							if (iss >> x >> y >> vidas >> vel >> velY >> minX >> maxX) {
								auto* pMago = new SenhorTemebroso({ x, y });
								pMago->setNumVidas(vidas);
								pMago->setVelocidade(vel);
								pMago->setVelY(velY);
								pMago->setLimitesPatrulha(minX, maxX);
								pMago->setAlvo(&jogadorUm);
								faseAtual->entidades.inserir(pMago);
								faseAtual->gc.incluirInimigo(pMago);
							}
						}
						else if (tipo == "PROJETIL") {
							float x = 0.f, y = 0.f, velX = 480.f;
							int ehJog = 1, dano = 1, idDono = 0;
							if (iss >> x >> y >> velX >> ehJog >> dano >> idDono) {
								Jogador* pDono = nullptr;
								if (idDono == 1)
									pDono = &jogadorUm;
								else if (idDono == 2 && doisJogadores)
									pDono = &jogadorDois;

								std::string caminhoTex = (ehJog != 0)
									? "assets/bola_fogo_jogador.png"
									: "assets/bola_fogo_mago_tenebroso.png";
								auto* pProj = new Projetil({ x, y }, velX, ehJog != 0, dano, caminhoTex, pDono);
								pProj->lancar();
								faseAtual->incluirProjetil(pProj);
							}
						}
					}

					menu.ocultar();
					menu.ocultarFimFase1();
					menu.ocultarConfirmacaoSaida();
					menuAtivo = false;
					break;
				}

				case OpcaoMenu::Iniciar1Jogador:
					iniciarFase(faseSelecionada, false);
					break;

				case OpcaoMenu::Iniciar2Jogadores:
					iniciarFase(faseSelecionada, true);
					break;

				case OpcaoMenu::Ranking:
					menu.mostrarRanking();
					break;

				case OpcaoMenu::Retomar:
					menu.ocultar();
					menuAtivo = false;
					jogadorUm.reiniciarRelogio();
					jogadorDois.reiniciarRelogio();
					break;

				case OpcaoMenu::Sair:
					janela->close();
					break;

				default:
					break;
				}
			}
			else if (menu.estaMostrandoFimFase1())
			{
				switch (menu.processarEventoFimFase1(*event))
				{
				case OpcaoMenu::AvancarFase2:
					avancarParaFase2();
					break;
				case OpcaoMenu::VoltarMenuFaseConcluida:
					registrarRanking();
					menu.ocultarFimFase1();
					jogadorUm.resetar();
					jogadorDois.resetar();
					menu.mostrar();
					menuAtivo = true;
					break;
				default:
					break;
				}
			}
			else if (menu.estaConfirmandoSaida())
			{
				switch (menu.processarEventoConfirmacao(*event))
				{
				case OpcaoMenu::SalvarPartida:
				{
					std::ofstream arqSave("save.txt");
					if (arqSave.is_open()) {
						arqSave << "FASE " << faseSelecionada << ' ' << (doisJogadores ? 1 : 0) << '\n';
						arqSave.close();

						jogadorUm.salvar();
						if (doisJogadores)
							jogadorDois.salvar();

						if (faseAtual) {
							const auto& lista = faseAtual->getEntidades();
							for (int i = 0; i < lista.tamanho(); i++) {
								if (lista[i])
									lista[i]->salvar();
							}
						}
					}
					break;
				}
				case OpcaoMenu::ConfirmarSaida:
					registrarRanking();
					menu.ocultarConfirmacaoSaida();
					jogadorUm.resetar();
					jogadorDois.resetar();
					menu.mostrar();
					menuAtivo = true;
					break;
				case OpcaoMenu::CancelarSaida:
					menu.ocultarConfirmacaoSaida();
					jogadorUm.reiniciarRelogio();
					jogadorDois.reiniciarRelogio();
					break;
				default:
					break;
				}
			}
			else if (const auto* tecla = event->getIf<sf::Event::KeyPressed>())
			{
				if (tecla->code == sf::Keyboard::Key::Escape)
				{
					menu.mostrarConfirmacaoSaida();
				}
				else if (tecla->code == sf::Keyboard::Key::F)
				{
					if (jogadorUm.getNumVidas() > 0)
						jogadorUm.atacar();
				}
				else if (tecla->code == sf::Keyboard::Key::J)
				{
					if (doisJogadores && jogadorDois.getNumVidas() > 0)
						jogadorDois.atacar();
				}
			}
			else if (const auto* clique = event->getIf<sf::Event::MouseButtonPressed>();
				clique != nullptr && clique->button == sf::Mouse::Button::Left)
			{
				if (!doisJogadores && jogadorUm.getNumVidas() > 0)
					jogadorUm.atacar();
			}
		}

		if (!menuAtivo && !menu.estaConfirmandoSaida() && !menu.estaMostrandoFimFase1()) {
			if (jogadorUm.getNumVidas() > 0)
				jogadorUm.executar();

			if (doisJogadores && jogadorDois.getNumVidas() > 0)
				jogadorDois.executar();

			if (faseAtual)
				faseAtual->executar();

			bool todosMortos = (jogadorUm.getNumVidas() <= 0) &&
			                   (!doisJogadores || jogadorDois.getNumVidas() <= 0);
			bool faseConcluida = (faseAtual != nullptr && !faseAtual->temInimigosVivos());

			if (todosMortos) {
				registrarRanking();
				jogadorUm.resetar();
				jogadorDois.resetar();
				menu.mostrar();
				menuAtivo = true;
			}
			else if (faseConcluida) {
				if (faseSelecionada == 1) {
					menu.mostrarFimFase1();
				}
				else {
					registrarRanking();
					jogadorUm.resetar();
					jogadorDois.resetar();
					menu.mostrar();
					menuAtivo = true;
				}
			}
		}

		janela->clear(sf::Color(30, 30, 45));

		if (menuAtivo)
			menu.desenhar(*janela);
		else {
			if (faseAtual)
				faseAtual->desenhar();

			if (jogadorUm.getNumVidas() > 0)
				jogadorUm.desenhar(*janela);
			jogadorUm.desenharBarraVida(*janela);

			if (doisJogadores) {
				if (jogadorDois.getNumVidas() > 0)
					jogadorDois.desenhar(*janela);
				jogadorDois.desenharBarraVida(*janela);
			}

			desenharHudPontuacao(*janela);

			if (menu.estaConfirmandoSaida())
				menu.desenharConfirmacao(*janela);
			else if (menu.estaMostrandoFimFase1())
				menu.desenharFimFase1(*janela);
		}

		janela->display();
	}
}

const Entidades::Personagens::Jogador& Magisterio::Jogo::getJogadorUm() const
{
	return jogadorUm;
}

const Entidades::Personagens::Jogador& Magisterio::Jogo::getJogadorDois() const
{
	return jogadorDois;
}

bool Magisterio::Jogo::isDoisJogadores() const
{
	return doisJogadores;
}

int Magisterio::Jogo::getPontosPartidaAtual() const
{
	return doisJogadores ? (jogadorUm.getPontos() + jogadorDois.getPontos()) : jogadorUm.getPontos();
}

const std::vector<RegistroRanking>& Magisterio::Jogo::getRanking() const
{
	return ranking;
}

const Fases::FasePrimeira& Magisterio::Jogo::getFase() const
{
	return fase;
}

const Fases::FaseSegunda& Magisterio::Jogo::getFaseSegunda() const
{
	return faseSegunda;
}
