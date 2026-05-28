#include "Session.hpp"
#include <iostream>

Session::Session(std::shared_ptr<const Movie> movie, const Room& room, int start_time_minutes)
    : movie_(movie), room_(room), start_time_minutes_(start_time_minutes),
      seats_(room.get_rows(), std::vector<bool>(room.get_columns(), false)) {
    // Log de construcao (Teste 2)
    std::cout << "[Construtor] Sessao das " << start_time_minutes_ << " min criada para o filme \"" << movie_->get_title() << "\".\n";
}

Session::~Session() {
    // Log de destruicao (Teste 2)
    std::cout << "  -> [Destrutor] Sessao das " << start_time_minutes_ 
              << " min finalizada. O shared_ptr reduziu a contagem de referencias do filme.\n";
}

int Session::get_start_time_minutes() const { return start_time_minutes_; }

int Session::get_end_time_minutes() const {
    const int clean_up_time = 20;
    return start_time_minutes_ + movie_->get_duration_minutes() + clean_up_time;
}

std::shared_ptr<const Movie> Session::get_movie() const { return movie_; }

Room Session::get_room() const { return room_; }

bool Session::reserve_seat(int row, int col) {
    // Teste 4: Caso limite (valores invalidos fora da matriz) - O programa nao trava
    if (row < 0 || row >= room_.get_rows() || col < 0 || col >= room_.get_columns()) {
        return false; 
    }
    if (seats_[row][col]) {
        return false;
    }
    seats_[row][col] = true;
    return true;
}
