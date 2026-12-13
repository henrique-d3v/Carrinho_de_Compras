#include "CarrinhoPremium.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

#include "Util.h"

const int CarrinhoPremium::TAXA_MAXIMA;

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente,
        double taxa, std::vector<std::string>* logGeral)
    : Carrinho(codigo, cliente, logGeral), taxaDesconto(taxa), descontoAplicado(false) {
    if (!std::isfinite(taxa) || taxa < 0.01 || taxa > TAXA_MAXIMA)
        throw std::invalid_argument("Taxa de desconto invalida");
    registrarCriacao();
}

std::string CarrinhoPremium::getTipo() const {
    return "Carrinho Premium";
}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    return Carrinho::adicionarItem(nome, preco, qtd);
}

double CarrinhoPremium::calcularDesconto(double subtotal) const {
    if (!descontoAplicado)
        return 0.0;
    return Util::arredondar(subtotal * taxaDesconto / 100.0);
}

void CarrinhoPremium::aposRemover() {
    if (estaVazio() && descontoAplicado) {
        descontoAplicado = false;
        registrar("Desconto cancelado (carrinho vazio)");
    }
}

void CarrinhoPremium::aplicarDesconto() {
    iniciarOperacao();

    if (estaVazio()) {
        registrar("Desconto recusado (carrinho vazio)");
        return;
    }
    if (descontoAplicado) {
        registrar("Desconto recusado (ja aplicado)");
        return;
    }

    double totalAnterior = getTotal();
    descontoAplicado = true;
    atualizarTotal();

    if (Util::centavos(totalAnterior) == Util::centavos(getTotal())) {
        descontoAplicado = false;
        registrar("Desconto recusado (valor menor que R$ 0.01)");
        return;
    }

    registrar("Desconto aplicado: -" + Util::moeda(totalAnterior - getTotal()) +
              " (total atual do carrinho: " + Util::moeda(getTotal()) + ")");
}

void CarrinhoPremium::exibirCarrinho() const {
    Carrinho::exibirCarrinho();
    std::cout << "Taxa    : " << taxaDesconto << "% ("
              << (descontoAplicado ? "aplicada" : "nao aplicada") << ")\n";
}
