#include "Sistema.h"

#include <iostream>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"
#include "IDesconto.h"
#include "Util.h"

Sistema::Sistema() : entrada(logGeral) {}

Carrinho* Sistema::buscarCarrinho(const std::string& codigo) {
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        if (Util::mesmoTexto(carrinhos[i]->getCodigo(), codigo))
            return carrinhos[i].get();
    return nullptr;
}

void Sistema::listarCodigos() const {
    std::cout << "Carrinhos disponiveis:\n";
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        std::cout << "  " << carrinhos[i]->getCodigo() << " - "
                  << carrinhos[i]->getCliente() << "\n";
}

void Sistema::informar(const std::string& mensagem) {
    std::cout << mensagem << "\n";
    logGeral.push_back(mensagem);
}

void Sistema::informarCarrinho(const Carrinho& carrinho) {
    std::cout << carrinho.getUltimaMensagem() << "\n";
}

void Sistema::cancelar(const std::string& operacao) {
    informar(operacao + " cancelada pelo usuario");
}

void Sistema::cancelar(const std::string& operacao, const Carrinho& carrinho) {
    carrinho.registrarCancelamento(operacao);
    informarCarrinho(carrinho);
}

Carrinho* Sistema::pedirCarrinho() {
    if (carrinhos.empty()) {
        informar("Nenhum carrinho cadastrado. Use a opcao 1.");
        return nullptr;
    }

    listarCodigos();
    std::string codigo;
    if (!entrada.lerTexto("Codigo do carrinho: ", codigo)) {
        cancelar("Selecao de carrinho");
        return nullptr;
    }

    Carrinho* carrinho = buscarCarrinho(codigo);
    if (!carrinho)
        informar("Carrinho " + codigo + " nao encontrado.");
    return carrinho;
}

void Sistema::exibirMenu() const {
    std::cout << "\n===== CARRINHO DE COMPRAS =====\n"
              << "1 - Cadastrar carrinho\n"
              << "2 - Adicionar produto\n"
              << "3 - Remover produto\n"
              << "4 - Consultar total\n"
              << "5 - Aplicar desconto\n"
              << "6 - Exibir carrinho\n"
              << "7 - Exibir historico do carrinho\n"
              << "8 - Listar carrinhos\n"
              << "9 - Exibir historico geral\n"
              << "0 - Sair\n"
              << "(Enter vazio cancela uma operacao)\n";
}

void Sistema::cadastrarCarrinho() {
    const std::string operacao = "Operacao de cadastro";
    int tipo = 0;
    std::string codigo, cliente;

    if (!entrada.lerInteiro("Tipo (1 = Comum, 2 = Premium): ", 1, 2, tipo) ||
        !entrada.lerTexto("Codigo do carrinho: ", codigo))
        return cancelar(operacao);

    if (buscarCarrinho(codigo))
        return informar("Cadastro recusado: ja existe o carrinho " + codigo + ".");

    if (!entrada.lerNome("Cliente: ", cliente))
        return cancelar(operacao);

    if (tipo == 1) {
        int limite = 0;
        if (!entrada.lerInteiro("Limite de itens: ", 1, Carrinho::QTD_MAXIMA, limite))
            return cancelar(operacao);
        carrinhos.push_back(std::unique_ptr<Carrinho>(
            new CarrinhoComum(codigo, cliente, limite,
                              &logGeral)));
    } else {
        double taxa = 0.0;
        if (!entrada.lerDecimal("Taxa de desconto (%): ",
                                CarrinhoPremium::TAXA_MAXIMA, taxa))
            return cancelar(operacao);
        carrinhos.push_back(std::unique_ptr<Carrinho>(
            new CarrinhoPremium(codigo, cliente, taxa,
                                &logGeral)));
    }

    informarCarrinho(*carrinhos.back());
}

void Sistema::adicionarProduto(Carrinho& carrinho) {
    if (!carrinho.podeAdicionar())
        return informarCarrinho(carrinho);

    const std::string operacao = "Adicao";
    std::string nome;
    double preco = 0.0;
    int qtd = 0;

    if (!entrada.lerNome("Nome do produto: ", nome))
        return cancelar(operacao, carrinho);

    if (carrinho.buscarPreco(nome, preco))
        std::cout << "Produto ja no carrinho. Preco unitario de " << Util::moeda(preco) << ".\n";
    else if (!entrada.lerDecimal("Preco unitario: ", Carrinho::PRECO_MAXIMO, preco))
        return cancelar(operacao, carrinho);

    if (!entrada.lerInteiro("Quantidade: ", 1, Carrinho::QTD_MAXIMA, qtd))
        return cancelar(operacao, carrinho);

    IOperacoesCarrinho& operacoes = carrinho;
    operacoes.adicionarItem(nome, preco, qtd);
    informarCarrinho(carrinho);
}

