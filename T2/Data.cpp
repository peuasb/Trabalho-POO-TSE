#include "Data.h"
#include <sstream>
#include <stdexcept>

Data::Data(int dia, int mes, int ano) : dia(dia), mes(mes), ano(ano) {}

Data Data::parse(const std::string& texto) {
    std::istringstream ss(texto);
    int d = 0, m = 0, a = 0;
    char sep1 = 0, sep2 = 0;

    if (!(ss >> d >> sep1 >> m >> sep2 >> a)) {
        throw std::invalid_argument("Data com formato inválido: " + texto);
    }

    ss >> std::ws;
    if (sep1 != '/' || sep2 != '/' || !ss.eof()) {
        throw std::invalid_argument("Data com formato inválido: " + texto);
    }

    if (d < 1 || d > 31 || m < 1 || m > 12 || a <= 0) {
        throw std::invalid_argument("Data com valores inválidos: " + texto);
    }

    return Data(d, m, a);
}

int Data::calcularIdadeEm(const Data& dataReferencia) const {
    int idade = dataReferencia.ano - this->ano;
    if (dataReferencia.mes < this->mes ||
        (dataReferencia.mes == this->mes && dataReferencia.dia < this->dia)) {
        idade--;
    }
    
    return idade;
}

bool Data::operator<(const Data& outra) const {
    if (this->ano != outra.ano) {
        return this->ano < outra.ano;
    }

    if (this->mes != outra.mes) {
        return this->mes < outra.mes;
    }

    return this->dia < outra.dia;
}

int Data::getDia() const {
    return this->dia;
}

int Data::getMes() const {
    return this->mes;
}

int Data::getAno() const {
    return this->ano;
}