#ifndef DATA_H
#define DATA_H

#include <string>

class Data {
private:
    int dia;
    int mes;
    int ano;

public:
    Data(int dia, int mes, int ano);

    static Data parse(const std::string& texto);

    int calcularIdadeEm(const Data& dataReferencia) const;

    // Sobrecarga do operador < para comparar datas (mais antigo = menor)
    bool operator<(const Data& outra) const;

    int getDia() const;
    int getMes() const;
    int getAno() const;
};

#endif