void Sistema::removerProduto(Carrinho& carrinho) {
    if (!carrinho.podeRemover())
        return informarCarrinho(carrinho);

    std::string nome;
    if (!entrada.lerNome("Nome do produto: ", nome))
        return cancelar("Remocao", carrinho);

    int disponivel = carrinho.quantidadeDe(nome);
    if (disponivel > 1) {
        int qtd = 0;
        std::cout << "Quantidade no carrinho: " << disponivel << "\n";
        if (!entrada.lerInteiro("Quantas deseja remover? ", 1, disponivel, qtd))
            return cancelar("Remocao", carrinho);
        carrinho.removerItem(nome, qtd);
    } else {
        IOperacoesCarrinho& operacoes = carrinho;
        operacoes.removerItem(nome);
    }
    informarCarrinho(carrinho);
}

void Sistema::consultarTotal(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.consultarTotal();
    informarCarrinho(carrinho);
}

void Sistema::aplicarDesconto(Carrinho& carrinho) {
    IDesconto* desconto = dynamic_cast<IDesconto*>(&carrinho);

    if (!desconto) {
        carrinho.registrarRecusa("Aplicacao de desconto",
                                 "somente carrinho premium");
        return informarCarrinho(carrinho);
    }

    desconto->aplicarDesconto();
    informarCarrinho(carrinho);
}

void Sistema::exibirCarrinho(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.exibirCarrinho();
}

void Sistema::exibirHistorico(const Carrinho& carrinho) {
    carrinho.exibirHistorico();
}

void Sistema::listarCarrinhos() {
    if (carrinhos.empty())
        return informar("Nenhum carrinho cadastrado.");

    for (std::size_t i = 0; i < carrinhos.size(); ++i) {
        const Carrinho& atual = *carrinhos[i];
        std::cout << atual.getCodigo() << " - " << atual.getCliente() << " - "
                  << atual.getTipo() << " - " << Util::moeda(atual.getTotal()) << "\n";
    }
    logGeral.push_back("Carrinhos listados");
}

void Sistema::exibirHistoricoGeral() {
    logGeral.push_back("Historico geral consultado");
    std::cout << "--- Historico geral ---\n";
    for (std::size_t i = 0; i < logGeral.size(); ++i)
        std::cout << i + 1 << ". " << logGeral[i] << "\n";
}

void Sistema::executarNoCarrinho(Opcao opcao, Carrinho& carrinho) {
    switch (opcao) {
        case ADICIONAR: adicionarProduto(carrinho); break;
        case REMOVER:   removerProduto(carrinho);   break;
        case CONSULTAR: consultarTotal(carrinho);   break;
        case DESCONTO:  aplicarDesconto(carrinho);  break;
        case EXIBIR:    exibirCarrinho(carrinho);   break;
        case HISTORICO: exibirHistorico(carrinho);  break;
        default:        informar("Opcao invalida."); break;
    }
}

void Sistema::executarOpcao(Opcao opcao) {
    switch (opcao) {
        case CADASTRAR:       cadastrarCarrinho();    break;
        case LISTAR:          listarCarrinhos();      break;
        case HISTORICO_GERAL: exibirHistoricoGeral(); break;
        default: {
            Carrinho* carrinho = pedirCarrinho();
            if (carrinho) {
                entrada.acompanhar(carrinho);
                executarNoCarrinho(opcao, *carrinho);
                entrada.acompanhar(nullptr);
            }
            break;
        }
    }
}

void Sistema::executar() {
    while (!entrada.encerrada()) {
        exibirMenu();

        int opcao = SAIR;
        if (!entrada.lerInteiro("Opcao: ", SAIR, HISTORICO_GERAL, opcao)) {
            if (!entrada.encerrada())
                informar("Nenhuma opcao informada.");
            continue;
        }

        if (opcao == SAIR)
            break;

        executarOpcao(static_cast<Opcao>(opcao));
    }

    std::cout << "Encerrando. Volte sempre!\n";
}
