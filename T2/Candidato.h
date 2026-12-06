#ifndef CANDIDATO_H
#define CANDIDATO_H

#include <string>
#include "Data.h"
#include "Genero.h"

class Partido;

class Candidato {
private:
    int numeroCandidato;
    std::string nomeUrna;
    int numeroFederacao;
    bool eleito;
    Data dataNascimento;
    Genero genero;
    Partido* partido; 
    int votosNominais;

public:
    Candidato(int numeroCandidato,
              const std::string& nomeUrna,
              int numeroFederacao,
              bool eleito,
              const Data& dataNascimento,
              Genero genero,
              Partido* partido);

    int calculaIdade(const Data& dataEleicao) const;
    bool participaFederacao() const;
    void adicionarVotosNominais(int qtd);

    bool operator<(const Candidato& outro) const;

    static bool compararPorVotos(const Candidato* a, const Candidato* b);

    int getNumeroCandidato() const;
    const std::string& getNomeUrna() const;
    int getNumeroFederacao() const;
    bool isEleito() const;
    const Data& getDataNascimento() const;
    Genero getGenero() const;
    Partido* getPartido() const;
    int getVotosNominais() const;
};

#endif