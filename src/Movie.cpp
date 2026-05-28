#include "Movie.hpp"
#include <iostream>

Movie::Movie(const std::string& title, int duration_minutes, int rating_age)
    : title_(title), duration_minutes_(duration_minutes), rating_age_(rating_age) {
    // Log de construcao (Teste 2)
    std::cout << "[Construtor] Filme \"" << title_ << "\" criado.\n";
}

Movie::~Movie() {
    // Log de destruicao (Teste 2)
    std::cout << "[Destrutor] Filme \"" << title_ << "\" desalocado da memoria.\n";
}

std::string Movie::get_title() const { return title_; }
int Movie::get_duration_minutes() const { return duration_minutes_; }
int Movie::get_rating_age() const { return rating_age_; }

double Movie::calculate_base_price() const {
    double base = 20.0;
    if (duration_minutes_ > 120) {
        base += 5.50;
    }
    if (rating_age_ >= 16) {
        base += 2.00;
    }
    return base;
}
