#ifndef ELEICAO_H
#define ELEICAO_H

#include <map>
#include <string>
#include "Candidato.h"
#include "Data.h"
#include "Partido.h"

class Eleicao {
private:
    std::string codigoMunicipio;
    Data dataEleicao;
    std::map<int, Partido*> partidos;
    std::map<int, Candidato*> candidatos;

public:
    Eleicao(const std::string& codigoMunicipio, const Data& dataEleicao);
    ~Eleicao();

    // Evita cópias acidentais que causariam double free na destruição
    Eleicao(const Eleicao&) = delete;
    Eleicao& operator=(const Eleicao&) = delete;

    Partido* obterOuCriarPartido(int numero, const std::string& sigla);
    void cadastrarCandidato(Candidato* candidato);
    void computarVoto(int numeroVotavel, int quantidadeDeVotos);

    const std::string& getCodigoMunicipio() const;
    const Data& getDataEleicao() const;
    const std::map<int, Partido*>& getPartidos() const;
    const std::map<int, Candidato*>& getCandidatos() const;
};

#endif