#include "Movie.hpp"
#include "Room.hpp"
#include "Ticket.hpp"
#include "registry.hpp"
#include "concepts.hpp"
#include "counted.hpp"
#include "domain_error.hpp"
#include "app.hpp"
#include "memory_repository.hpp"
#include "serialization.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <optional>
#include <string>
#include <vector>

// ================================================================
// TEST_CASE 1: Template + Concept (Q1)
// Verifica que registry<T> funciona com tipos registrable
// e que total_revenue<priceable T> calcula corretamente.
// ================================================================
TEST_CASE("Q1: template registry e concept priceable") {
    // registry<Movie> funciona porque Movie satisfaz registrable (get_title)
    registry<Movie> catalog;
    catalog.add(Movie("Interstellar", 169, 12));
    catalog.add(Movie("Barbie", 114, 10));

    REQUIRE(catalog.size() == 2);
    REQUIRE(catalog.at(0).get_title() == "Interstellar");
    REQUIRE(catalog.at(1).get_title() == "Barbie");

    // registry<StandardTicket> tambem funciona (outro tipo)
    registry<StandardTicket> tickets;
    tickets.add(StandardTicket("Interstellar", 25.50, 12));
    tickets.add(StandardTicket("Barbie", 20.00, 10));

    REQUIRE(tickets.size() == 2);

    // total_revenue usa concept priceable
    double revenue = total_revenue(tickets.items());
    REQUIRE(revenue == Catch::Approx(45.50));
}

// ================================================================
// TEST_CASE 2: CRTP contagem de instancias (Q1-B)
// ================================================================
TEST_CASE("Q1-B: CRTP contagem de instancias sem vtable") {
    int before = Movie::alive();
    {
        Movie temp("Temp", 90, 10);
        REQUIRE(Movie::alive() == before + 1);
    }
    REQUIRE(Movie::alive() == before);
}

// ================================================================
// TEST_CASE 3: Excecoes + optional (Q2)
// REQUIRE_THROWS_AS pela base + optional nos dois casos.
// ================================================================
TEST_CASE("Q2: excecoes do dominio e optional") {
    // Excecao capturada pela BASE showtime_error
    memory_repository repo;
    showtime_app app(repo);

    REQUIRE_THROWS_AS(
        app.add_movie(Movie("", 0, 0)),
        showtime_error  // captura pela base, nao pela derivada
    );

    // Tambem pode ser capturada como a derivada
    REQUIRE_THROWS_AS(
        app.add_movie(Movie("", 0, 0)),
        invalid_movie_error
    );

    // optional: busca que pode falhar
    registry<Movie> catalog;
    catalog.add(Movie("Duna 2", 166, 14));

    // Caso 1: encontra
    auto found = catalog.find_by(
        [](const Movie& m) { return m.get_title() == "Duna 2"; });
    REQUIRE(found.has_value());
    REQUIRE(found->get_title() == "Duna 2");

    // Caso 2: nao encontra (nullopt, sem crash)
    auto not_found = catalog.find_by(
        [](const Movie& m) { return m.get_title() == "Avatar 99"; });
    REQUIRE_FALSE(not_found.has_value());
}

// ================================================================
// TEST_CASE 4: Serializacao round-trip com memory_repository (Q4)
// Salva e carrega via memory_repository (sem tocar o disco).
// ================================================================
TEST_CASE("Q4: serializacao round-trip com memory_repository") {
    cinema_state original;
    original.movies = {
        Movie("Interstellar", 169, 12),
        Movie("Duna 2", 166, 14),
        Movie("Oppenheimer", 180, 16)
    };
    original.rooms = {
        Room(1, 10, 12),
        Room(2, 8, 10)
    };

    memory_repository repo;
    repo.save(original);

    cinema_state loaded = repo.load();
    REQUIRE(loaded == original);  // round-trip identico
}

// ================================================================
// TEST_CASE 5: DIP com memory_repository (Q4-C/D)
// Exercita a logica de alto nivel (showtime_app) sem tocar o disco.
// ================================================================
TEST_CASE("Q4: DIP - showtime_app com memory_repository") {
    memory_repository repo;
    showtime_app app(repo);

    // Adiciona filmes validos
    app.add_movie(Movie("Barbie", 114, 10));
    app.add_movie(Movie("Oppenheimer", 180, 16));
    app.add_room(Room(1, 10, 12));

    REQUIRE(app.movies().size() == 2);
    REQUIRE(app.rooms().size() == 1);

    // Salva e carrega (em memoria, sem arquivo)
    app.save();
    REQUIRE(repo.has_data());

    showtime_app app2(repo);
    app2.load();

    REQUIRE(app2.movies().size() == 2);
    REQUIRE(app2.rooms().size() == 1);
    REQUIRE(app.state() == app2.state());

    // Receita calculada
    double expected = Movie("Barbie", 114, 10).calculate_base_price()
                    + Movie("Oppenheimer", 180, 16).calculate_base_price();
    REQUIRE(app.calculate_total_revenue() == Catch::Approx(expected));
}

// ================================================================
// TEST_CASE 6: Testes herdados do TP2 (polimorfismo)
// ================================================================
TEST_CASE("TP2: destrutor virtual executa derivada antes da base") {
    std::vector<std::string> events;
    Ticket::set_destruction_log(&events);

    Ticket* ticket = new StandardTicket("Interstellar", 25.50, 12);
    delete ticket;

    Ticket::set_destruction_log(nullptr);

    REQUIRE(events.size() == 2);
    REQUIRE(events[0] == "StandardTicket");
    REQUIRE(events[1] == "Ticket");
}

TEST_CASE("TP2: polimorfismo dinamico calcula valores corretos") {
    std::vector<std::unique_ptr<Ticket>> tickets;
    tickets.push_back(std::make_unique<StandardTicket>("Interstellar", 25.50, 12));
    tickets.push_back(std::make_unique<PremiumTicket>("Duna 2", 30.00, 12.00));

    REQUIRE(tickets[0]->calculate_price() == Catch::Approx(25.50));
    REQUIRE(tickets[1]->calculate_price() == Catch::Approx(42.00));

    const Ticket* highest = highest_value_ticket(tickets);
    REQUIRE(highest != nullptr);
    REQUIRE(highest->get_movie_title() == "Duna 2");
}

TEST_CASE("TP2: interface pura funciona por referencia") {
    StandardTicket ticket("Matrix", 22.00, 14);
    const Scannable& scannable = ticket;

    REQUIRE(read_scan_code(scannable) == "STD-Matrix");
    REQUIRE(scannable.can_enter(13) == false);
    REQUIRE(scannable.can_enter(14) == true);
}
