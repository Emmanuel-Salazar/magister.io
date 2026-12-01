#pragma once

#ifndef _ENTIDADE_HPP_
#define _ENTIDADE_HPP_

#include "stdafx.hpp"
#include "Coordenada.hpp"
#include "Ente.hpp"

#include <SFML/Graphics.hpp>

namespace Magisterio::Entidades{

    class Entidade : public Ente 
    {
     protected:
        ofstream* buffer;
        sf::Clock relogioMovimento;
        Coordenada coordenada;
        Coordenada coordAnt;

        void salvarDataBuffer();

     public:

        Entidade();
        virtual ~Entidade();

        using Ente::desenhar;
        void desenhar(sf::RenderTarget& destino) override;

        sf::Vector2f getCoordenada() const;
        sf::Vector2f getCoordAnt() const;
        void setCoordenada(sf::Vector2f novaCoordenada);

        virtual void executar() = 0;
        virtual void salvar() = 0;

    };
}
#endif