#include "Ticket.hpp"

#include <iostream>
#include <utility>

std::vector<std::string>* Ticket::destruction_log_ = nullptr;

Ticket::Ticket(std::string movie_title, double base_price)
    : movie_title_(std::move(movie_title)), base_price_(base_price) {}

void Ticket::record_destruction(const std::string& event) {
    if (destruction_log_ != nullptr) {
        destruction_log_->push_back(event);
    }
}

double StandardTicket::calculate_price() const {
    return base_price_;
}

void Ticket::describe(std::ostream& output) const {
    output << "Ingresso para \"" << movie_title_ << "\"";
}

Ticket::~Ticket() {
    std::cout << "~Ticket\n";
    record_destruction("Ticket");
}

const std::string& Ticket::get_movie_title() const {
    return movie_title_;
}

void Ticket::set_destruction_log(std::vector<std::string>* log) {
    destruction_log_ = log;
}

StandardTicket::StandardTicket(std::string movie_title, double base_price, int rating_age)
    : Ticket(std::move(movie_title), base_price), rating_age_(rating_age) {}

void StandardTicket::describe(std::ostream& output) const {
    Ticket::describe(output);
    output << " - categoria padrao";
}

std::string StandardTicket::scan_code() const {
    return "STD-" + movie_title_;
}

bool StandardTicket::can_enter(int customer_age) const {
    return customer_age >= rating_age_;
}

StandardTicket::~StandardTicket() {
    std::cout << "~StandardTicket\n";
    record_destruction("StandardTicket");
}

PremiumTicket::PremiumTicket(std::string movie_title, double base_price, double service_fee)
    : Ticket(std::move(movie_title), base_price), service_fee_(service_fee) {}

double PremiumTicket::calculate_price() const {
    return base_price_ + service_fee_;
}

void PremiumTicket::describe(std::ostream& output) const {
    output << "Ingresso premium para \"" << movie_title_ << "\"";
}

std::string PremiumTicket::scan_code() const {
    return "PRM-" + movie_title_;
}

bool PremiumTicket::can_enter(int customer_age) const {
    return customer_age >= 18;
}

PremiumTicket::~PremiumTicket() {
    std::cout << "~PremiumTicket\n";
    record_destruction("PremiumTicket");
}

const Ticket* highest_value_ticket(const std::vector<std::unique_ptr<Ticket>>& tickets) {
    if (tickets.empty()) {
        return nullptr;
    }

    const Ticket* highest = tickets.front().get();
    for (const auto& ticket : tickets) {
        if (ticket->calculate_price() > highest->calculate_price()) {
            highest = ticket.get();
        }
    }
    return highest;
}

std::string read_scan_code(const Scannable& scannable) {
    return scannable.scan_code();
}
