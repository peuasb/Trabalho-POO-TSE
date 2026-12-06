#ifndef GENERO_H
#define GENERO_H

#include <stdexcept>
#include <string>

enum class Genero {
    MASCULINO = 2,
    FEMININO = 4
};

inline Genero generoFromCodigo(int codigo) {
    if (codigo == 2) {
        return Genero::MASCULINO;
    }
    if (codigo == 4) {
        return Genero::FEMININO;
    }
    throw std::invalid_argument("Código de gênero inválido ou desconhecido: " + std::to_string(codigo));
}

inline std::string generoParaDescricao(Genero genero) {
    return (genero == Genero::MASCULINO) ? "Masculino" : "Feminino";
}

#endif