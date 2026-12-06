#ifndef COMPARADOR_PARTIDO_POR_MAIS_VOTADO_H
#define COMPARADOR_PARTIDO_POR_MAIS_VOTADO_H

#include "Partido.h"

class ComparadorPartidoPorMaisVotado {
public:
    bool operator()(const Partido* p1, const Partido* p2) const;
};

#endif