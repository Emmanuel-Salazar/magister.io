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

void Entidade::salvarDataBuffer() {}

