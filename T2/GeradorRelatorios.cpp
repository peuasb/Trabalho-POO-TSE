#include "GeradorRelatorios.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "ComparadorPartidoPorMaisVotado.h"
#include "Genero.h"
#include "Partido.h"

GeradorRelatorios::GeradorRelatorios(const Eleicao& eleicao)
    : eleicao(eleicao),
      localeBr("pt_BR.UTF-8"),
      numeroVagas(0) {
    for (const auto& par : this->eleicao.getCandidatos()) {
        this->todosCandidatosOrdenados.push_back(par.second);
    }

    std::sort(
        this->todosCandidatosOrdenados.begin(),
        this->todosCandidatosOrdenados.end(),
        Candidato::compararPorVotos
    );

    for (const Candidato* c : this->todosCandidatosOrdenados) {
        if (c->isEleito()) {
            this->numeroVagas++;
        }
    }
}

std::string GeradorRelatorios::formatarInteiro(int valor) const {
    std::ostringstream oss;
    oss.imbue(this->localeBr);
    oss << valor;
    return oss.str();
}

std::string GeradorRelatorios::formatarPercentual(double valor) const {
    std::ostringstream oss;
    oss.imbue(this->localeBr);
    oss << std::fixed << std::setprecision(2) << valor;
    return oss.str();
}

void GeradorRelatorios::imprimirLinhaCandidato(int posicao, const Candidato* c) const {
    std::string asterisco = c->participaFederacao() ? "*" : "";
    std::string votosFormatados = formatarInteiro(c->getVotosNominais());
    std::string textoVoto = (c->getVotosNominais() > 1) ? "votos" : "voto";

    std::cout << posicao << " - "
              << asterisco << c->getNomeUrna()
              << " (" << c->getPartido()->getSiglaPartido()
              << ", " << votosFormatados << " " << textoVoto << ")\n";
}

void GeradorRelatorios::gerarTodosRelatorios() const {
    imprimirRelatorio1NumeroVagas();
    imprimirRelatorio2CandidatosEleitos();
    imprimirRelatorio3MaisVotados();
    imprimirRelatorio4PrejudicadosProporcional();
    imprimirRelatorio5BeneficiadosProporcional();
    imprimirRelatorio6VotacaoPartidos();
    imprimirRelatorio7PrimeiroUltimoPartido();
    imprimirRelatorio8FaixaEtaria();
    imprimirRelatorio9Genero();
    imprimirRelatorio10TotalVotos();
}

void GeradorRelatorios::imprimirRelatorio1NumeroVagas() const {
    std::cout << "Número de vagas: " << this->numeroVagas << "\n\n";
}

