# sistema_carrinho_de_compras

Sistema de carrinho de compras em C++ desenvolvido com Programação Orientada a Objetos, usando herança, classes abstratas, interfaces e polimorfismo. O programa permite cadastrar carrinhos (comum e premium), adicionar e remover produtos, consultar o total e aplicar desconto no carrinho premium, tudo por um menu interativo no terminal. Além disso, ele registra o histórico de cada carrinho e um histórico geral das operações.

## Funcionalidades

| Opção | Ação |
|---|---|
| 1 | Cadastrar carrinho |
| 2 | Adicionar produto |
| 3 | Remover produto |
| 4 | Consultar total |
| 5 | Aplicar desconto (somente premium) |
| 6 | Exibir carrinho |
| 7 | Exibir histórico do carrinho |
| 8 | Listar carrinhos |
| 9 | Exibir histórico geral |
| 0 | Sair |

Para cancelar uma operação, basta apertar Enter sem digitar nada.

## Diagrama de Classes

```mermaid
classDiagram
    class IOperacoesCarrinho {
        <<interface>>
        +adicionarItem(string nome, double preco, int qtd) bool
        +removerItem(string nome) bool
        +consultarTotal() double
        +exibirCarrinho() void
    }

    class IDesconto {
        <<interface>>
        +aplicarDesconto() void
    }

    class Carrinho {
        <<abstract>>
        -string codigo
        -string cliente
        -double total
        -vector~string~ itens
        -vector~DadosItem~ detalhes
        -vector~string~ historico
        +adicionarItem(string nome, double preco, int qtd)* bool
        +removerItem(string nome) bool
        +removerItem(string nome, int qtd) bool
        +consultarTotal() double
        +exibirCarrinho() void
        +exibirHistorico() void
    }

    class CarrinhoComum {
        -int limiteItens
        +adicionarItem(string nome, double preco, int qtd) bool
        +exibirCarrinho() void
    }

    class CarrinhoPremium {
        -double taxaDesconto
        -bool descontoAplicado
        +adicionarItem(string nome, double preco, int qtd) bool
        +aplicarDesconto() void
        +exibirCarrinho() void
    }

    IOperacoesCarrinho <|.. Carrinho
    Carrinho <|-- CarrinhoComum
    Carrinho <|-- CarrinhoPremium
    IDesconto <|.. CarrinhoPremium
```

O diagrama mostra os atributos e métodos principais.

## Conceitos de POO aplicados

- **Interfaces:** `IOperacoesCarrinho` e `IDesconto` têm métodos virtuais puros e dizem o que as classes devem fazer.
- **Classe abstrata:** `Carrinho` não pode ser instanciada, pois tem métodos virtuais puros, como `adicionarItem()`.
- **Herança:** `CarrinhoComum` e `CarrinhoPremium` herdam os atributos e métodos de `Carrinho`.
- **Polimorfismo:** os carrinhos ficam em um `vector<unique_ptr<Carrinho>>`, e cada tipo executa a sua própria versão de `exibirCarrinho()` e das regras de adição.
- **Sobrecarga:** há dois métodos `removerItem()`, um remove o produto inteiro e o outro apenas a quantidade escolhida.
- **Encapsulamento:** os atributos são privados e acessados por métodos.
- **Destrutor virtual:** garante a destruição correta dos objetos por ponteiros da classe base.
- **`dynamic_cast`:** aplica desconto somente em carrinhos que realizam `IDesconto`.

## Regras do sistema

- O limite do carrinho comum conta unidades, ou seja, três produtos iguais são três itens.
- O desconto do carrinho premium pode ser de 0,01% a 50% e é aplicado uma única vez. Ele vale para os itens adicionados depois e é cancelado se o carrinho ficar vazio.
- Se um produto tiver mais de uma unidade, é possível escolher quantas remover.

DESENVOLVIDO POR JOÃO HENRIQUE SANTOS PEREIRA DO 2º SEMESTRE DE CIÊNCIA DA COMPUTAÇÃO - IFCE TIANGUÁ
