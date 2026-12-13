#ifndef CARRINHOPREMIUM_H
#define CARRINHOPREMIUM_H

#include <string>

#include "Carrinho.h"
#include "IDesconto.h"

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
    bool descontoAplicado;

protected:
    double calcularDesconto(double subtotal) const override;
    void aposRemover() override;

public:
    static const int TAXA_MAXIMA = 50;

    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxa,
                    std::vector<std::string>* logGeral);

    std::string getTipo() const override;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void aplicarDesconto() override;
    void exibirCarrinho() const override;
};

#endif
