#pragma once

#ifndef _PLATAFORMA_HPP_
#define _PLATAFORMA_HPP_

#include "Obstaculo.hpp"

namespace Magisterio::Entidades::Obstaculos { 

    class Plataforma : public Obstaculo {
     private:
        float largura;

     public:
        Plataforma(sf::Vector2f pos = sf::Vector2f(0.0f, 200.0f), float larg = 160.0f);
        ~Plataforma() override;
        void obstaculizar() override;
        void obstaculizar(Personagens::Jogador* pJogador) override;
        void executar() override;

        float getLargura() const;
        void setLargura(float larg);
    };
}
#endif
