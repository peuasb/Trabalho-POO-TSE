#ifndef GERADOR_RELATORIOS_H
#define GERADOR_RELATORIOS_H

#include <locale>
#include <string>
#include <vector>
#include "Candidato.h"
#include "Eleicao.h"

class GeradorRelatorios {
private:
    const Eleicao& eleicao;
    std::locale localeBr;
    int numeroVagas;
    std::vector<Candidato*> todosCandidatosOrdenados;

    std::string formatarInteiro(int valor) const;
    std::string formatarPercentual(double valor) const;
    void imprimirLinhaCandidato(int posicao, const Candidato* c) const;

    void imprimirRelatorio1NumeroVagas() const;
    void imprimirRelatorio2CandidatosEleitos() const;
    void imprimirRelatorio3MaisVotados() const;
    void imprimirRelatorio4PrejudicadosProporcional() const;
    void imprimirRelatorio5BeneficiadosProporcional() const;
    void imprimirRelatorio6VotacaoPartidos() const;
    void imprimirRelatorio7PrimeiroUltimoPartido() const;
    void imprimirRelatorio8FaixaEtaria() const;
    void imprimirRelatorio9Genero() const;
    void imprimirRelatorio10TotalVotos() const;

public:
    explicit GeradorRelatorios(const Eleicao& eleicao);

    void gerarTodosRelatorios() const;
};

#endif