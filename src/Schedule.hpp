#ifndef SCHEDULE_HPP
#define SCHEDULE_HPP

#include "Session.hpp"
#include <vector>
#include <memory>

class Schedule {
private:
    // Composicao pura usando unique_ptr: Dono exclusivo do recurso. 
    // Destrutor manual foi removido pois a limpeza ocorre de forma automatica via RAII.
    std::vector<std::unique_ptr<Session>> sessions_; 

public:
    Schedule();

    // Logica real: cria a sessao internamente (Composicao), garantindo ciclo de vida e invariante
    bool create_and_add_session(std::shared_ptr<const Movie> movie, const Room& room, int start_time_minutes);
    
    int get_sessions_count() const;
};

#endif
