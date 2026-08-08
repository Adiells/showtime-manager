# Showtime Manager — Motor de Catálogo e Sessões de Cinema

## 1. Identificação
| Campo      | Valor                  |
|------------|------------------------|
| **Nome**   | Adiel Emilson da Silva |
| **Matrícula** | 20250019830         |

---

## 2. Descrição do Domínio

O **Showtime Manager** é um motor utilitário para gerenciamento de catálogos e grades de exibição de cinemas. O sistema encapsula as regras de alocação de assentos em matrizes físicas de salas e a validação estrita de horários de sessões, impedindo colisões de cronogramas. No TP3, o sistema foi estendido com programação genérica (templates, CRTP, concepts, ranges), tratamento de erros (exceções, `optional`, `variant`), STL com concorrência, serialização JSON com versionamento, princípios SOLID com injeção de dependência, testes automatizados (Catch2) e interface gráfica (Qt6).

---

## 3. Diagrama UML de Classes

```mermaid
classDiagram
    class Movie {
        -string title_
        -int duration_minutes_
        -int rating_age_
        +get_title() string
        +get_duration_minutes() int
        +get_rating_age() int
        +calculate_base_price() double
        +alive()$ int
    }

    class Room {
        -int id_
        -int rows_
        -int columns_
        +get_id() int
        +get_rows() int
        +get_columns() int
        +calculate_total_capacity() int
    }

    class Session {
        -shared_ptr~Movie~ movie_
        -Room room_
        -int start_time_minutes_
        -vector~vector~bool~~ seats_
        +get_start_time_minutes() int
        +get_end_time_minutes() int
        +reserve_seat(int, int) bool
    }

    class Schedule {
        -vector~unique_ptr~Session~~ sessions_
        +create_and_add_session() bool
        +get_sessions_count() int
    }

    class Ticket {
        <<abstract>>
        #string movie_title_
        #double base_price_
        +calculate_price()* double
        +describe(ostream) void
        +get_movie_title() string
    }

    class StandardTicket {
        -int rating_age_
        +calculate_price() double
        +scan_code() string
        +can_enter(int) bool
        +alive()$ int
    }

    class PremiumTicket {
        <<final>>
        -double service_fee_
        +calculate_price() double
        +scan_code() string
        +can_enter(int) bool
    }

    class Scannable {
        <<interface>>
        +scan_code()* string
        +can_enter(int)* bool
    }

    class repository {
        <<interface>>
        +save(cinema_state)* void
        +load()* cinema_state
    }

    class json_repository {
        -string file_path_
        +save(cinema_state) void
        +load() cinema_state
    }

    class memory_repository {
        -cinema_state stored_state_
        +save(cinema_state) void
        +load() cinema_state
    }

    class showtime_app {
        -repository~ repo_
        -cinema_state state_
        +add_movie(Movie) void
        +add_room(Room) void
        +remove_movie(size_t) bool
        +calculate_total_revenue() double
        +save() void
        +load() void
    }

    Ticket <|-- StandardTicket : herança
    Ticket <|-- PremiumTicket : herança
    Scannable <|.. StandardTicket : interface
    Scannable <|.. PremiumTicket : interface
    Session o-- Movie : agregação
    Session *-- Room : composição
    Schedule *-- Session : composição
    repository <|.. json_repository : implementação
    repository <|.. memory_repository : implementação
    showtime_app --> repository : injeção (DIP)
```

---

## 4. Relações de Ciclo de Vida

* **Agregação (◇): `Session` ◇→ `Movie`**
  Um filme existe independentemente de qualquer sessão. O `shared_ptr<const Movie>` permite que múltiplas sessões referenciem o mesmo filme; quando uma sessão é destruída, o filme permanece vivo enquanto houver referências.

* **Composição (◆): `Schedule` ◆→ `Session`**
  Uma sessão não existe fora de um cronograma. O `Schedule` detém `unique_ptr<Session>`: ao destruir o cronograma, todas as sessões são destruídas automaticamente por RAII.

---

## 5. Herança e Polimorfismo (TP2)

`Ticket` é a classe base abstrata com `calculate_price()` virtual puro, `describe()` virtual com implementação padrão e destrutor virtual. `StandardTicket` e `PremiumTicket` sobrescrevem os métodos puros. `StandardTicket::describe()` invoca `Ticket::describe()` (reaproveitamento da base).

A interface pura `Scannable` modela leitura/validação de ingresso, independente da hierarquia `Ticket`. `StandardTicket` e `PremiumTicket` usam herança múltipla (`Ticket` + `Scannable`) sem diamante com estado.

`PremiumTicket` é `final`: a regra `base_price_ + service_fee_` e idade mínima de 18 anos não devem ser especializadas.

---

## 6. Programação Genérica (TP3 — Q1)

