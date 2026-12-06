#include "Candidato.h"

Candidato::Candidato(int numeroCandidato,
                     const std::string& nomeUrna,
                     int numeroFederacao,
                     bool eleito,
                     const Data& dataNascimento,
                     Genero genero,
                     Partido* partido)
    : numeroCandidato(numeroCandidato),
      nomeUrna(nomeUrna),
      numeroFederacao(numeroFederacao),
      eleito(eleito),
      dataNascimento(dataNascimento),
      genero(genero),
      partido(partido),
      votosNominais(0) {}

int Candidato::calculaIdade(const Data& dataEleicao) const {
    return this->dataNascimento.calcularIdadeEm(dataEleicao);
}

bool Candidato::participaFederacao() const {
    return this->numeroFederacao != -1;
}

void Candidato::adicionarVotosNominais(int qtd) {
    this->votosNominais += qtd;
}

bool Candidato::operator<(const Candidato& outro) const {
    if (this->votosNominais != outro.votosNominais) {
        return this->votosNominais > outro.votosNominais;
    }
    
    return this->dataNascimento < outro.dataNascimento;
}

bool Candidato::compararPorVotos(const Candidato* a, const Candidato* b) {
    return *a < *b;
}

int Candidato::getNumeroCandidato() const {
    return this->numeroCandidato;
}

const std::string& Candidato::getNomeUrna() const {
    return this->nomeUrna;
}

int Candidato::getNumeroFederacao() const {
    return this->numeroFederacao;
}

bool Candidato::isEleito() const {
    return this->eleito;
}

const Data& Candidato::getDataNascimento() const {
    return this->dataNascimento;
}

Genero Candidato::getGenero() const {
    return this->genero;
}

Partido* Candidato::getPartido() const {
    return this->partido;
}

int Candidato::getVotosNominais() const {
    return this->votosNominais;
}