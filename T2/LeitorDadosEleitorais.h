#ifndef LEITOR_DADOS_ELEITORAIS_H
#define LEITOR_DADOS_ELEITORAIS_H

#include <map>
#include <string>
#include <vector>
#include "Eleicao.h"

class LeitorDadosEleitorais {
private:
    static std::vector<std::string> dividirLinhaCsv(const std::string& linha);
    static std::map<std::string, size_t> mapearCabecalho(const std::string& linhaCabecalho);
    static std::string iso88591ParaUtf8(const std::string& texto);

public:
    LeitorDadosEleitorais() = delete;

    static void lerCandidatos(const std::string& caminhoArquivo, Eleicao& eleicao);
    static void lerVotacao(const std::string& caminhoArquivo, Eleicao& eleicao);
};

#endif