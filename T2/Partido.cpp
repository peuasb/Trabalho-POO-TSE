#include "Partido.h"
#include <algorithm>

Partido::Partido(int numeroPartido, const std::string& siglaPartido)
    : numeroPartido(numeroPartido),
      siglaPartido(siglaPartido),
      votosDeLegenda(0) {}

void Partido::adicionarCandidato(Candidato* candidato) {
    this->candidatos.push_back(candidato);
}

void Partido::adicionarVotosLegenda(int qtd) {
    this->votosDeLegenda += qtd;
}

bool Partido::possuiCandidatosComVotosPositivos() const {
    Candidato* maisVotado = getCandidatoMaisVotado();
    return maisVotado != nullptr && maisVotado->getVotosNominais() > 0;
}

bool Partido::operator<(const Partido& outro) const {
    int totalEste = this->getTotalVotos();
    int totalOutro = outro.getTotalVotos();

    if (totalEste != totalOutro) {
        return totalEste > totalOutro;
    }

    return this->numeroPartido < outro.getNumeroPartido();
}

bool Partido::compararPorTotalVotos(const Partido* a, const Partido* b) {
    return *a < *b;
}

int Partido::getVotosNominais() const {
    int somaVotos = 0;

    for (const Candidato* candidato : this->candidatos) {
        somaVotos += candidato->getVotosNominais();
    }

    return somaVotos;
}

int Partido::getTotalVotos() const {
    return this->getVotosNominais() + this->votosDeLegenda;
}

int Partido::getNumeroPartido() const {
    return this->numeroPartido;
}

const std::string& Partido::getSiglaPartido() const {
    return this->siglaPartido;
}

int Partido::getVotosDeLegenda() const {
    return this->votosDeLegenda;
}

int Partido::getQtdCandidatosEleitos() const {
    int quantCandidatosEleitos = 0;

    for (const Candidato* candidato : this->candidatos) {
        if (candidato->isEleito()) {
            quantCandidatosEleitos++;
        }
    }

    return quantCandidatosEleitos;
}

std::vector<Candidato*> Partido::getCandidatosOrdenados() const {
    std::vector<Candidato*> copia = this->candidatos;
    std::sort(copia.begin(), copia.end(), Candidato::compararPorVotos);
    return copia;
}

Candidato* Partido::getCandidatoMaisVotado() const {
    if (this->candidatos.empty()) {
        return nullptr;
    }
    return getCandidatosOrdenados().front();
}

Candidato* Partido::getCandidatoMenosVotado() const {
    if (this->candidatos.empty()) {
        return nullptr;
    }
    return getCandidatosOrdenados().back();
}

const std::vector<Candidato*>& Partido::getCandidatos() const {
    return this->candidatos;
}