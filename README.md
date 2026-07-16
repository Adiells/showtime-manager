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

    class Ingresso {
        <<abstract>>
        -string tituloFilme
        -double precoBase
        +calcularPreco()* double
        +descrever(ostream) void
        +getTituloFilme() string
        +setLogDestruicao(vector~string~*) void
        +~Ingresso()
    }

    class IngressoPadrao {
        -int classificacaoIndicativa
        +calcularPreco() double
        +descrever(ostream) void
        +scanCode() string
        +canEnter(int idade) bool
        +~IngressoPadrao()
    }

    class IngressoPremium {
        -double taxaServico
        +calcularPreco() double
        +descrever(ostream) void
        +scanCode() string
        +canEnter(int idade) bool
        +~IngressoPremium()
    }

    class Escaneavel {
        <<interface>>
        +scanCode()* string
        +canEnter(int idade)* bool
        +~Escaneavel()
    }

    Filme <|-- FilmeRegular : Herança
    Filme <|-- Filme3D : Herança
    Ingresso <|-- IngressoPadrao : Herança
    Ingresso <|-- IngressoPremium : Herança
    Escaneavel <|.. IngressoPadrao : Interface
    Escaneavel <|.. IngressoPremium : Interface
    Sessao "1" *-- "1" Filme : Agregação/Ponteiro
    Sessao "1" *-- "1" Sala : Composição
    Cronograma "1" *-- "*" Sessao : Composição
```
---

## 4. Análise de Relações de Ciclo de Vida

No diagrama UML do sistema, as relações de dependência são definidas da seguinte forma:

* **Agregação ($\diamond$): `Sessao` $\diamond$–> `Filme`**
  * *Justificativa:* Um filme existe independentemente de qualquer sessão estar em cartaz (um catálogo mapeia filmes mesmo sem exibições ativas). O ciclo de vida do objeto `Movie` é gerenciado de forma externa e global; quando uma `Sessao` é destruída, o destrutor preserva a integridade da instância de `Movie` apontada, pois o filme não depende do ciclo de vida da exibição.
* **Composição ($\blacklozenge$): `Cronograma` $\blacklozenge$–> `Sessao`**
  * *Justificativa:* Uma sessão de exibição não possui razão de existir de forma isolada fora de uma grade horária física real. Assim, o `Cronograma` atua como a classe dona absoluta: ele instancia e aloca as sessões internamente e, no momento em que a sua própria estrutura deixa de existir ou é desalocada da memória, seu destrutor varre a coleção eliminando e limpando da memória todas as instâncias de `Sessao` dependentes associadas.

---

## 5. Herança Avançada

A hierarquia do TP2 usa `Ticket`/`Ingresso` como classe base abstrata, com `calculate_price()` como método virtual puro, `describe()` como método virtual com implementação padrão e destrutor virtual para permitir deleção segura via ponteiro para a base. As classes concretas `StandardTicket`/`IngressoPadrao` e `PremiumTicket`/`IngressoPremium` sobrescrevem os métodos puros; `StandardTicket::describe()` chama `Ticket::describe()` antes de complementar a saída, demonstrando reaproveitamento da implementação da base.

A interface pura `Scannable`/`Escaneavel` modela a capacidade de leitura e validação de entrada, independente da hierarquia principal. `StandardTicket` e `PremiumTicket` usam herança pública múltipla (`Ticket` + `Scannable`) sem diamante com estado, pois `Scannable` não possui atributos.

`PremiumTicket` foi marcado como `final` porque representa o produto de maior prioridade comercial do sistema: a regra de preço `precoBase + taxaServico` e a exigência de idade mínima de 18 anos não devem ser especializadas por subclasses. Essa marcação garante, em tempo de compilação, que nenhuma classe derive de `PremiumTicket` para alterar essas invariantes.

## 6. Como Rodar o Projeto

### Pré-requisitos
- Compilador compatível com C++17 (ex: GCC 9+ ou Clang 9+)
- CMake 3.15 ou superior
- Git (para download do Catch2 via FetchContent)

### Passo 1: Configurar a compilação (CMake)
Crie o diretório de build e configure o projeto em modo Debug para habilitar o AddressSanitizer:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

### Passo 2: Compilar o projeto
Compile os binários do executável principal (`showtime_manager`) e dos testes (`testes`):
```bash
cmake --build build
```

### Passo 3: Executar o sistema principal (Roteiro de Testes Manuais)
Rode o executável para visualizar a validação manual das classes, polimorfismo, encapsulamento e ciclo de vida:
```bash
./build/showtime_manager
```

### Passo 4: Executar os testes automatizados (Catch2)
Você pode rodar os testes via CTest ou executando o binário de testes diretamente:
```bash
# Via CTest (resumo)
cd build && ctest --output-on-failure

# Ou diretamente pelo binário (detalhado)
./build/testes
```
