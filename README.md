# Showtime Manager — Motor de Catálogo e Sessões de Cinema

## 1. Identificação
* **Nome:** Adiel Emilson da Silva
* **Matrícula:** 20250019830

---

## 2. Descrição do Domínio (Showtime Manager)
O projeto consiste em um motor utilitário para gerenciamento de catálogos e grades de exibição de cinemas. O sistema lida de forma encapsulada com as regras de alocação de assentos em matrizes físicas de salas e validação estrita de horários de sessões, impedindo colisões de cronogramas através de limites temporais operados de forma polimórfica com base no tipo de filme transmitido.

---

## 3. Diagrama UML de Classes (Mermaid)

```mermaid
classDiagram
    class Filme {
        -string titulo
        -int duracaoMinutos
        -int classificacao
        +getTitulo() string
        +getDuracaoMinutos() int
        +calcularPrecoBase()* double
    }

    class FilmeRegular {
        +calcularPrecoBase() double
    }

    class Filme3D {
        -double taxaOculos
        +calcularPrecoBase() double
    }

    class Sala {
        -int numero
        -int linhas
        -int colunas
        +getLinhas() int
        +getColunas() int
        +getNumero() int
    }

    class Sessao {
        -Filme* filme
        -Sala sala
        -int horarioInicioMinutos
        -vector~vector~bool~~ assentos
        +getHorarioInicio() int
        +getHorarioFim() int
        +reservarAssento(int linha, int coluna) bool
        +exibirMapaAssentos() void
        +getFilme() Filme*
    }

    class Cronograma {
        -int idSala
        -vector~Sessao~ sessoes
        +adicionarSessao(Sessao novaSessao) bool
        -verificarColisao(Sessao s) bool
        +listarSessoes() void
    }

    Filme <|-- FilmeRegular : Herança
    Filme <|-- Filme3D : Herança
    Sessao "1" *-- "1" Filme : Agregação/Ponteiro
    Sessao "1" *-- "1" Sala : Composição
    Cronograma "1" *-- "*" Sessao : Composição
```
---

## 5. Análise de Relações de Ciclo de Vida

No diagrama UML do sistema, as relações de dependência são definidas da seguinte forma:

* **Agregação ($\diamond$): `Sessao` $\diamond$–> `Filme`**
  * *Justificativa:* Um filme existe independentemente de qualquer sessão estar em cartaz (um catálogo mapeia filmes mesmo sem exibições ativas). O ciclo de vida do objeto `Movie` é gerenciado de forma externa e global; quando uma `Sessao` é destruída, o destrutor preserva a integridade da instância de `Movie` apontada, pois o filme não depende do ciclo de vida da exibição.
* **Composição ($\blacklozenge$): `Cronograma` $\blacklozenge$–> `Sessao`**
  * *Justificativa:* Uma sessão de exibição não possui razão de existir de forma isolada fora de uma grade horária física real. Assim, o `Cronograma` atua como a classe dona absoluta: ele instancia e aloca as sessões internamente e, no momento em que a sua própria estrutura deixa de existir ou é desalocada da memória, seu destrutor varre a coleção eliminando e limpando da memória todas as instâncias de `Sessao` dependentes associadas.


