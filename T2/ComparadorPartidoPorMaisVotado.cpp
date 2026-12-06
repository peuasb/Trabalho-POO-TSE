#include "ComparadorPartidoPorMaisVotado.h"

bool ComparadorPartidoPorMaisVotado::operator()(const Partido* p1, const Partido* p2) const {
    const Candidato* c1 = p1->getCandidatoMaisVotado();
    const Candidato* c2 = p2->getCandidatoMaisVotado();

    int votosC1 = (c1 != nullptr) ? c1->getVotosNominais() : 0;
    int votosC2 = (c2 != nullptr) ? c2->getVotosNominais() : 0;

    if (votosC1 != votosC2) {
        return votosC1 > votosC2;
    }

    return p1->getNumeroPartido() < p2->getNumeroPartido();
}