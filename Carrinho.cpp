#include "Carrinho.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

#include "Util.h"

const int Carrinho::QTD_MAXIMA;
const int Carrinho::MAX_PRODUTOS;
const double Carrinho::PRECO_MAXIMO = 1e6;

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente,
                   std::vector<std::string>* logGeral)
    : codigo(codigo), cliente(cliente), total(0.0),
      logGeral(logGeral) {
    if (codigo.empty() || !Util::temLetra(cliente))
        throw std::invalid_argument("Codigo ou cliente invalido");
}

void Carrinho::registrarCriacao() const {
    registrar("Carrinho " + codigo + " criado para o cliente " + cliente);
}

const std::string& Carrinho::getCodigo() const { return codigo; }
const std::string& Carrinho::getCliente() const { return cliente; }
const std::string& Carrinho::getUltimaMensagem() const { return mensagemAtual; }
double Carrinho::getTotal() const { return total; }

void Carrinho::iniciarOperacao() const {
    mensagemAtual.clear();
}

void Carrinho::registrar(const std::string& texto) const {
    historico.push_back(texto);
    if (logGeral)
        logGeral->push_back("[" + codigo + "] " + texto);
    if (!mensagemAtual.empty())
        mensagemAtual += "\n";
    mensagemAtual += texto;
}

void Carrinho::registrarCancelamento(const std::string& operacao) const {
    iniciarOperacao();
    registrar(operacao + " cancelada pelo usuario");
}

void Carrinho::registrarRecusa(const std::string& assunto,
                               const std::string& motivo) const {
    iniciarOperacao();
    registrar(assunto + " recusada: " + motivo);
}

int Carrinho::buscarItem(const std::string& nome) const {
    for (std::size_t i = 0; i < itens.size(); ++i)
        if (Util::mesmoTexto(itens[i], nome))
            return static_cast<int>(i);
    return -1;
}

bool Carrinho::buscarPreco(const std::string& nome, double& preco) const {
    int indice = buscarItem(nome);
    if (indice < 0)
        return false;
    preco = detalhes[indice].preco;
    return true;
}

double Carrinho::calcularSubtotal() const {
    double subtotal = 0.0;
    for (std::size_t i = 0; i < detalhes.size(); ++i)
        subtotal += detalhes[i].preco * detalhes[i].quantidade;
    return Util::arredondar(subtotal);
}

bool Carrinho::estaVazio() const {
    return itens.empty();
}

int Carrinho::contarUnidades() const {
    int unidades = 0;
    for (std::size_t i = 0; i < detalhes.size(); ++i)
        unidades += detalhes[i].quantidade;
    return unidades;
}

bool Carrinho::aceitaQuantidade(const std::string&, int) const {
    return true;
}

double Carrinho::calcularDesconto(double) const {
    return 0.0;
}

bool Carrinho::podeAdicionar() const {
    return true;
}

bool Carrinho::podeRemover() const {
    if (!estaVazio())
        return true;
    iniciarOperacao();
    registrar("Remocao recusada (carrinho vazio)");
    return false;
}

void Carrinho::atualizarTotal() {
    double subtotal = calcularSubtotal();
    total = Util::arredondar(subtotal - calcularDesconto(subtotal));
}

bool Carrinho::validarItem(const std::string& nome, double preco, int qtd) const {
    if (!Util::temLetra(nome) || !std::isfinite(preco) || preco > PRECO_MAXIMO ||
        Util::centavos(preco) <= 0 || qtd <= 0 || qtd > QTD_MAXIMA) {
        registrar("Adicao recusada (dados invalidos)");
        return false;
    }

    int indice = buscarItem(nome);
    if (indice < 0 && itens.size() >= static_cast<std::size_t>(MAX_PRODUTOS)) {
        registrar("Adicao recusada (maximo de produtos diferentes)");
        return false;
    }
    if (indice >= 0) {
        if (Util::centavos(detalhes[indice].preco) != Util::centavos(preco)) {
            registrar("Adicao de " + itens[indice] +
                      " recusada: ja esta no carrinho a " +
                      Util::moeda(detalhes[indice].preco));
            return false;
        }
        if (qtd > QTD_MAXIMA - detalhes[indice].quantidade) {
            registrar("Adicao de " + itens[indice] +
                      " recusada (quantidade maxima)");
            return false;
        }
    }
    return true;
}

void Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    int indice = buscarItem(nome);

    if (indice >= 0) {
        detalhes[indice].quantidade += qtd;
    } else {
        DadosItem registro = {Util::arredondar(preco), qtd};
        detalhes.reserve(detalhes.size() + 1);
        itens.push_back(nome);
        detalhes.push_back(registro);
        indice = static_cast<int>(itens.size()) - 1;
    }

    atualizarTotal();
    registrar("Adicionado: " + std::to_string(qtd) + "x " + itens[indice] +
              " de " + Util::moeda(detalhes[indice].preco) +
              " (total atual do carrinho: " + Util::moeda(total) + ")");
}

bool Carrinho::adicionarItem(const std::string& nome, double preco, int qtd) {
    iniciarOperacao();

    if (!validarItem(nome, preco, qtd) || !aceitaQuantidade(nome, qtd))
        return false;

    inserirItem(nome, preco, qtd);
    return true;
}

bool Carrinho::removerItem(const std::string& nome) {
    if (!podeRemover())
        return false;
    iniciarOperacao();

    int indice = buscarItem(nome);
    if (indice < 0) {
        registrar("Remocao de " + nome + " recusada (produto nao encontrado)");
        return false;
    }

    std::string nomeRemovido = itens[indice];
    itens.erase(itens.begin() + indice);
    detalhes.erase(detalhes.begin() + indice);

    atualizarTotal();
    registrar("Removido: " + nomeRemovido + " (total atual do carrinho: " + Util::moeda(total) + ")");
    aposRemover();
    return true;
}

bool Carrinho::removerItem(const std::string& nome, int qtd) {
    int indice = buscarItem(nome);
    if (indice < 0 || qtd == detalhes[indice].quantidade)
        return removerItem(nome);

    iniciarOperacao();
    if (qtd <= 0 || qtd > detalhes[indice].quantidade) {
        registrar("Remocao de " + itens[indice] + " recusada (quantidade invalida)");
        return false;
    }

    detalhes[indice].quantidade -= qtd;
    atualizarTotal();
    registrar("Removido: " + std::to_string(qtd) + "x " + itens[indice] +
              " (total atual do carrinho: " + Util::moeda(total) + ")");
    return true;
}

int Carrinho::quantidadeDe(const std::string& nome) const {
    int indice = buscarItem(nome);
    return indice < 0 ? 0 : detalhes[indice].quantidade;
}

double Carrinho::consultarTotal() const {
    iniciarOperacao();
    registrar("Total: " + Util::moeda(total));
    return total;
}

void Carrinho::exibirCarrinho() const {
    std::cout << "Tipo    : " << getTipo() << "\n"
              << "Codigo  : " << codigo << "\n"
              << "Cliente : " << cliente << "\n";

    if (estaVazio())
        std::cout << "Carrinho vazio.\n";

    for (std::size_t i = 0; i < itens.size(); ++i)
        std::cout << i + 1 << ". " << itens[i] << " - " << detalhes[i].quantidade
                  << "x " << Util::moeda(detalhes[i].preco) << " = "
                  << Util::moeda(detalhes[i].preco * detalhes[i].quantidade) << "\n";

    double subtotal = calcularSubtotal();
    std::cout << "Subtotal: " << Util::moeda(subtotal) << "\n"
              << "Desconto: " << Util::moeda(subtotal - total) << "\n"
              << "Total   : " << Util::moeda(total) << "\n";

    iniciarOperacao();
    registrar("Carrinho exibido");
}

void Carrinho::exibirHistorico() const {
    iniciarOperacao();
    registrar("Historico consultado");

    std::cout << "--- Historico do carrinho " << codigo << " ---\n";
    for (std::size_t i = 0; i < historico.size(); ++i)
        std::cout << i + 1 << ". " << historico[i] << "\n";
}
