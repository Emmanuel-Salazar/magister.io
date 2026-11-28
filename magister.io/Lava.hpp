#pragma once

#ifndef _LAVA_HPP_
#define _LAVA_HPP_

#include "Obstaculo.hpp"

namespace Magisterio::Entidades::Obstaculos {

    class Lava : public Obstaculo {
     private:
        short danosidade;
        short danosidadeBase;
        bool erupcao;

     public:
        Lava(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), short dano = 1);
        ~Lava() override;

        void obstaculizar() override;
        void obstaculizar(Personagens::Jogador* pJogador) override;
        void executar() override;

        short getDanosidade() const;
        void setDanosidade(short valor);
    };
}
#endif
