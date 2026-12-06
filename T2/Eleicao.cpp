#include "Eleicao.h"

Eleicao::Eleicao(const std::string& codigoMunicipio, const Data& dataEleicao)
    : codigoMunicipio(codigoMunicipio),
      dataEleicao(dataEleicao) {}

Eleicao::~Eleicao() {
    for (const auto& par : this->candidatos) {
        delete par.second;
    }
    
    for (const auto& par : this->partidos) {
        delete par.second;
    }
}

Partido* Eleicao::obterOuCriarPartido(int numero, const std::string& sigla) {
    auto it = this->partidos.find(numero);
    if (it != this->partidos.end()) {
        return it->second;
    }

    Partido* partidoNovo = new Partido(numero, sigla);
    this->partidos.insert({numero, partidoNovo});
    return partidoNovo;
}

void Eleicao::cadastrarCandidato(Candidato* candidato) {
    int numero = candidato->getNumeroCandidato();
    if (this->candidatos.find(numero) != this->candidatos.end()) {
        delete candidato;
        return;
    }

    this->candidatos.insert({numero, candidato});
    candidato->getPartido()->adicionarCandidato(candidato);
}

void Eleicao::computarVoto(int numeroVotavel, int quantidadeDeVotos) {
    auto itCandidato = this->candidatos.find(numeroVotavel);
    if (itCandidato != this->candidatos.end()) {
        itCandidato->second->adicionarVotosNominais(quantidadeDeVotos);
        return;
    }

    auto itPartido = this->partidos.find(numeroVotavel);
    if (itPartido != this->partidos.end()) {
        itPartido->second->adicionarVotosLegenda(quantidadeDeVotos);
    }
}

const std::string& Eleicao::getCodigoMunicipio() const {
    return this->codigoMunicipio;
}

const Data& Eleicao::getDataEleicao() const {
    return this->dataEleicao;
}

const std::map<int, Partido*>& Eleicao::getPartidos() const {
    return this->partidos;
}

const std::map<int, Candidato*>& Eleicao::getCandidatos() const {
    return this->candidatos;
}