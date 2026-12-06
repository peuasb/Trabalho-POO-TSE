#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Data.h"
#include "Eleicao.h"
#include "GeradorRelatorios.h"
#include "LeitorDadosEleitorais.h"

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Erro: Faltam argumentos!\n";
        std::cerr << "Uso: ./vereadores <codigo_municipio> <arquivo_candidatos> <arquivo_votacao> <data_eleicao>\n";
        return 1;
    }

    std::string codigoMunicipio = argv[1];
    std::string caminhoCandidatos = argv[2];
    std::string caminhoVotacao = argv[3];
    std::string dataString = argv[4];

    try {
        Data dataEleicao = Data::parse(dataString);

        Eleicao eleicao(codigoMunicipio, dataEleicao);

        LeitorDadosEleitorais::lerCandidatos(caminhoCandidatos, eleicao);
        LeitorDadosEleitorais::lerVotacao(caminhoVotacao, eleicao);

        GeradorRelatorios gerador(eleicao);
        gerador.gerarTodosRelatorios();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Erro de argumento/formato: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Erro ao executar o programa: " << e.what() << "\n";
        return 1;
    }

    return 0;
}