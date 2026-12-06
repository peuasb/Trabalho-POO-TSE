#ifndef PARTIDO_H
#define PARTIDO_H

#include <string>
#include <vector>
#include "Candidato.h"

class Partido {
private:
    int numeroPartido;
    std::string siglaPartido;
    int votosDeLegenda;
    std::vector<Candidato*> candidatos;

public:
    Partido(int numeroPartido, const std::string& siglaPartido);

    void adicionarCandidato(Candidato* candidato);
    void adicionarVotosLegenda(int qtd);
    bool possuiCandidatosComVotosPositivos() const;

    bool operator<(const Partido& outro) const;

    static bool compararPorTotalVotos(const Partido* a, const Partido* b);

    int getVotosNominais() const;
    int getTotalVotos() const;
    int getNumeroPartido() const;
    const std::string& getSiglaPartido() const;
    int getVotosDeLegenda() const;
    int getQtdCandidatosEleitos() const;

    std::vector<Candidato*> getCandidatosOrdenados() const;
    Candidato* getCandidatoMaisVotado() const;
    Candidato* getCandidatoMenosVotado() const;
    const std::vector<Candidato*>& getCandidatos() const;
};

#endif