### O que o template `registry<T>` abstrai

O template `registry<T>` (`src/registry.hpp`) é um **registro tipado e reutilizável** para coleções do domínio. Encapsula inserção, busca por predicado (retornando `std::optional`), acesso por índice e iteração — sem expor a estrutura interna. É restringido pelo concept `registrable` (exige `get_title() const → string`).

Instanciado no `main()` com dois tipos distintos:
- `registry<Movie>` — catálogo de filmes
- `registry<StandardTicket>` — catálogo de ingressos

### Por que CRTP em vez de herança virtual

O mixin `counted<Derived>` (`src/counted.hpp`) usa CRTP para contagem estática de instâncias vivas de `Movie` e `StandardTicket` **sem custo de vtable**. Cada classe derivada tem seu contador independente, resolvido em tempo de compilação. Um método virtual `alive()` exigiria vtable e despacho dinâmico a cada chamada — desnecessário para um comportamento puramente estático.

### Pipeline de ranges — antes/depois

**Antes (laço tradicional):**
```cpp
std::vector<std::string> titles;
for (const auto& m : movies) {
    if (m.calculate_base_price() > 22.0) {
        titles.push_back(m.get_title());
    }
}
```

**Depois (pipeline de ranges C++20):**
```cpp
auto titles = movies
    | rv::filter([](const Movie& m) { return m.calculate_base_price() > 22.0; })
    | rv::transform([](const Movie& m) { return m.get_title(); });
```

O pipeline é mais declarativo: expressa **o que** se quer sem gerenciar estado intermediário. A composição com `|` é preguiçosa (*lazy*) — nenhum vetor temporário é criado.

---

## 7. Tratamento de Erros (TP3 — Q2)

- **Hierarquia de exceções** (`src/domain_error.hpp`): `showtime_error` (base, herda de `std::runtime_error`) → `invalid_movie_error` e `seat_reservation_error`. Capturadas pela base com `catch (const showtime_error&)`.
- **`std::optional`**: `registry::find_by()` retorna `std::nullopt` quando não encontra, sem lançar exceção nem retornar ponteiro nulo.
- **`std::variant`**: `operation_result = std::variant<double, std::string>` representa sucesso (receita) ou erro (mensagem). Tratado com `std::visit` e verificado com `std::holds_alternative`.

---

## 8. STL e Concorrência (TP3 — Q3)

### Contêineres (2 tipos distintos)
- `std::map<int, Movie>`: índice de filmes por duração — mantém ordem por chave, busca O(log n).
- `std::unordered_set<std::string>`: categorias únicas — garante unicidade com acesso amortizado O(1).

### Algoritmos (3+) e lambda com captura
1. `std::sort` — ordena filmes por preço (comparador lambda)
2. `std::count_if` — conta filmes acima de um limite (lambda **com captura** de `min_price`)
3. `std::accumulate` — soma total dos preços base

### Concorrência
- `std::async(std::launch::async, ...)` calcula `calculate_base_price()` de cada filme em paralelo. A operação é genuinamente independente: cada cálculo depende apenas dos atributos internos do próprio `Movie`, sem estado compartilhado.
- `std::mutex` + `std::lock_guard` protegem a soma compartilhada (`parallel_sum`).
- Resultados coletados via `future::get()`.
- ThreadSanitizer (`-fsanitize=thread`) não reporta data races.

---

## 9. Serialização e SOLID (TP3 — Q4)

### Serialização JSON
- Funções não-intrusivas `to_json`/`from_json` em `src/serialization.hpp` para `Movie`, `Room` e `cinema_state`.
- Campo `"version": 1` no documento raiz, com tratamento por versão e espaço para evolução.
- Campo `"type"` em cada entidade para identificação do tipo concreto.
- Dependência `nlohmann/json` configurada como header local (`src/third_party/nlohmann/json.hpp`).

### SOLID

| Princípio | Onde aparece no projeto |
|-----------|------------------------|
| **SRP** | `Movie` cuida de dados/preço; `Session` de assentos/horário; `showtime_app` de orquestração; `repository` de persistência. **Refatoração SRP:** a validação de filmes foi extraída de `main.cpp` para `showtime_app::validate_movie()`, e a persistência para `repository`. |
| **OCP** | A hierarquia `Ticket` → `StandardTicket`/`PremiumTicket` aceita novos tipos sem modificar código existente. **Ponto de extensão OCP:** para adicionar `StudentTicket`, basta derivar de `Ticket` — nenhuma alteração em `highest_value_ticket()` ou `showtime_app`. Analogamente, `database_repository` pode ser adicionado sem alterar `showtime_app`. |
| **LSP** | `StandardTicket` e `PremiumTicket` substituem `Ticket*` sem alterar comportamento. `json_repository` e `memory_repository` são intercambiáveis via `repository&`. |
| **ISP** | `Scannable` declara apenas `scan_code()` e `can_enter()`. Clientes que escaneiam não dependem de `calculate_price()` ou `describe()`. |
| **DIP** | `showtime_app` depende da **abstração** `repository&`, recebida por injeção no construtor. Em produção recebe `json_repository` (disco); em testes recebe `memory_repository` (memória). Nenhuma referência concreta de infraestrutura na classe de alto nível. |

