#include "Ticket.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

TEST_CASE("Q1: destrutor virtual executa derivada antes da base") {
    std::vector<std::string> events;
    Ticket::set_destruction_log(&events);

    Ticket* ticket = new StandardTicket("Interstellar", 25.50, 12);
    delete ticket;

    Ticket::set_destruction_log(nullptr);

    REQUIRE(events.size() == 2);
    REQUIRE(events[0] == "StandardTicket");
    REQUIRE(events[1] == "Ticket");
}

TEST_CASE("Q2: polimorfismo dinamico calcula valores corretos") {
    std::vector<std::unique_ptr<Ticket>> tickets;
    tickets.push_back(std::make_unique<StandardTicket>("Interstellar", 25.50, 12));
    tickets.push_back(std::make_unique<PremiumTicket>("Duna 2", 30.00, 12.00));

    REQUIRE(tickets[0]->calculate_price() == Catch::Approx(25.50));
    REQUIRE(tickets[1]->calculate_price() == Catch::Approx(42.00));

    const Ticket* highest = highest_value_ticket(tickets);
    REQUIRE(highest != nullptr);
    REQUIRE(highest->get_movie_title() == "Duna 2");
    REQUIRE(highest->calculate_price() == Catch::Approx(42.00));
}

TEST_CASE("Q3: interface pura funciona por referencia") {
    StandardTicket ticket("Matrix", 22.00, 14);
    const Scannable& scannable = ticket;

    REQUIRE(read_scan_code(scannable) == "STD-Matrix");
    REQUIRE(scannable.can_enter(13) == false);
    REQUIRE(scannable.can_enter(14) == true);
}
