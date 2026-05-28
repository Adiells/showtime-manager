#include "Schedule.hpp"
#include <iostream>

Schedule::Schedule() {
    // Log de construcao (Teste 2)
    std::cout << "[Construtor] Cronograma/Schedule criado.\n";
}

int Schedule::get_sessions_count() const {
    return static_cast<int>(sessions_.size());
}

bool Schedule::create_and_add_session(std::shared_ptr<const Movie> movie, const Room& room, int start_time_minutes) {
    int new_end_time = start_time_minutes + movie->get_duration_minutes() + 20;

    for (const auto& existing : sessions_) {
        if (existing->get_room().get_id() == room.get_id()) {
            if (start_time_minutes < existing->get_end_time_minutes() &&
                new_end_time > existing->get_start_time_minutes()) {
                return false; 
            }
        }
    }

    sessions_.push_back(std::make_unique<Session>(movie, room, start_time_minutes));
    return true;
}