void GeradorRelatorios::imprimirRelatorio2CandidatosEleitos() const {
    std::cout << "Vereadores eleitos:\n";
    int posicao = 1;

    for (const Candidato* c : this->todosCandidatosOrdenados) {
        if (c->isEleito()) {
            imprimirLinhaCandidato(posicao, c);
            posicao++;
        }
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio3MaisVotados() const {
    std::cout << "Candidatos mais votados (em ordem decrescente de votação e respeitando número de vagas):\n";

    size_t limite = std::min(static_cast<size_t>(this->numeroVagas), this->todosCandidatosOrdenados.size());
    for (size_t i = 0; i < limite; i++) {
        imprimirLinhaCandidato(static_cast<int>(i + 1), this->todosCandidatosOrdenados[i]);
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio4PrejudicadosProporcional() const {
    std::cout << "Teriam sido eleitos se a votação fosse majoritária, e não foram eleitos:\n";
    std::cout << "(com sua posição no ranking de mais votados)\n";

    size_t limite = std::min(static_cast<size_t>(this->numeroVagas), this->todosCandidatosOrdenados.size());
    for (size_t i = 0; i < limite; i++) {
        const Candidato* c = this->todosCandidatosOrdenados[i];
        if (!c->isEleito()) {
            imprimirLinhaCandidato(static_cast<int>(i + 1), c);
        }
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio5BeneficiadosProporcional() const {
    std::cout << "Eleitos, que se beneficiaram do sistema proporcional:\n";
    std::cout << "(com sua posição no ranking de mais votados)\n";

    for (size_t i = static_cast<size_t>(this->numeroVagas); i < this->todosCandidatosOrdenados.size(); i++) {
        const Candidato* c = this->todosCandidatosOrdenados[i];
        if (c->isEleito()) {
            imprimirLinhaCandidato(static_cast<int>(i + 1), c);
        }
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio6VotacaoPartidos() const {
    std::cout << "Votação dos partidos e número de candidatos eleitos:\n";

    std::vector<Partido*> partidos;
    for (const auto& par : this->eleicao.getPartidos()) {
        partidos.push_back(par.second);
    }

    std::sort(partidos.begin(), partidos.end(), Partido::compararPorTotalVotos);

    for (size_t i = 0; i < partidos.size(); i++) {
        const Partido* p = partidos[i];

        int total = p->getTotalVotos();
        int nominais = p->getVotosNominais();
        int legenda = p->getVotosDeLegenda();
        int eleitos = p->getQtdCandidatosEleitos();

        std::string textoVoto = (total > 1) ? "votos" : "voto";
        std::string textoNominal = (nominais > 1) ? "nominais" : "nominal";
        std::string textoEleitos = (eleitos > 1) ? "candidatos eleitos" : "candidato eleito";

        std::cout << (i + 1) << " - "
                  << p->getSiglaPartido() << " - "
                  << p->getNumeroPartido() << ", "
                  << formatarInteiro(total) << " " << textoVoto
                  << " (" << formatarInteiro(nominais) << " " << textoNominal
                  << " e " << formatarInteiro(legenda) << " de legenda), "
                  << eleitos << " " << textoEleitos << "\n";
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio7PrimeiroUltimoPartido() const {
    std::cout << "Primeiro e último colocados de cada partido:\n";

    std::vector<Partido*> partidos;
    for (const auto& par : this->eleicao.getPartidos()) {
        if (par.second->possuiCandidatosComVotosPositivos()) {
            partidos.push_back(par.second);
        }
    }

    std::sort(partidos.begin(), partidos.end(), ComparadorPartidoPorMaisVotado());

    for (size_t i = 0; i < partidos.size(); i++) {
        const Partido* p = partidos[i];

        const Candidato* primeiro = p->getCandidatoMaisVotado();
        const Candidato* ultimo = p->getCandidatoMenosVotado();

        std::string textoPrimeiro = (primeiro->getVotosNominais() > 1) ? "votos" : "voto";
        std::string textoUltimo = (ultimo->getVotosNominais() > 1) ? "votos" : "voto";

        std::cout << (i + 1) << " - "
                  << p->getSiglaPartido() << " - "
                  << p->getNumeroPartido() << ", "
                  << primeiro->getNomeUrna() << " ("
                  << primeiro->getNumeroCandidato() << ", "
                  << formatarInteiro(primeiro->getVotosNominais()) << " " << textoPrimeiro << ") / "
                  << ultimo->getNomeUrna() << " ("
                  << ultimo->getNumeroCandidato() << ", "
                  << formatarInteiro(ultimo->getVotosNominais()) << " " << textoUltimo << ")\n";
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio8FaixaEtaria() const {
    std::cout << "Eleitos, por faixa etária (na data da eleição):\n";

    int quantidades[5] = {0, 0, 0, 0, 0};

    for (const Candidato* c : this->todosCandidatosOrdenados) {
        if (c->isEleito()) {
            int idade = c->calculaIdade(this->eleicao.getDataEleicao());

            if (idade < 30) {
                quantidades[0]++;
            } else if (idade < 40) {
                quantidades[1]++;
            } else if (idade < 50) {
                quantidades[2]++;
            } else if (idade < 60) {
                quantidades[3]++;
            } else {
                quantidades[4]++;
            }
        }
    }

    const std::string rotulos[5] = {
        "      Idade < 30:",
        "30 <= Idade < 40:",
        "40 <= Idade < 50:",
        "50 <= Idade < 60:",
        "60 <= Idade     :"
    };

    for (int i = 0; i < 5; i++) {
        double percentual = (this->numeroVagas > 0) ? (quantidades[i] * 100.0 / this->numeroVagas) : 0.0;
        std::cout << rotulos[i] << " " << quantidades[i]
                  << " (" << formatarPercentual(percentual) << "%)\n";
    }

    std::cout << "\n";
}

void GeradorRelatorios::imprimirRelatorio9Genero() const {
    std::cout << "Eleitos, por gênero:\n";

    int feminino = 0;
    int masculino = 0;

    for (const Candidato* c : this->todosCandidatosOrdenados) {
        if (c->isEleito()) {
            if (c->getGenero() == Genero::FEMININO) {
                feminino++;
            } else if (c->getGenero() == Genero::MASCULINO) {
                masculino++;
            }
        }
    }

    double percentualFeminino = (this->numeroVagas > 0) ? (feminino * 100.0 / this->numeroVagas) : 0.0;
    double percentualMasculino = (this->numeroVagas > 0) ? (masculino * 100.0 / this->numeroVagas) : 0.0;

    std::cout << "Feminino: " << feminino << " (" << formatarPercentual(percentualFeminino) << "%)\n";
    std::cout << "Masculino: " << masculino << " (" << formatarPercentual(percentualMasculino) << "%)\n\n";
}

void GeradorRelatorios::imprimirRelatorio10TotalVotos() const {
    int totalNominais = 0;
    int totalLegenda = 0;

    for (const auto& par : this->eleicao.getPartidos()) {
        totalNominais += par.second->getVotosNominais();
        totalLegenda += par.second->getVotosDeLegenda();
    }

    int totalValidos = totalNominais + totalLegenda;
    double percentualNominais = (totalValidos > 0) ? (totalNominais * 100.0 / totalValidos) : 0.0;
    double percentualLegenda = (totalValidos > 0) ? (totalLegenda * 100.0 / totalValidos) : 0.0;

    std::cout << "Total de votos válidos:    " << formatarInteiro(totalValidos) << "\n";
    std::cout << "Total de votos nominais:   " << formatarInteiro(totalNominais)
              << " (" << formatarPercentual(percentualNominais) << "%)\n";
    std::cout << "Total de votos de legenda: " << formatarInteiro(totalLegenda)
              << " (" << formatarPercentual(percentualLegenda) << "%)\n\n";
}