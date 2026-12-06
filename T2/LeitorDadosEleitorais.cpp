#include "LeitorDadosEleitorais.h"
#include <fstream>
#include <stdexcept>
#include "Candidato.h"
#include "Data.h"
#include "Genero.h"
#include "Partido.h"

std::vector<std::string> LeitorDadosEleitorais::dividirLinhaCsv(const std::string& linha) {
    std::vector<std::string> campos;
    std::string atual;

    for (char c : linha) {
        if (c == ';') {
            campos.push_back(atual);
            atual.clear();
        } else if (c != '"' && c != '\r') {
            atual.push_back(c);
        }
    }

    campos.push_back(atual);
    return campos;
}

std::map<std::string, size_t> LeitorDadosEleitorais::mapearCabecalho(const std::string& linhaCabecalho) {
    std::vector<std::string> nomesColunas = dividirLinhaCsv(linhaCabecalho);
    std::map<std::string, size_t> cabecalho;

    for (size_t i = 0; i < nomesColunas.size(); i++) {
        cabecalho.insert({nomesColunas[i], i});
    }

    return cabecalho;
}

std::string LeitorDadosEleitorais::iso88591ParaUtf8(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());

    for (unsigned char c : texto) {
        if (c < 0x80) {
            resultado.push_back(static_cast<char>(c));
        } else {
            resultado.push_back(static_cast<char>(0xC0 | (c >> 6)));
            resultado.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        }
    }

    return resultado;
}

void LeitorDadosEleitorais::lerCandidatos(const std::string& caminhoArquivo, Eleicao& eleicao) {
    std::ifstream arquivo(caminhoArquivo);
    if (!arquivo.is_open()) {
        throw std::runtime_error("Não foi possível abrir o arquivo de candidatos: " + caminhoArquivo);
    }

    std::string linhaCabecalho;
    if (!std::getline(arquivo, linhaCabecalho)) {
        return;
    }

    std::map<std::string, size_t> cabecalho = mapearCabecalho(linhaCabecalho);

    size_t idxNrPartido = cabecalho.at("NR_PARTIDO");
    size_t idxSgPartido = cabecalho.at("SG_PARTIDO");
    size_t idxCdCargo = cabecalho.at("CD_CARGO");
    size_t idxCdSitTotTurno = cabecalho.at("CD_SIT_TOT_TURNO");
    size_t idxSgUe = cabecalho.at("SG_UE");
    size_t idxNrCandidato = cabecalho.at("NR_CANDIDATO");
    size_t idxNmUrna = cabecalho.at("NM_URNA_CANDIDATO");
    size_t idxNrFederacao = cabecalho.at("NR_FEDERACAO");
    size_t idxCdGenero = cabecalho.at("CD_GENERO");
    size_t idxDtNascimento = cabecalho.at("DT_NASCIMENTO");

    int codigoMunicipioAlvo = std::stoi(eleicao.getCodigoMunicipio());

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linha.empty() || linha == "\r") {
            continue;
        }

        std::vector<std::string> valores = dividirLinhaCsv(linha);

        int numeroPartido = std::stoi(valores.at(idxNrPartido));
        std::string siglaPartido = iso88591ParaUtf8(valores.at(idxSgPartido));
        Partido* partido = eleicao.obterOuCriarPartido(numeroPartido, siglaPartido);

        int codigoCargo = std::stoi(valores.at(idxCdCargo));
        int situacaoTurno = std::stoi(valores.at(idxCdSitTotTurno));
        int codigoMunicipio = std::stoi(valores.at(idxSgUe));

        if (codigoCargo != 13 || situacaoTurno == -1 || codigoMunicipio != codigoMunicipioAlvo) {
            continue;
        }

        int numeroCandidato = std::stoi(valores.at(idxNrCandidato));
        std::string nomeUrna = iso88591ParaUtf8(valores.at(idxNmUrna));
        int numeroFederacao = std::stoi(valores.at(idxNrFederacao));
        Genero genero = generoFromCodigo(std::stoi(valores.at(idxCdGenero)));
        Data dataNascimento = Data::parse(valores.at(idxDtNascimento));
        bool isEleito = (situacaoTurno == 2 || situacaoTurno == 3);

        Candidato* candidato = new Candidato(
            numeroCandidato,
            nomeUrna,
            numeroFederacao,
            isEleito,
            dataNascimento,
            genero,
            partido
        );
        eleicao.cadastrarCandidato(candidato);
    }
}

void LeitorDadosEleitorais::lerVotacao(const std::string& caminhoArquivo, Eleicao& eleicao) {
    std::ifstream arquivo(caminhoArquivo);
    if (!arquivo.is_open()) {
        throw std::runtime_error("Não foi possível abrir o arquivo de votação: " + caminhoArquivo);
    }

    std::string linhaCabecalho;
    if (!std::getline(arquivo, linhaCabecalho)) {
        return; 
    }

    std::map<std::string, size_t> cabecalho = mapearCabecalho(linhaCabecalho);

    size_t idxCdCargo = cabecalho.at("CD_CARGO");
    size_t idxCdMunicipio = cabecalho.at("CD_MUNICIPIO");
    size_t idxNrVotavel = cabecalho.at("NR_VOTAVEL");
    size_t idxQtVotos = cabecalho.at("QT_VOTOS");

    int codigoMunicipioAlvo = std::stoi(eleicao.getCodigoMunicipio());

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linha.empty() || linha == "\r") {
            continue;
        }

        std::vector<std::string> valores = dividirLinhaCsv(linha);

        int codigoCargo = std::stoi(valores.at(idxCdCargo));
        int codigoMunicipio = std::stoi(valores.at(idxCdMunicipio));

        if (codigoCargo != 13 || codigoMunicipio != codigoMunicipioAlvo) {
            continue;
        }

        int numeroVotavel = std::stoi(valores.at(idxNrVotavel));
        if (numeroVotavel >= 95 && numeroVotavel <= 98) {
            continue;
        }

        int qtVotos = std::stoi(valores.at(idxQtVotos));
        eleicao.computarVoto(numeroVotavel, qtVotos);
    }
}