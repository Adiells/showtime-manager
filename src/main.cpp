#include "Movie.hpp"
#include "Room.hpp"
#include "Schedule.hpp"
#include "Ticket.hpp"
#include "registry.hpp"
#include "concepts.hpp"
#include "counted.hpp"
#include "domain_error.hpp"
#include "app.hpp"
#include "json_repository.hpp"
#include "memory_repository.hpp"
#include "serialization.hpp"

#include <algorithm>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <numeric>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

namespace rv = std::ranges::views;

int main() {
    std::cout << "=== TP3 — SHOWTIME MANAGER — ROTEIRO COMPLETO ===\n\n";

    // ================================================================
    // Q1-A: Template reutilizavel instanciado com 2+ tipos
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q1-A] Template registry<T> com dois tipos:\n";
    std::cout << "############################################\n";

    // Instancia 1: registry<Movie>
    registry<Movie> movie_catalog;
    movie_catalog.add(Movie("Interstellar", 169, 12));
    movie_catalog.add(Movie("Duna 2", 166, 14));
    movie_catalog.add(Movie("Oppenheimer", 180, 16));
    movie_catalog.add(Movie("Barbie", 114, 10));
    movie_catalog.add(Movie("Curtas", 30, 0));

    std::cout << "registry<Movie> com " << movie_catalog.size() << " filmes registrados.\n";
    for (std::size_t i = 0; i < movie_catalog.size(); ++i) {
        std::cout << "  - " << movie_catalog.at(i).get_title()
                  << " (" << movie_catalog.at(i).get_duration_minutes() << " min, R$ "
                  << movie_catalog.at(i).calculate_base_price() << ")\n";
    }

    // Instancia 2: registry<StandardTicket>
    registry<StandardTicket> ticket_catalog;
    ticket_catalog.add(StandardTicket("Interstellar", 25.50, 12));
    ticket_catalog.add(StandardTicket("Duna 2", 30.00, 14));
    ticket_catalog.add(StandardTicket("Oppenheimer", 27.50, 16));

    std::cout << "\nregistry<StandardTicket> com " << ticket_catalog.size() << " ingressos registrados.\n";
    for (std::size_t i = 0; i < ticket_catalog.size(); ++i) {
        std::cout << "  - " << ticket_catalog.at(i).get_title()
                  << " (R$ " << ticket_catalog.at(i).calculate_price() << ")\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q1-B: CRTP - contagem de instancias sem vtable
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q1-B] CRTP: contagem estatica de instancias:\n";
    std::cout << "############################################\n";
    std::cout << "Movie::alive()          = " << Movie::alive() << " instancias\n";
    std::cout << "StandardTicket::alive() = " << StandardTicket::alive() << " instancias\n";
    {
        Movie temp("Temporario", 90, 10);
        std::cout << "Apos criar 'Temporario': Movie::alive() = " << Movie::alive() << "\n";
    }
    std::cout << "Apos destruir 'Temporario': Movie::alive() = " << Movie::alive() << "\n\n";

    // ================================================================
    // Q1-C/D: Concept priceable restringindo total_revenue
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q1-C/D] Concept priceable + total_revenue:\n";
    std::cout << "############################################\n";

    // total_revenue so aceita tipos que satisfacam priceable (calculate_price() const -> double).
    // Se tentarmos total_revenue(std::vector<int>{1,2,3}), o compilador emitira:
    //   "constraints not satisfied" citando o concept priceable.
    // Descomente a linha abaixo para verificar o erro de compilação claro:
    // double erro_concept = total_revenue(std::vector<int>{1, 2, 3});
    double revenue = total_revenue(ticket_catalog.items());
    std::cout << "Receita total dos ingressos (via concept priceable): R$ " << revenue << "\n\n";

    // ================================================================
    // Q1-E: Pipeline de ranges com 2+ adaptadores
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q1-E] Pipeline de ranges (filter + transform):\n";
    std::cout << "############################################\n";

    // Pipeline: filtra filmes com preco > 22 e extrai titulos
    std::cout << "Filmes com preco base > R$ 22.00:\n";
    auto expensive_titles = movie_catalog.items()
        | rv::filter([](const Movie& m) { return m.calculate_base_price() > 22.0; })
        | rv::transform([](const Movie& m) { return m.get_title(); });
    for (const auto& title : expensive_titles) {
        std::cout << "  -> " << title << "\n";
    }

    // Pipeline 2: filtra filmes longos (>120min) e pega os 2 primeiros
    std::cout << "Primeiros 2 filmes com duracao > 120 min:\n";
    auto long_movies = movie_catalog.items()
        | rv::filter([](const Movie& m) { return m.get_duration_minutes() > 120; })
        | rv::take(2);
    for (const auto& m : long_movies) {
        std::cout << "  -> " << m.get_title() << " (" << m.get_duration_minutes() << " min)\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q2-A: Hierarquia de excecoes propria
    // Q2-D: try/catch capturando pela BASE
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q2-A/D] Excecoes do dominio (captura pela base):\n";
    std::cout << "############################################\n";

    // Tentativa de criar filme invalido (titulo vazio)
    try {
        memory_repository test_repo;
        showtime_app test_app(test_repo);
        test_app.add_movie(Movie("", 0, 0)); // titulo vazio -> lanca invalid_movie_error
    } catch (const showtime_error& e) {
        // Captura pela BASE showtime_error, mas a mensagem e da derivada
        std::cout << "Excecao capturada pela base showtime_error: " << e.what() << "\n";
    }

    // Tentativa com reserva de assento invalida
    try {
        throw seat_reservation_error("assento (99,99) fora dos limites da sala");
    } catch (const showtime_error& e) {
        std::cout << "Excecao capturada pela base showtime_error: " << e.what() << "\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q2-B: optional para busca que pode falhar
    // Q2-D: Demonstra os dois casos (achou / nao achou)
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q2-B/D] std::optional (busca por predicado):\n";
    std::cout << "############################################\n";

    // Caso 1: encontra o filme
    auto found = movie_catalog.find_by(
        [](const Movie& m) { return m.get_title() == "Interstellar"; });
    if (found.has_value()) {
        std::cout << "Busca por 'Interstellar': ENCONTRADO -> "
                  << found->get_title() << " (" << found->get_duration_minutes() << " min)\n";
    }

    // Caso 2: nao encontra (retorna nullopt, sem crash)
    auto not_found = movie_catalog.find_by(
        [](const Movie& m) { return m.get_title() == "Avatar 99"; });
    if (!not_found.has_value()) {
        std::cout << "Busca por 'Avatar 99': NAO ENCONTRADO (nullopt, sem crash)\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q2-C/D: variant tratado com std::visit
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q2-C/D] std::variant + std::visit:\n";
    std::cout << "############################################\n";

    // Tipo variant: resultado pode ser receita (double) ou mensagem de erro (string)
    using operation_result = std::variant<double, std::string>;

    // Funcao lambda que retorna variant
    auto calculate_session_revenue = [&](const std::string& title) -> operation_result {
        auto movie = movie_catalog.find_by(
            [&title](const Movie& m) { return m.get_title() == title; });
        if (movie.has_value()) {
            return movie->calculate_base_price() * 100.0; // 100 assentos
        }
        return std::string("filme '" + title + "' nao encontrado no catalogo");
    };

    // Caso sucesso
    operation_result result_ok = calculate_session_revenue("Oppenheimer");
    std::visit([](const auto& val) {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, double>) {
            std::cout << "Receita calculada: R$ " << val << "\n";
        } else {
            std::cout << "Erro: " << val << "\n";
        }
    }, result_ok);

    // Caso erro
    operation_result result_err = calculate_session_revenue("Filme Inexistente");
    std::visit([](const auto& val) {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, double>) {
            std::cout << "Receita calculada: R$ " << val << "\n";
        } else {
            std::cout << "Erro: " << val << "\n";
        }
    }, result_err);

    // Verificacao alternativa com holds_alternative
    if (std::holds_alternative<double>(result_ok)) {
        std::cout << "holds_alternative<double> confirmado para resultado de sucesso.\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q3-A: Dois conteineres STL distintos e justificados
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q3-A] Conteineres STL (map + unordered_set):\n";
    std::cout << "############################################\n";

    // std::map<int, Movie>: indice de filmes por duracao (ordenado).
    // Justificativa: map mantem ordem por chave, permitindo iteracao
    // ordenada por duracao e busca logaritmica O(log n).
    std::map<int, Movie> movies_by_duration;
    for (const auto& m : movie_catalog) {
        movies_by_duration.emplace(m.get_duration_minutes(), m);
    }
    std::cout << "std::map<int, Movie> (ordenado por duracao):\n";
    for (const auto& [duration, movie] : movies_by_duration) {
        std::cout << "  " << duration << " min -> " << movie.get_title() << "\n";
    }

    // std::unordered_set<string>: generos/categorias unicos dos filmes.
    // Justificativa: unordered_set garante unicidade com acesso O(1) amortizado,
    // ideal para verificar rapidamente se um genero ja existe.
    std::unordered_set<std::string> categories;
    categories.insert("Ficcao Cientifica"); // Interstellar, Duna 2
    categories.insert("Drama");             // Oppenheimer
    categories.insert("Comedia");           // Barbie
    categories.insert("Curta-Metragem");    // Curtas
    categories.insert("Ficcao Cientifica"); // duplicata ignorada
    std::cout << "\nstd::unordered_set<string> (categorias unicas): " << categories.size() << " categorias\n";
    for (const auto& cat : categories) {
        std::cout << "  - " << cat << "\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q3-B: 3+ algoritmos STL + lambda com captura
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q3-B] Algoritmos STL + lambda com captura:\n";
    std::cout << "############################################\n";

    // Copia os filmes para vetor mutavel
    std::vector<Movie> sorted_movies(movie_catalog.begin(), movie_catalog.end());

    // Algoritmo 1: std::sort com comparador lambda
    std::sort(sorted_movies.begin(), sorted_movies.end(),
        [](const Movie& a, const Movie& b) {
            return a.calculate_base_price() < b.calculate_base_price();
        });
    std::cout << "Filmes ordenados por preco (sort):\n";
    for (const auto& m : sorted_movies) {
        std::cout << "  R$ " << m.calculate_base_price() << " - " << m.get_title() << "\n";
    }

    // Algoritmo 2: std::count_if com lambda COM CAPTURA
    double min_price = 22.0;
    auto expensive_count = std::count_if(sorted_movies.begin(), sorted_movies.end(),
        [min_price](const Movie& m) { return m.calculate_base_price() > min_price; });
    std::cout << "\nFilmes com preco > R$ " << min_price << " (count_if com captura): "
              << expensive_count << "\n";

    // Algoritmo 3: std::accumulate para soma total
    double total_prices = std::accumulate(sorted_movies.begin(), sorted_movies.end(), 0.0,
        [](double acc, const Movie& m) { return acc + m.calculate_base_price(); });
    std::cout << "Soma total dos precos (accumulate): R$ " << total_prices << "\n\n";

    // ================================================================
    // Q3-C/D: Concorrencia (std::async + mutex + lock_guard)
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q3-C/D] Concorrencia (async + mutex):\n";
    std::cout << "############################################\n";

    // Operacao genuinamente independente: calcular preco base de cada filme
    // E paralelizavel porque calculate_base_price() e const e depende apenas
    // dos atributos internos de cada Movie, sem estado compartilhado.
    std::mutex mtx;
    double parallel_sum = 0.0;
    std::vector<std::future<double>> futures;

    for (const auto& movie : movie_catalog) {
        futures.push_back(std::async(std::launch::async,
            [&movie]() {
                // Operacao independente por item (sem dependencia entre filmes)
                return movie.calculate_base_price();
            }));
    }

    // Coleta resultados via future::get() e protege soma com mutex + lock_guard
    for (auto& fut : futures) {
        double partial = fut.get();
        std::lock_guard<std::mutex> lock(mtx);
        parallel_sum += partial;
    }

    std::cout << "Soma paralela dos precos: R$ " << parallel_sum << "\n";
    std::cout << "Soma serial dos precos:   R$ " << total_prices << "\n";
    std::cout << "Resultado paralelo == serial: "
              << (parallel_sum == total_prices ? "SIM (correto)" : "NAO (erro!)") << "\n\n";

    // ================================================================
    // Q4-A/B: Serializacao JSON com versao
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q4-A/B] Serializacao JSON com versao:\n";
    std::cout << "############################################\n";

    cinema_state original_state;
    original_state.movies = {
        Movie("Interstellar", 169, 12),
        Movie("Duna 2", 166, 14),
        Movie("Oppenheimer", 180, 16)
    };
    original_state.rooms = {
        Room(1, 10, 12),
        Room(2, 8, 10)
    };

    json doc;
    to_json(doc, original_state);
    std::cout << "JSON gerado:\n" << doc.dump(2) << "\n\n";

    // ================================================================
    // Q4-C/D: DIP com json_repository e memory_repository
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q4-C/D] DIP: repository injetado no app:\n";
    std::cout << "############################################\n";

    // Implementacao de producao: json_repository (grava em disco)
    {
        json_repository json_repo("estado_cinema.json");
        showtime_app app_prod(json_repo);

        app_prod.add_movie(Movie("Interstellar", 169, 12));
        app_prod.add_movie(Movie("Duna 2", 166, 14));
        app_prod.add_room(Room(1, 10, 12));

        app_prod.save();
        std::cout << "json_repository: estado salvo em 'estado_cinema.json'\n";

        showtime_app app_load(json_repo);
        app_load.load();
        std::cout << "json_repository: estado carregado com " << app_load.movies().size()
                  << " filmes e " << app_load.rooms().size() << " salas.\n";
    }

    // Implementacao de teste: memory_repository (sem tocar o disco)
    {
        memory_repository mem_repo;
        showtime_app app_test(mem_repo);

        app_test.add_movie(Movie("Barbie", 114, 10));
        app_test.add_movie(Movie("Oppenheimer", 180, 16));
        app_test.add_room(Room(3, 6, 8));

        app_test.save();

        showtime_app app_verify(mem_repo);
        app_verify.load();
        std::cout << "\nmemory_repository: estado carregado com " << app_verify.movies().size()
                  << " filmes (sem tocar disco).\n";
        std::cout << "Round-trip em memoria: "
                  << (app_test.state() == app_verify.state() ? "IDENTICO" : "DIFERENTE") << "\n";
    }
    std::cout << "\n";

    // ================================================================
    // Q4: Serializacao round-trip completo
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[Q4] Serializacao round-trip (JSON -> objeto):\n";
    std::cout << "############################################\n";
    {
        json_repository repo("round_trip_test.json");
        repo.save(original_state);

        cinema_state loaded_state = repo.load();
        std::cout << "Round-trip (salvar -> carregar): "
                  << (original_state == loaded_state ? "IDENTICO (sucesso)" : "DIFERENTE (falha)") << "\n\n";
    }

    // ================================================================
    // Testes herdados do TP1/TP2
    // ================================================================
    std::cout << "############################################\n";
    std::cout << "[TP1/TP2] Composicao, Agregacao, Polimorfismo:\n";
    std::cout << "############################################\n";

    // Composicao: Schedule possui Sessions
    {
        auto shared_movie = std::make_shared<Movie>("Interstellar", 169, 12);
        Room room(1, 10, 12);
        auto schedule = std::make_unique<Schedule>();
        
        bool added = schedule->create_and_add_session(shared_movie, room, 840);
        std::cout << "Sessao adicionada ao cronograma: " << (added ? "sim" : "nao") << "\n";
        
        bool collision = schedule->create_and_add_session(shared_movie, room, 900);
        std::cout << "Colisao de horario bloqueada: " << (!collision ? "sim" : "nao") << "\n";
        
        std::cout << "Sessions no cronograma: " << schedule->get_sessions_count() << "\n";
        std::cout << "Destruindo cronograma (Sessions destruidas junto por composicao)...\n";
    }

    // Polimorfismo dinamico com unique_ptr
    {
        std::vector<std::unique_ptr<Ticket>> tickets;
        tickets.push_back(std::make_unique<StandardTicket>("Interstellar", 25.50, 12));
        tickets.push_back(std::make_unique<PremiumTicket>("Duna 2", 30.00, 12.00));

        for (const auto& t : tickets) {
            std::ostringstream desc;
            t->describe(desc);
            std::cout << desc.str() << " | R$ " << t->calculate_price() << "\n";
        }

        const Ticket* highest = highest_value_ticket(tickets);
        if (highest) {
            std::cout << "Maior ingresso: " << highest->get_movie_title()
                      << " por R$ " << highest->calculate_price() << "\n";
        }
    }

    // ================================================================
    // Finalizacao
    // ================================================================
    std::cout << "\n===========================================\n";
    std::cout << "TP3 concluido com sucesso. Encerrando...\n";
    std::cout << "===========================================\n";
    return 0;
}