---

## 10. Testes Automatizados — Catch2 (TP3 — Q5)

O `CMakeLists.txt` configura Catch2 v3 com `FetchContent` (`GIT_TAG v3.5.2`) quando o pacote não está instalado no sistema. Para ambientes sem rede, há um shim local de compatibilidade ativável com `-DSHOWTIME_USE_BUNDLED_CATCH_SHIM=ON`; ele preserva a execução dos testes, mas o caminho principal de correção é Catch2 v3.

Arquivo: `tests/test_tp3.cpp` — 8 TEST_CASEs:

| # | Teste | Questão |
|---|-------|---------|
| 1 | Template `registry` + concept `priceable` | Q1 |
| 2 | CRTP contagem de instâncias sem vtable | Q1-B |
| 3 | Exceções do domínio (`REQUIRE_THROWS_AS` pela base) + `optional` | Q2 |
| 4 | Serialização round-trip com `memory_repository` | Q4 |
| 5 | DIP — `showtime_app` com `memory_repository` (sem disco) | Q4 |
| 6 | Destrutor virtual (derivada antes da base) | TP2 |
| 7 | Polimorfismo dinâmico (`calculate_price`) | TP2 |
| 8 | Interface pura `Scannable` por referência | TP2 |

```bash
cd build && ctest --output-on-failure
# Resultado: All tests passed (8 test cases)
```

---

## 11. Interface Gráfica — Qt6 (TP3 — Q6)

### Build

O CMake detecta Qt6 automaticamente com `find_package(Qt6 COMPONENTS Widgets)`. No Arch Linux:
```bash
sudo pacman -S qt6-base
```

Compilação e execução:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/gui
```

Se Qt6 não estiver instalado, apenas o target `gui` é omitido — o resto compila normalmente.

### Funcionalidades
- **Listar filmes:** tabela com título, duração, classificação e preço base
- **Adicionar filme:** campos de entrada validados pela lógica de domínio
- **Remover filme:** remove o filme selecionado
- **Calcular receita:** soma dos preços base de todos os filmes
- **Salvar JSON / Carregar JSON:** persiste e restaura o estado via serialização (Q4)

### Arquitetura
A janela (`main_window`) é uma **camada fina**: nenhuma regra de negócio na classe de janela. Todos os botões delegam para `showtime_app`, que usa o `repository` injetado (DIP). A mesma lógica é testável sem GUI via `memory_repository`.

### Screenshot
![Interface Gráfica Qt6 — Showtime Manager](docs/images/gui_screenshot.png)

---

## 12. Como Rodar o Projeto

### Pré-requisitos
- Compilador compatível com **C++20** (GCC 10+ ou Clang 12+)
- CMake 3.16+
- Qt6 (opcional, para a interface gráfica)

### Compilação
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### Executar o sistema principal
```bash
./build/showtime_manager
```

### Testes automatizados
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Fallback sem rede para baixar Catch2:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DSHOWTIME_USE_BUNDLED_CATCH_SHIM=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

### Interface gráfica
```bash
./build/gui
```

### Verificação com ThreadSanitizer
```bash
cmake -B build-tsan -DCMAKE_BUILD_TYPE=Debug \
    -DSHOWTIME_ENABLE_ASAN=OFF \
    -DSHOWTIME_ENABLE_TSAN=ON \
    -DBUILD_TESTING=OFF
cmake --build build-tsan
./build-tsan/showtime_manager
# Esperado: nenhum "WARNING: ThreadSanitizer: data race"
```

Versao sem rede, caso seja necessario configurar testes no mesmo ambiente:
```bash
cmake -B build-tsan -DCMAKE_BUILD_TYPE=Debug \
    -DSHOWTIME_ENABLE_ASAN=OFF \
    -DSHOWTIME_ENABLE_TSAN=ON \
    -DSHOWTIME_USE_BUNDLED_CATCH_SHIM=ON \
    -DBUILD_TESTING=OFF
cmake --build build-tsan
./build-tsan/showtime_manager
# Esperado: nenhum "WARNING: ThreadSanitizer: data race"
```

### Verificação com AddressSanitizer
A compilação em modo `Debug` já ativa `-fsanitize=address,undefined` automaticamente:
```bash
./build/showtime_manager
# Esperado: nenhum "ERROR: AddressSanitizer"
```
