#include "Entidade.hpp"

using namespace Magisterio;
using namespace Entidades;

Entidade::Entidade() : Ente(), buffer(nullptr)
{
}

Entidade::~Entidade()
{
    delete buffer;
    buffer = nullptr;
}

void Entidade::salvarDataBuffer()
{
    if (!buffer)
        buffer = new std::ofstream();
    if (!buffer->is_open())
        buffer->open("save.txt", std::ios::app);
}

